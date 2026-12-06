// Build the optional X11 library and stage portable Caml/widget modules.
#include "native-json.hh"
#include "sha256.h"
#include <array>
#include <cerrno>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <sys/file.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>
namespace fs = std::filesystem;
using caml::Json;
static const char *widgets[] = {"rt", "c_pack", "c_button", "c_scroll", "c_text", "misc", "c_title",
    "c_select", "c_raw", "uinfo", "image", "pattern", "draw"};
static const char *core[] = {"time", "Xlib_stubs", "Xlib_runtime", "X.h", "ddr_io"};
static const char *native[] = {"src/x11/Xlib_stubs.c", "src/xlib-runtime.c", "src/xlib-io.c", "src/graphics-runtime.c"};
static void require(bool value, const std::string &message) {
    if (!value) throw std::runtime_error(message);
}
static std::string read(const fs::path &path) {
    require(fs::is_regular_file(fs::symlink_status(path)), "Expected a regular graphics file: " + path.string());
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
    fs::permissions(path, fs::perms(0644));
}
struct Digest {
    caml_sha256 state;
    Digest() { caml_sha256_init(&state); }
    void update(const std::string &data) { caml_sha256_update(&state, data.data(), data.size()); }
    std::string finish() {
        unsigned char bytes[32]; char result[65];
        caml_sha256_final(&state, bytes); caml_sha256_hex(bytes, result); return result;
    }
};
static std::string sha256(const fs::path &path) { Digest value; value.update(read(path)); return value.finish(); }
static fs::path root_path() {
    std::array<char, 4096> executable;
    ssize_t size = readlink("/proc/self/exe", executable.data(), executable.size()-1);
    require(size > 0 && size_t(size) < executable.size()-1, "Cannot locate graphics builder");
    return fs::path(std::string(executable.data(), size_t(size))).parent_path().parent_path();
}
static fs::path module_source(const fs::path &root, const std::string &name) {
    fs::path override = root/"src/x11/caml"/(name+".ml");
    return fs::exists(override) ? override : root/"lib/caml/X"/(name+".ml");
}
static std::string quote(const std::string &value) {
    std::string result = "\"";
    for (char c : value) {
        if (c == '"' || c == '\\') result += '\\';
        if (c == '\n') result += "\\n"; else if (c == '\r') result += "\\r"; else result += c;
    }
    return result+'"';
}
static std::string directory_expression(const fs::path &root, const fs::path &output) {
    auto relative = output.lexically_relative(root);
    if (!relative.empty() && *relative.begin() != "..")
        return "(caml_directory ^ " + quote("/"+relative.generic_string()) + ")";
    return quote(output.string());
}
static std::string fingerprint(const fs::path &root, const fs::path &output) {
    std::set<fs::path> sources{root/"build/caml-graphics"};
    for (const char *name : native) sources.insert(root/name);
    for (const char *name : core) sources.insert(module_source(root, name));
    for (const char *name : widgets) sources.insert(module_source(root, name));
    for (const char *name : {"x11", "io", "rogloglo"}) sources.insert(root/"src/x11/loaders"/(std::string(name)+".ml.in"));
    Digest digest; digest.update("caml-graphics-v1"); digest.update(directory_expression(root, output));
    for (const auto &path : sources) {
        auto bytes = read(path);
        digest.update(path.lexically_relative(root).generic_string()); digest.update(std::string(1, '\0'));
        digest.update(std::to_string(bytes.size())); digest.update(std::string(1, '\0')); digest.update(bytes);
    }
    return digest.finish();
}
static bool current(const fs::path &output, const std::string &key) {
    try {
        auto text = read(output/"graphics.json"); auto metadata = caml::JsonReader(text).parse();
        if (metadata.at("source_sha256").string() != key) return false;
        const auto &files = metadata.at("files");
        if (files.kind != Json::Object || files.object.empty()) return false;
        for (const auto &[name, value] : files.object) {
            if (name.empty() || fs::path(name).filename() != name || value.kind != Json::String ||
                sha256(output/name) != value.text) return false;
        }
        return true;
    } catch (const std::exception &) { return false; }
}
struct Lock {
    int fd;
    explicit Lock(const fs::path &path) {
        fd = open(path.c_str(), O_RDWR | O_CREAT | O_CLOEXEC, 0600);
        require(fd >= 0, "Cannot open graphics build lock: " + std::string(strerror(errno)));
        if (flock(fd, LOCK_EX)) { close(fd); throw std::runtime_error("Cannot lock graphics build"); }
    }
    ~Lock() { close(fd); }
};
struct Temporary {
    fs::path path; bool retain = false;
    explicit Temporary(const fs::path &parent) {
        std::string name = (parent/".graphics-stage-XXXXXX").string();
        require(mkdtemp(name.data()), "Cannot create graphics staging directory"); path = name;
    }
    ~Temporary() { if (!retain) { std::error_code ignored; fs::remove_all(path, ignored); } }
};
static void run(std::vector<std::string> command) {
    std::vector<char *> args;
    for (auto &word : command) args.push_back(word.data());
    args.push_back(nullptr);
    pid_t child = fork(); require(child >= 0, "Cannot start graphics compiler");
    if (!child) { execv(args[0], args.data()); _exit(127); }
    int status; pid_t waited;
    do { waited = waitpid(child, &status, 0); } while (waited < 0 && errno == EINTR);
    require(waited == child && WIFEXITED(status) && !WEXITSTATUS(status), "X11 library compilation failed");
}
static void managed(const fs::path &output) {
    if (!fs::exists(output) || (fs::is_directory(output) && fs::is_empty(output))) return;
    auto text = read(output/"graphics.json"); auto metadata = caml::JsonReader(text).parse();
    const auto &files = metadata.at("files");
    require(files.kind == Json::Object, "Unrecognized graphics directory");
    for (const auto &entry : fs::directory_iterator(output)) {
        auto name = entry.path().filename().string();
        require(name == "graphics.json" || files.object.count(name),
                "Graphics directory contains an unmanaged file: " + entry.path().string());
    }
}
static void prepare(const fs::path &root, const fs::path &output, const std::string &key, bool force) {
    if (!force && current(output, key)) return;
    fs::create_directories(output.parent_path());
    Lock lock(output.parent_path()/("."+output.filename().string()+".lock"));
    if (!force && current(output, key)) return;
    managed(output);
    Temporary stage(output.parent_path()); auto tree = stage.path/"tree";
    fs::create_directory(tree);
    std::vector<std::string> command{"/usr/bin/gcc", "-std=gnu89", "-O2", "-fPIC", "-shared",
        "-include", "stdlib.h", "-include", "string.h", "-Wno-deprecated-declarations", "-Wl,-z,defs"};
    for (const char *name : native) command.push_back((root/name).string());
    command.insert(command.end(), {"-lX11", "-o", (tree/"xlib.so").string()}); run(command);
    fs::permissions(tree/"xlib.so", fs::perms(0644));
    for (const char *name : core) write(tree/(std::string(name)+".ml"), read(module_source(root, name)));
    for (const char *name : widgets) write(tree/(std::string(name)+".ml"), read(module_source(root, name)));
    auto directory = directory_expression(root, output);
    for (const char *name : {"x11", "io", "rogloglo"}) {
        auto source = read(root/"src/x11/loaders"/(std::string(name)+".ml.in"));
        size_t position = 0;
        while ((position = source.find("@DIRECTORY@", position)) != std::string::npos) {
            source.replace(position, 11, directory); position += directory.size();
        }
        write(tree/(std::string(name)+".ml"), source);
    }
    require(fingerprint(root, output) == key, "Graphics inputs changed during compilation; build again");
    Json metadata; metadata.kind = Json::Object; Json files; files.kind = Json::Object;
    for (const auto &entry : fs::directory_iterator(tree))
        files.object[entry.path().filename().string()] = Json::string(sha256(entry.path()));
    metadata.object["format"] = Json::number("1"); metadata.object["source_sha256"] = Json::string(key);
    metadata.object["files"] = std::move(files); write(tree/"graphics.json", caml::json_dump(metadata)+"\n");
    bool previous = fs::exists(output);
    if (previous) fs::rename(output, stage.path/"previous");
    try { fs::rename(tree, output); }
    catch (...) {
        if (previous) {
            try { fs::rename(stage.path/"previous", output); }
            catch (...) { stage.retain = true; throw std::runtime_error("Graphics rollback failed; recovery directory: "+stage.path.string()); }
        }
        throw;
    }
}
int main(int argc, char **argv) {
    try {
        auto root = root_path(); fs::path output = root/"build/graphics";
        bool check = false, force = false; std::string entry = "rogloglo";
        for (int i = 1; i < argc; ++i) {
            std::string option = argv[i];
            if (option == "--output" && i+1 < argc) output = fs::absolute(argv[++i]);
            else if (option == "--xlib") entry = "x11";
            else if (option == "--widgets") entry = "rogloglo";
            else if (option == "--check") check = true;
            else if (option == "--force") force = true;
            else throw std::runtime_error("usage: caml-graphics [--xlib|--widgets|--check] [--output DIR] [--force]");
        }
        output = fs::weakly_canonical(output);
        auto relative = output.lexically_relative(root);
        require(!relative.empty() && *relative.begin() != "." &&
                (*relative.begin() == ".." || *relative.begin() == "build"),
                "Graphics output must be under build/ or outside the source tree");
        require(relative != fs::path("build"), "Select a graphics subdirectory under build/");
        auto key = fingerprint(root, output);
        if (check) return current(output, key) ? 0 : 1;
        prepare(root, output, key, force);
        std::cout << (output/entry).string() << '\n'; return 0;
    } catch (const std::exception &error) { std::cerr << "Caml graphics: " << error.what() << '\n'; return 1; }
}
