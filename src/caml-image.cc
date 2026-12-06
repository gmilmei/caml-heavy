// Build and verify saved Caml images using the installed portable Le-Lisp.
#include "runtime-config.hh"
#include "native-json.hh"
#include <array>
#include <chrono>
#include <csignal>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <fcntl.h>
#include <poll.h>
#include <sys/file.h>
#include <sys/wait.h>
#include <unistd.h>

namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;
static volatile sig_atomic_t stopping = 0;
static void stop(int number) { stopping = number; }
static void require(bool condition, const std::string &text) {
    if (!condition) throw std::runtime_error(text);
}
struct File {
    int fd;
    explicit File(int value) : fd(value) { require(fd >= 0, "Cannot open build file: " + std::string(strerror(errno))); }
    ~File() { close(fd); }
    File(const File &) = delete;
    File &operator=(const File &) = delete;
};
struct Temporary {
    fs::path path;
    explicit Temporary(const fs::path &pattern) {
        std::string value = pattern.string();
        require(mkdtemp(value.data()), "Cannot create image build directory"); path = value;
    }
    ~Temporary() { std::error_code ignored; fs::remove_all(path, ignored); }
};
struct Child {
    pid_t pid; bool collected = false;
    ~Child() {
        if (pid > 0 && !collected) {
            kill(-pid, SIGKILL); kill(pid, SIGKILL);
            while (waitpid(pid, nullptr, 0) < 0 && errno == EINTR) {}
        }
    }
};
static fs::path root_path() {
    std::array<char, 4096> buffer;
    ssize_t size = readlink("/proc/self/exe", buffer.data(), buffer.size()-1);
    require(size > 0 && size_t(size) < buffer.size()-1, "Cannot locate image builder");
    return fs::path(std::string(buffer.data(), size_t(size))).parent_path().parent_path();
}
static std::string text(const fs::path &path) {
    std::ifstream input(path, std::ios::binary); require(bool(input), "Cannot read " + path.string());
    std::string value((std::istreambuf_iterator<char>(input)), {});
    require(!input.bad(), "Cannot read " + path.string()); return value;
}
static void write_text(const fs::path &path, const std::string &value) {
    std::ofstream output(path, std::ios::binary); require(bool(output), "Cannot create " + path.string());
    output << value; output.close(); require(bool(output), "Cannot write " + path.string());
}
static std::vector<char *> arguments(std::vector<std::string> &command) {
    std::vector<char *> args; for (auto &word : command) args.push_back(word.data()); args.push_back(nullptr); return args;
}
static std::string helper(const fs::path &root, const std::string &option, bool optional = false,
                          const std::string &argument = "") {
    int descriptors[2]; require(!pipe2(descriptors, O_CLOEXEC), "Cannot create metadata pipe");
    File input(descriptors[0]), output(descriptors[1]);
    std::vector<std::string> command{(root/"build/caml-session").string(), option};
    if (!argument.empty()) command.push_back(argument);
    auto args = arguments(command);
    pid_t pid = fork(); require(pid >= 0, "Cannot start metadata helper"); Child child{pid};
    if (!pid) { dup2(output.fd, 1); execv(args[0], args.data()); _exit(127); }
    close(output.fd); output.fd = -1;
    std::string value; std::array<char, 4096> block;
    for (;;) {
        ssize_t size = read(input.fd, block.data(), block.size());
        if (size < 0 && errno == EINTR) continue;
        require(size >= 0, "Cannot read metadata helper output"); if (!size) break;
        value.append(block.data(), size_t(size));
    }
    int status; pid_t waited;
    do { waited = waitpid(pid, &status, 0); } while (waited < 0 && errno == EINTR);
    child.collected = waited == pid;
    bool ok = child.collected && WIFEXITED(status) && WEXITSTATUS(status) == 0;
    if (optional) return ok ? "yes" : "";
    require(ok, "Cannot calculate base image fingerprint");
    while (!value.empty() && value.back() == '\n') value.pop_back();
    return value;
}
static void environment(const char *name, const std::string &value) {
    require(!setenv(name, value.c_str(), 1), "Cannot set image build environment");
}
static void run(const fs::path &root, std::vector<std::string> command,
                const std::string &program, const fs::path &logfile,
                const std::string &marker, int seconds = 1800) {
    auto start = Clock::now(); Temporary stage(root/"build/image-input-XXXXXX");
    write_text(stage.path/"program.ll", program); File input(open((stage.path/"program.ll").c_str(), O_RDONLY | O_CLOEXEC));
    int descriptors[2]; require(!pipe2(descriptors, O_CLOEXEC), "Cannot create image output pipe");
    File output(descriptors[0]), writer(descriptors[1]);
    auto args = arguments(command); pid_t pid = fork(); require(pid >= 0, "Cannot start Le-Lisp"); Child child{pid};
    if (!pid) {
        if (setsid() < 0 || chdir(root.c_str())) _exit(126);
        if (setenv("TMPDIR", stage.path.c_str(), 1)) _exit(126);
        dup2(input.fd, 0); dup2(writer.fd, 1); dup2(writer.fd, 2);
        for (int number : {SIGINT, SIGTERM, SIGHUP, SIGPIPE}) signal(number, SIG_DFL);
        execvp(args[0], args.data()); _exit(127);
    }
    close(writer.fd); writer.fd = -1;
    std::ofstream log(logfile, std::ios::binary); require(bool(log), "Cannot create " + logfile.string());
    std::string pending, tail; bool success = false, failed = false, eof = false;
    auto line = [&](const std::string &value) {
        if (value.rfind("**", 0) == 0) failed = true;
        if (value == marker) success = true;
    };
    while (!eof) {
        require(!stopping, "Image build interrupted");
        require(Clock::now()-start < std::chrono::seconds(seconds), "Image build timed out; log: " + logfile.string());
        pollfd descriptor{output.fd, POLLIN, 0}; int count = poll(&descriptor, 1, 100);
        if (count < 0 && errno == EINTR) continue;
        require(count >= 0, "Cannot poll Le-Lisp output"); if (!count) continue;
        std::array<char, 65536> block; ssize_t size = read(output.fd, block.data(), block.size());
        if (size < 0 && errno == EINTR) continue;
        require(size >= 0, "Cannot read Le-Lisp output"); if (!size) { eof = true; break; }
        for (ssize_t i = 0; i < size; ++i) {
            char c = block[size_t(i)]; if (c == '\r') continue;
            log.put(c); tail += c;
            if (c == '\n') { line(pending); pending.clear(); } else pending += c;
        }
        if (tail.size() > 6000) tail.erase(0, tail.size()-3000);
        log.flush(); require(bool(log), "Cannot write image log");
        require(!failed, "Le-Lisp image check failed; log: " + logfile.string() + "\n" + tail);
    }
    if (!pending.empty()) line(pending);
    int status = 0;
    for (;;) {
        pid_t waited = waitpid(pid, &status, WNOHANG);
        if (waited == pid) { child.collected = true; break; }
        if (waited < 0 && errno == EINTR) continue;
        require(waited >= 0, "Cannot collect Le-Lisp exit status");
        require(!stopping && Clock::now()-start < std::chrono::seconds(seconds), "Image process did not exit");
        poll(nullptr, 0, 50);
    }
    require(WIFEXITED(status) && !WEXITSTATUS(status) && success && !failed,
            "Image check failed; log: " + logfile.string() + "\n" + tail);
    double elapsed = std::chrono::duration<double>(Clock::now()-start).count();
    std::cout << "PASS: " << marker << " (" << elapsed << "s); " << logfile << std::endl;
}
static std::string load(const std::string &name) {
    return "(loadfile \"" + std::string(name.rfind("check-", 0) == 0 ? "tests/lisp/" : "src/") + name + "\" t)\n";
}
static std::string lisp_string(const std::string &value) {
    std::string escaped = "\"";
    for (char c : value) { if (c == '\\' || c == '"') escaped += '\\'; escaped += c; }
    return escaped + '"';
}
int main(int argc, char **argv) {
    try {
        bool rebuild = false, runtime_test = false;
        for (int i = 1; i < argc; ++i) {
            std::string option = argv[i];
            if (option == "--rebuild") rebuild = true;
            else if (option == "--runtime-test") runtime_test = true;
            else if (option == "--help") { std::cout << "usage: caml-image [--rebuild] [--runtime-test]\n"; return 0; }
            else throw std::runtime_error("Unknown image builder option: " + option);
        }
        for (int number : {SIGINT, SIGTERM, SIGHUP}) signal(number, stop);
        signal(SIGPIPE, SIG_IGN);
        fs::path root = root_path(), image = root/"build/caml.core", manifest = root/"build/caml-image.json";
        fs::create_directories(root/"logs");
        File lock(open((root/"build/.image-build.lock").c_str(), O_RDWR | O_CREAT | O_CLOEXEC, 0600));
        for (;;) {
            require(!stopping, "Image build interrupted while waiting for the build lock");
            if (!flock(lock.fd, LOCK_EX | LOCK_NB)) break;
            require(errno == EWOULDBLOCK || errno == EAGAIN || errno == EINTR, "Cannot lock image build");
            poll(nullptr, 0, 100);
        }
        if (!runtime_test && !rebuild && !helper(root, "--available", true).empty()) {
            std::cout << "Base image is current: " << image << '\n'; return 0;
        }
        if (runtime_test) {
            std::string source = text(root/"tests/lisp/check-runtime.ll"); size_t end = source.rfind("(end)");
            require(end != std::string::npos, "Missing runtime test terminator"); source.resize(end);
            fs::path name = root/"build/runtime-image";
            std::string program = source + load("caml-image.ll") + load("check-image.ll") +
                "(setq #:system:core-directory \"\")\n"
                "(de caml-image-saved (message) (print \"CAML-IMAGE-SAVED\") (end))\n"
                "(save-std " + lisp_string(name.string()) + " \"Caml runtime image\" "
                "'caml-image-saved '#:caml:check-image-restored)\n(end 1)\n";
            run(root, {"lelisp"}, program, root/"logs/build-runtime-image.log", "CAML-IMAGE-SAVED", 180);
            for (int i = 1; i <= 3; ++i)
            {
                environment("CAML_IMAGE_MODULE_DIRECTORY", name.string()+".core.modules");
                run(root, {caml::runtime(root), "-r", name.string()+".core"}, "",
                    root/("logs/restore-runtime-image-"+std::to_string(i)+".log"), "CAML-IMAGE-CHECKS-OK", 180);
            }
            return 0;
        }
        // Directly mapped snapshot files must not be overwritten by a rebuild
        // while a launcher still uses them, including for later checkpoint saves.
        File image_use(open((root/"build/.image-use.lock").c_str(), O_RDWR | O_CREAT | O_CLOEXEC, 0644));
        for (;;) {
            require(!stopping, "Image build interrupted while waiting for active sessions");
            if (!flock(image_use.fd, LOCK_EX | LOCK_NB)) break;
            require(errno == EWOULDBLOCK || errno == EAGAIN || errno == EINTR, "Cannot lock base image files");
            poll(nullptr, 0, 100);
        }
        fs::remove(manifest);
        std::string fingerprint = helper(root, "--base-fingerprint");
        Temporary stage(root/"build/bootstrap-XXXXXX");
        fs::path capture = stage.path/"sources";
        fs::create_directories(capture);
        environment("CAML_BASE_CAPTURE", capture.string());
        unsetenv("CAML_BASE_BUILD"); unsetenv("CAML_BASE_LIBRARY");
        environment("CAML_IMAGE_NAME", (root/"build/caml").string());
        environment("CAML_MODULE_STAGE", stage.path.string());
        environment("CAML_IMAGE_MODULE_MANIFEST", (stage.path/"modules.txt").string());
        environment("CAML_SESSION_ROOT", root.string());
        unsetenv("CAML_IMAGE_CHECK");
        std::string program = "(load-std () t t t () ())\n(load \"/usr/lib64/lelisp/C/portable-init.ll\")\n";
        program += "(when (getenv \"CAML_BASE_BUILD\") (loadfile \"src/base-loader.ll\" t))\n";
        for (const char *name : {"preserve-modules.ll", "bootstrap.ll", "bootstrap-prelude.ll", "bootstrap-compiler.ll",
                                "bootstrap-language.ll", "caml-image.ll", "build-image.ll"}) program += load(name);
        std::cout << "Building the complete Caml image; log: logs/build-image.log" << std::endl;
        run(root, caml::cold_command(root), program, root/"logs/translate-base.log", "CAML-IMAGE-SAVED");
        unsetenv("CAML_BASE_CAPTURE");
        fs::path library = fs::path(image.string()+".modules")/"caml-base.so";
        run(root, {(root/"build/caml-base").string(), capture.string(), library.string()}, "",
            root/"logs/link-base.log", "CAML-BASE-LINKED");
        environment("CAML_BASE_BUILD", capture.string());
        environment("CAML_BASE_LIBRARY", library.string());
        environment("CAML_IMAGE_MODULE_DIRECTORY", image.string()+".modules");
        run(root, caml::cold_command(root), program, root/"logs/build-image.log", "CAML-IMAGE-SAVED");
        unsetenv("CAML_BASE_BUILD"); unsetenv("CAML_BASE_LIBRARY");
        fs::permissions(image, fs::perms(0644));
        for (const auto &entry : fs::directory_iterator(image.string()+".modules"))
            if (entry.path().extension() == ".so") fs::permissions(entry.path(), fs::perms(0644));
        environment("CAML_IMAGE_CHECK", "1");
        environment("CAML_IMAGE_MODULE_DIRECTORY", image.string()+".modules");
        run(root, {caml::runtime(root), "-r", image.string()}, "", root/"logs/check-image-language.log", "CAML-LANGUAGE-CHECKS-OK");
        require(helper(root, "--base-fingerprint") == fingerprint, "Image sources changed during the build; rebuild the image");
        caml::Json metadata; metadata.kind = caml::Json::Object;
        caml::Json modules; modules.kind = caml::Json::Array;
        std::ifstream inventory(stage.path/"modules.txt"); std::string module;
        require(bool(inventory), "Missing saved-image module inventory");
        while (std::getline(inventory, module)) {
            if (!module.empty() && module.back() == '\r') module.pop_back();
            require(!module.empty() && fs::path(module).filename() == module && fs::path(module).extension() == ".so" &&
                    fs::is_regular_file(fs::path(image.string()+".modules")/module), "Invalid saved-image module inventory");
            modules.array.push_back(caml::Json::string(module));
        }
        require(!inventory.bad() && !modules.array.empty(), "Empty saved-image module inventory");
        metadata.object["modules"] = std::move(modules);
        auto count = text(capture/"count"); count.resize(count.find('\n'));
        metadata.object["logical_modules"] = caml::Json::number(count);
        metadata.object["library_sha256"] = caml::Json::string(helper(root, "--hash", false, library.string()));
        metadata.object["fingerprint"] = caml::Json::string(fingerprint);
        metadata.object["image"] = caml::Json::string("build/caml.core");
        fs::path temporary = stage.path/"manifest.json";
        write_text(temporary, caml::json_dump(metadata) + '\n'); fs::permissions(temporary, fs::perms(0644));
        fs::rename(temporary, manifest);
        for (const auto &entry : fs::directory_iterator(image.string()+".modules"))
            if (entry.path().filename() != "caml-base.so") fs::remove_all(entry.path());
        return 0;
    } catch (const std::exception &error) {
        std::cerr << "Caml image: " << error.what() << '\n'; return stopping ? 128+stopping : 1;
    }
}
