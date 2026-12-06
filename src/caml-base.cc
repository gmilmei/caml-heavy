// Compile separate GELL translation units into one native base library.
#include "native-json.hh"
#include "runtime-config.hh"
#include <algorithm>
#include <array>
#include <atomic>
#include <cerrno>
#include <fstream>
#include <iostream>
#include <mutex>
#include <regex>
#include <stdexcept>
#include <thread>
#include <sys/wait.h>
#include <unistd.h>
namespace fs = std::filesystem;
static void require(bool value, const std::string &message) {
    if (!value) throw std::runtime_error(message);
}
static std::string read(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    require(bool(file), "Cannot read " + path.string());
    std::string value((std::istreambuf_iterator<char>(file)), {});
    require(!file.bad(), "Cannot read " + path.string());
    return value;
}
static void write(const fs::path &path, const std::string &value) {
    std::ofstream file(path, std::ios::binary);
    require(bool(file), "Cannot create " + path.string());
    file << value; file.close();
    require(bool(file), "Cannot write " + path.string());
}
static void run(std::vector<std::string> command) {
    std::vector<char *> args;
    for (auto &part : command) args.push_back(part.data());
    args.push_back(nullptr);
    pid_t child = fork(); require(child >= 0, "Cannot start compiler");
    if (!child) { execv(args[0], args.data()); _exit(127); }
    int status; pid_t waited;
    do { waited = waitpid(child, &status, 0); } while (waited < 0 && errno == EINTR);
    require(waited == child && WIFEXITED(status) && !WEXITSTATUS(status),
            "Base-library command failed: " + command[0]);
}
static std::string response_quote(const fs::path &path) {
    std::string value = "\"";
    for (char c : path.string()) { if (c == '\\' || c == '"') value += '\\'; value += c; }
    return value + "\"\n";
}
int main(int argc, char **argv) {
    try {
        require(argc == 3, "usage: caml-base CAPTURE_DIRECTORY LIBRARY");
        fs::path capture = fs::canonical(argv[1]), output = fs::absolute(argv[2]);
        std::array<char, 4096> executable;
        ssize_t length = readlink("/proc/self/exe", executable.data(), executable.size()-1);
        require(length > 0 && size_t(length) < executable.size()-1, "Cannot locate base builder");
        fs::path root = fs::path(std::string(executable.data(), size_t(length))).parent_path().parent_path();
        std::vector<fs::path> sources;
        for (const auto &entry : fs::directory_iterator(capture))
            if (entry.path().extension() == ".c") sources.push_back(entry.path());
        std::sort(sources.begin(), sources.end());
        require(!sources.empty(), "No captured base modules");
        fs::create_directories(capture/"objects");
        std::atomic<size_t> next{0}; std::mutex mutex; std::exception_ptr failure;
        auto work = [&] {
            try {
                for (;;) {
                    size_t index = next.fetch_add(1); if (index >= sources.size()) return;
                    { std::lock_guard<std::mutex> lock(mutex); if (failure) return; }
                    const auto &source = sources[index]; auto stem = source.stem().string();
                    require(std::regex_match(stem, std::regex("llmodule[0-9]+")), "Invalid base module name");
                    auto metadata_path = capture/(stem+".json");
                    auto text = read(metadata_path); auto metadata = caml::JsonReader(text).parse();
                    auto descriptor = metadata.at("descriptor").string();
                    auto symbol = "caml_base_"+stem;
                    auto header = capture/(stem+".h"); auto contents = read(header);
                    auto needle = "struct GellModule "+descriptor;
                    auto position = contents.find(needle);
                    require(position != std::string::npos, "Missing generated descriptor: " + stem);
                    contents.replace(position, needle.size(),
                        "struct GellModule __attribute__((visibility(\"default\"))) "+symbol);
                    write(header, contents);
                    auto object = capture/"objects"/(stem+".o");
                    run({"/usr/bin/gcc", "-std=gnu89", "-O2", "-fPIC", "-fvisibility=hidden",
                         "-DLLC64BITS", "-Wno-int-to-pointer-cast", "-Wno-pointer-to-int-cast",
                         "-I", caml::include_directory(root), "-c", source.string(), "-o", object.string()});
                    // Branch tables are module-local, including repeated translations.
                    run({"/usr/bin/objcopy", "--localize-hidden", object.string()});
                    metadata.object["descriptor"] = caml::Json::string(symbol);
                    write(metadata_path, caml::json_dump(metadata)+"\n");
                }
            } catch (...) { std::lock_guard<std::mutex> lock(mutex); if (!failure) failure = std::current_exception(); }
        };
        std::vector<std::thread> workers;
        for (size_t i = 0; i < std::min<size_t>(4, sources.size()); ++i) workers.emplace_back(work);
        for (auto &worker : workers) worker.join();
        if (failure) std::rethrow_exception(failure);
        std::string objects;
        for (const auto &source : sources) objects += response_quote(capture/"objects"/(source.stem().string()+".o"));
        write(capture/"objects.rsp", objects);
        fs::create_directories(output.parent_path());
        auto temporary = capture/"caml-base.so";
        run({"/usr/bin/gcc", "-shared", "-Wl,-z,relro,-z,now", "-o", temporary.string(),
             "@"+(capture/"objects.rsp").string(), "-lm"});
        fs::permissions(temporary, fs::perms(0644));
        fs::rename(temporary, output);
        write(capture/"count", std::to_string(sources.size())+"\n");
        std::cout << "Linked " << sources.size() << " independent base modules into " << output << '\n';
        std::cout << "CAML-BASE-LINKED\n";
        return 0;
    } catch (const std::exception &error) { std::cerr << "Caml base: " << error.what() << '\n'; return 1; }
}
