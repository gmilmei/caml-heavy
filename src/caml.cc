// Native Caml launcher and transparent console relay for the portable kernel.
#include "runtime-config.hh"
#include <algorithm>
#include <array>
#include <chrono>
#include <csignal>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <fcntl.h>
#include <poll.h>
#include <sys/file.h>
#include <sys/wait.h>
#include <unistd.h>

namespace fs = std::filesystem;
static volatile sig_atomic_t interrupted = 0, stopping = 0;
static void signal_event(int number) { if (number == SIGINT) interrupted = 1; else stopping = number; }
static void require(bool condition, const std::string &text) { if (!condition) throw std::runtime_error(text); }
static fs::path root_path() {
    std::array<char, 4096> path; ssize_t size = readlink("/proc/self/exe", path.data(), path.size()-1);
    require(size > 0 && size_t(size) < path.size()-1, "Cannot locate Caml executable");
    return fs::path(std::string(path.data(), size_t(size))).parent_path().parent_path();
}
static std::vector<char *> arguments(std::vector<std::string> &command) {
    std::vector<char *> out; for (auto &word : command) out.push_back(word.data()); out.push_back(nullptr); return out;
}
struct Result { int status; std::string output; };
static Result helper(const fs::path &root, std::vector<std::string> command) {
    int pipefd[2]; require(!pipe2(pipefd, O_CLOEXEC), "Cannot create helper pipe");
    auto args = arguments(command); pid_t child = fork();
    if (child < 0) { close(pipefd[0]); close(pipefd[1]); throw std::runtime_error("Cannot start native helper"); }
    if (!child) {
        close(pipefd[0]); dup2(pipefd[1], 1); dup2(pipefd[1], 2); close(pipefd[1]);
        if (chdir(root.c_str())) _exit(126);
        execv(args[0], args.data()); _exit(127);
    }
    close(pipefd[1]); std::string output; std::array<char, 4096> buffer;
    for (;;) {
        ssize_t size = read(pipefd[0], buffer.data(), buffer.size());
        if (size < 0 && errno == EINTR) continue;
        if (size <= 0) break;
        output.append(buffer.data(), size_t(size));
    }
    close(pipefd[0]); int status = 0; pid_t waited;
    do { waited = waitpid(child, &status, 0); } while (waited < 0 && errno == EINTR);
    return {waited > 0 && WIFEXITED(status) ? WEXITSTATUS(status) : 1, output};
}
static void environment(const char *key, const std::string &value) { require(!setenv(key, value.c_str(), 1), "Cannot set runtime environment"); }
struct ImageLease {
    int fd = -1;
    void release() { if (fd >= 0) { close(fd); fd = -1; } }
    void acquire(const fs::path &root) {
        fs::path path = root/"build/.image-use.lock";
        fd = open(path.c_str(), O_RDONLY | O_CLOEXEC);
        if (fd < 0 && errno == ENOENT && !caml::installed(root))
            fd = open(path.c_str(), O_RDONLY | O_CREAT | O_CLOEXEC, 0644);
        require(fd >= 0, "Cannot open image use lock");
        int status;
        do { status = flock(fd, LOCK_SH); } while (status < 0 && errno == EINTR);
        require(!status, "Cannot lock the base image");
    }
    ~ImageLease() { release(); }
};
struct TemporaryDirectory {
    fs::path path;
    TemporaryDirectory() {
        const char *base = getenv("TMPDIR");
        std::string pattern = (fs::absolute(base && *base ? fs::path(base) : fs::path("/tmp"))/"caml.XXXXXX").string();
        char *directory = mkdtemp(pattern.data());
        require(directory, "Cannot create private temporary directory: " + std::string(strerror(errno)));
        path = pattern;
    }
    ~TemporaryDirectory() {
        std::error_code error; fs::remove_all(path, error);
        if (error) std::cerr << "caml: cannot remove temporary directory " << path << ": " << error.message() << '\n';
    }
};
struct Child {
    pid_t pid = -1; int input = -1, output = -1; bool collected = false;
    Child(const fs::path &root, std::vector<std::string> command) {
        int in[2], out[2]; require(!pipe2(in, O_CLOEXEC), "Cannot create runtime input pipe");
        if (pipe2(out, O_CLOEXEC)) { close(in[0]); close(in[1]); throw std::runtime_error("Cannot create runtime output pipe"); }
        auto args = arguments(command); pid = fork();
        if (pid < 0) { for (int fd : {in[0], in[1], out[0], out[1]}) close(fd); throw std::runtime_error("Cannot start Le-Lisp"); }
        if (!pid) {
            close(in[1]); close(out[0]); dup2(in[0], 0); dup2(out[1], 1); dup2(out[1], 2); close(in[0]); close(out[1]);
            for (int number : {SIGINT, SIGTERM, SIGHUP, SIGPIPE}) signal(number, SIG_DFL);
            if (setsid() < 0 || chdir(root.c_str())) _exit(126);
            execv(args[0], args.data()); std::cerr << "caml: cannot execute Le-Lisp: " << strerror(errno) << '\n'; _exit(127);
        }
        close(in[0]); close(out[1]); input = in[1]; output = out[0];
        fcntl(input, F_SETFL, fcntl(input, F_GETFL) | O_NONBLOCK);
        fcntl(output, F_SETFL, fcntl(output, F_GETFL) | O_NONBLOCK);
    }
    void close_input() { if (input >= 0) { close(input); input = -1; } }
    int wait() {
        int status; pid_t waited;
        do { waited = waitpid(pid, &status, 0); } while (waited < 0 && errno == EINTR);
        collected = waited > 0;
        return collected && WIFEXITED(status) ? WEXITSTATUS(status) : 1;
    }
    ~Child() {
        close_input(); if (output >= 0) close(output);
        if (!collected && pid > 0) {
            kill(-pid, SIGTERM); kill(pid, SIGTERM);
            for (int i = 0; i < 100; ++i) {
                if (waitpid(pid, nullptr, WNOHANG) == pid) { kill(-pid, SIGKILL); return; }
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
            kill(-pid, SIGKILL); kill(pid, SIGKILL); while (waitpid(pid, nullptr, 0) < 0 && errno == EINTR) {}
        }
    }
};
static bool starts(const std::string &text, const std::string &prefix) { return text.rfind(prefix, 0) == 0; }
static bool elaboration(const std::string &text) {
    const std::string prefix = ";Loading elaboration file: llmodule", suffix = ".le";
    if (!starts(text, prefix) || text.size() <= prefix.size()+suffix.size() || text.compare(text.size()-suffix.size(), suffix.size(), suffix)) return false;
    return std::all_of(text.begin()+static_cast<ptrdiff_t>(prefix.size()), text.end()-static_cast<ptrdiff_t>(suffix.size()), [](char c) { return c >= '0' && c <= '9'; });
}
static int relay(Child &child, const fs::path &logfile, std::string queued, bool console, bool verbose) {
    std::ofstream log(logfile, std::ios::binary); require(bool(log), "Cannot create log: " + logfile.string());
    bool ready = false, failed = false, success = false, input_done = !console, open_output = true;
    std::string pending; char last_input = 0;
    auto output = [&](const std::string &line) {
        std::string clean = line; while (!clean.empty() && (clean.back() == '\n' || clean.back() == '\r')) clean.pop_back();
        if (clean == (console ? "CAML-CONSOLE-READY" : "CAML-FRONTEND-READY")) { ready = true; return; }
        if (!console && clean == "CAML-RUN-OK") { success = true; return; }
        size_t prefix = 0; if (console) while (clean.compare(prefix, 2, "# ") == 0) prefix += 2;
        std::string message = clean.substr(prefix);
        if ((!ready && starts(message, "**")) || starts(message, "CAML-CONSOLE-FAILED")) { failed = true; kill(-child.pid, SIGTERM); }
        bool noise = starts(message, "GELL 15.26:") || elaboration(message) || message == "CAML-LANGUAGE-OK" ||
            message == "CAML-CONSOLE-OK" || message == "CAML-IMAGE-RESTORED" || message == "May Le-Lisp be with you. ";
        if (!console) noise = noise || message == "= src/bootstrap-language.ll" || message == "= src/run-file.ll" || message == "? (loadfile \"src/run-file.ll\" t)";
        if (verbose || (ready && !noise)) { std::cout << line; std::cout.flush(); }
        else if (console && ready && prefix) { std::cout << clean.substr(0, prefix); std::cout.flush(); }
    };
    auto drain_lines = [&]() {
        size_t start = 0, end;
        while ((end = pending.find('\n', start)) != std::string::npos) { output(pending.substr(start, end-start+1)); start = end+1; }
        pending.erase(0, start);
    };
    while (open_output) {
        if (stopping) { kill(-child.pid, stopping); return 128+stopping; }
        if (interrupted) {
            interrupted = 0; kill(-child.pid, SIGINT);
            if (console && child.input >= 0) queued += '\n';
        }
        if (input_done && queued.empty()) child.close_input();
        pollfd descriptors[3]{{child.output, POLLIN, 0}, {child.input, short(!queued.empty() ? POLLOUT : 0), 0},
                              {console && ready && !input_done && queued.size() < 65536 ? STDIN_FILENO : -1, POLLIN, 0}};
        int count = poll(descriptors, 3, 50);
        if (count < 0 && errno == EINTR) continue;
        require(count >= 0, "Cannot poll Caml streams");
        if (descriptors[0].revents & (POLLIN | POLLHUP | POLLERR)) {
            std::array<char, 65536> buffer; ssize_t size = read(child.output, buffer.data(), buffer.size());
            if (size == 0) open_output = false;
            else if (size > 0) {
                log.write(buffer.data(), size); log.flush(); require(bool(log), "Cannot write Caml log");
                for (ssize_t i = 0; i < size; ++i) if (buffer[size_t(i)] != '\r') pending += buffer[size_t(i)];
                drain_lines();
            } else require(errno == EAGAIN || errno == EINTR, "Cannot read Caml output");
        }
        if (descriptors[2].revents & (POLLIN | POLLHUP | POLLERR)) {
            std::array<char, 4096> buffer; ssize_t size = read(0, buffer.data(), buffer.size());
            if (size == 0) { input_done = true; if (last_input && last_input != '\n' && last_input != '\r') queued += '\n'; }
            else if (size > 0) { queued.append(buffer.data(), size_t(size)); last_input = buffer[size_t(size)-1]; }
            else require(errno == EINTR || errno == EAGAIN, "Cannot read terminal input");
        }
        if (child.input >= 0 && !queued.empty() && descriptors[1].revents & (POLLOUT | POLLERR | POLLHUP)) {
            ssize_t size = write(child.input, queued.data(), queued.size());
            if (size > 0) queued.erase(0, size_t(size));
            else if (size < 0 && errno == EPIPE) { queued.clear(); input_done = true; child.close_input(); }
            else require(size >= 0 || errno == EINTR || errno == EAGAIN, "Cannot write Caml input");
        }
        if (!count && ready && !pending.empty()) {
            size_t prefix = 0; while (pending.compare(prefix, 2, "# ") == 0) prefix += 2;
            std::string message = pending.substr(prefix);
            if (!starts(message, "GELL 15.26:") && !starts(message, ";Loading elaboration file:")) { output(pending); pending.clear(); }
        }
    }
    if (!pending.empty()) output(pending);
    int status = child.wait();
    if (status || !ready || failed || (!console && !success)) {
        if (!ready) { log.close(); std::ifstream file(logfile, std::ios::binary); std::string contents((std::istreambuf_iterator<char>(file)), {}); std::cerr << contents.substr(contents.size() > 3000 ? contents.size()-3000 : 0); }
        std::cerr << "caml: execution failed; log: " << logfile << '\n'; return 1;
    }
    return 0;
}
static int usage(const std::string &error = "") {
    if (!error.empty()) std::cerr << "caml: " << error << '\n';
    auto &out = error.empty() ? std::cout : std::cerr;
    out << "Usage: caml [-r CORE] [FILE] [--log FILE] [--no-image] [--verbose-bootstrap]\n";
    return error.empty() ? 0 : 2;
}
int main(int argc, char **argv) {
    try {
        fs::path root = root_path(), original = fs::current_path(), source, selected, logfile = root/"logs/caml-run.log";
        bool no_image = false, verbose = false, positional = false, explicit_log = false;
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (!positional && arg == "--") positional = true;
            else if (!positional && (arg == "-h" || arg == "--help" || arg == "-help")) return usage();
            else if (!positional && arg == "--verbose-bootstrap") verbose = true;
            else if (!positional && arg == "--no-image") no_image = true;
            else if (!positional && (arg == "--image" || arg == "-r" || arg == "--log")) {
                if (++i == argc) return usage("Missing option argument: " + arg);
                if (arg == "--log") { logfile = fs::absolute(argv[i]); explicit_log = true; }
                else { if (!selected.empty()) return usage("Repeated image option"); selected = fs::weakly_canonical(fs::absolute(argv[i])); }
            } else if (!positional && starts(arg, "-")) return usage("Unknown option: " + arg);
            else { if (!source.empty()) return usage("Only one source file is supported"); source = fs::weakly_canonical(fs::absolute(arg)); }
        }
        if (no_image && !selected.empty()) return usage("--no-image and -r/--image are mutually exclusive");
        if (!source.empty() && !fs::is_regular_file(source)) return usage("Source file does not exist: " + source.string());
        if (caml::installed(root) && !explicit_log) {
            fs::path directory = caml::state_directory();
            require(!caml_make_private_directories(directory.c_str()), "Cannot create user state directory");
            logfile = directory/"caml-run.log";
        }
        char *cache_base = caml_cache_base(root.c_str());
        require(cache_base || !errno, "Cannot select user cache directory");
        if (cache_base) { environment("CAML_CACHE_DIRECTORY", cache_base); free(cache_base); }
        std::string session_tool = (root/"build/caml-session").string();
        if (source.empty() || !selected.empty()) {
            auto result = helper(root, {session_tool, "--fingerprint"}); if (result.status) return usage(result.output);
            while (!result.output.empty() && result.output.back() == '\n') result.output.pop_back();
            environment("CAML_SESSION_FINGERPRINT", result.output);
        }
        ImageLease image_lease;
        std::string module_directory;
        if (!selected.empty()) {
            if (selected.extension() != ".core") selected += ".core";
            if (selected == root/"build/caml.core") image_lease.acquire(root);
            auto result = helper(root, {session_tool, "--module-directory", selected.string()}); if (result.status) return usage(result.output);
            require(!result.output.empty() && result.output.back() == '\n', "Invalid module directory response");
            result.output.pop_back(); module_directory = result.output;
        } else if (!no_image) {
            image_lease.acquire(root);
            if (helper(root, {session_tool, "--available"}).status == 0) {
                selected = root/"build/caml.core"; module_directory = selected.string()+".modules";
            }
            else {
                image_lease.release();
                require(!caml::installed(root), "Installed Caml image is missing or outdated; rebuild and reinstall it");
            }
        }
        unsetenv("CAML_IMAGE_CHECK"); unsetenv("CAML_CONSOLE"); unsetenv("CAML_RUN_FILE");
        bool console = source.empty(); if (console) environment("CAML_CONSOLE", "1"); else environment("CAML_RUN_FILE", source.string());
        environment("CAML_RUN_DIRECTORY", original.string()); environment("CAML_SESSION_CORE", selected.string());
        environment("CAML_SESSION_ROOT", root.string()); environment("CAML_SESSION_RUNTIME", caml::runtime(root));
        environment("CAML_IMAGE_MODULE_DIRECTORY", module_directory);
        fs::create_directories(logfile.parent_path());
        struct sigaction action{}; action.sa_handler = signal_event; sigemptyset(&action.sa_mask);
        for (int number : {SIGINT, SIGTERM, SIGHUP}) require(!sigaction(number, &action, nullptr), "Cannot install signal handler");
        signal(SIGPIPE, SIG_IGN);
        TemporaryDirectory temporary;
        environment("TMPDIR", temporary.path.string());
        Child child(root, selected.empty() ? caml::cold_command(root) : std::vector<std::string>{caml::runtime(root), "-r", selected.string()});
        return relay(child, logfile, selected.empty() ? caml::bootstrap_program() : "", console, verbose);
    } catch (const std::exception &error) { std::cerr << "caml: " << error.what() << '\n'; return 1; }
}
