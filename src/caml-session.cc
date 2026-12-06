// Native checkpoint metadata, integrity checks and publication.
#include "native-json.hh"
#include "sha256.h"
#include "runtime-config.hh"
#include <algorithm>
#include <array>
#include <cerrno>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>

namespace fs = std::filesystem;
using caml::Json;
static void require(bool condition, const std::string &message) {
    if (!condition) throw std::runtime_error(message);
}
struct File {
    int fd;
    explicit File(const fs::path &path, int flags = O_RDONLY) : fd(open(path.c_str(), flags | O_CLOEXEC)) {
        require(fd >= 0, "Cannot open " + path.string() + ": " + strerror(errno));
    }
    ~File() { close(fd); }
    File(const File &) = delete;
    File &operator=(const File &) = delete;
};
struct Digest {
    caml_sha256 state;
    Digest() { caml_sha256_init(&state); }
    void update(const std::string &text) { caml_sha256_update(&state, text.data(), text.size()); }
    void file(const fs::path &path) {
        File input(path); std::array<char, 65536> block; struct stat info;
        require(!fstat(input.fd, &info) && S_ISREG(info.st_mode), "Expected a regular file: " + path.string());
        for (;;) {
            ssize_t size = read(input.fd, block.data(), block.size());
            if (size < 0 && errno == EINTR) continue;
            require(size >= 0, "Cannot read " + path.string()); if (!size) break;
            caml_sha256_update(&state, block.data(), size_t(size));
        }
    }
    std::string hex() { unsigned char bytes[32]; char text[65]; caml_sha256_final(&state, bytes); caml_sha256_hex(bytes, text); return text; }
};
static std::string sha256(const fs::path &path) { Digest hash; hash.file(path); return hash.hex(); }
static std::string read_text(const fs::path &path) {
    File input(path); struct stat info;
    require(!fstat(input.fd, &info) && S_ISREG(info.st_mode) && info.st_size >= 0 && info.st_size <= 16*1024*1024,
            "Invalid metadata file: " + path.string());
    std::string out; std::array<char, 16384> block;
    for (;;) {
        ssize_t size = read(input.fd, block.data(), block.size());
        if (size < 0 && errno == EINTR) continue;
        require(size >= 0, "Cannot read " + path.string()); if (!size) return out;
        out.append(block.data(), size_t(size)); require(out.size() <= 16*1024*1024, "Metadata is too large");
    }
}
static Json read_json(const fs::path &path) { std::string text = read_text(path); return caml::JsonReader(text).parse(); }
static std::vector<fs::path> matching(const fs::path &directory, const std::string &extension) {
    std::vector<fs::path> paths;
    for (const auto &entry : fs::directory_iterator(directory))
        if (entry.path().extension() == extension) paths.push_back(entry.path());
    std::sort(paths.begin(), paths.end()); return paths;
}
static fs::path root_path() {
    std::array<char, 4096> path; ssize_t size = readlink("/proc/self/exe", path.data(), path.size()-1);
    require(size > 0 && size_t(size) < path.size()-1, "Cannot locate checkpoint executable");
    return fs::path(std::string(path.data(), size_t(size))).parent_path().parent_path();
}
static std::string base_fingerprint(const fs::path &root) {
    Digest hash; hash.update("caml-base-image-v2");
    std::vector<fs::path> paths{caml::runtime(root), root/"src/image-relocate.c",
                              root/"build/image-relocate.so", root/"src/runtime-config.hh",
                              root/"src/caml-base.cc", root/"src/caml-cache.c",
                              root/"build/caml-base", root/"build/caml-cache"};
    const std::set<std::string> dynamic{"console.ll", "run-file.ll"};
    for (const auto &path : matching(root/"src", ".ll"))
        if (!dynamic.count(path.filename().string()) && path.filename().string().rfind("check-", 0) != 0) paths.push_back(path);
    for (const auto &[directory, suffix] : std::vector<std::pair<fs::path, std::string>>{
             {root/"src/caml/lap", ".lo"}, {caml::include_directory(root), ".h"}})
        for (const auto &path : matching(directory, suffix)) paths.push_back(path);
    for (const char *name : {"statistics-runtime", "streams-runtime", "foreign-runtime", "session-runtime"}) {
        paths.push_back(root/(std::string("src/")+name+".c"));
        paths.push_back(root/(std::string("build/")+name+".so"));
    }
    for (const auto &path : paths) {
        fs::path relative = path.lexically_relative(root);
        hash.update(!relative.empty() && *relative.begin() != ".." ? relative.generic_string() : "external/"+path.filename().string());
        hash.file(path);
    }
    return hash.hex();
}
static std::string fingerprint(const fs::path &root) {
    Digest hash; hash.update(base_fingerprint(root));
    for (const char *name : {"session-runtime.c", "session.ll", "console.ll",
            "frontend.ll", "execution.ll", "run-file.ll", "statistics.ll", "grammar.ll",
            "camlyacc", "camlyacc.cc", "streams.ll", "streams-runtime.c", "statistics-runtime.c",
            "foreign.ll", "foreign-runtime.c", "caml-native.c", "caml-cache.c", "sha256.c", "sha256.h",
            "caml-session.cc", "native-json.hh", "caml.cc", "runtime-config.hh", "cache-directory.h"})
        hash.file(root/(std::string(name) == "camlyacc" ? "bin" : "src")/name);
    hash.file(root/"bin/caml");
    for (const char *name : {"Makefile", "build/caml-native", "build/caml-cache", "build/camlyacc", "build/session-runtime.so", "build/caml-session", "build/caml"})
        hash.file(root/name);
    return hash.hex();
}
// Directory locks allow read-only validation without creating sidecar files.
struct Lock {
    File directory;
    Lock(const fs::path &core, int mode) : directory(core.parent_path(), O_RDONLY | O_DIRECTORY) {
        int status; do { status = flock(directory.fd, mode); } while (status < 0 && errno == EINTR);
        require(!status, "Cannot lock checkpoint directory");
    }
};
static bool checksum(const std::string &text) {
    return text.size() == 64 && std::all_of(text.begin(), text.end(), [](char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'); });
}
static fs::path validate(const fs::path &root, const fs::path &core) {
    Lock lock(core, LOCK_SH);
    if (core == root/"build/caml.core") {
        Json metadata = read_json(root/"build/caml-image.json");
        require(fs::is_regular_file(core) && metadata.at("fingerprint").string() == base_fingerprint(root),
                "The base image is outdated; rebuild the Caml image");
        auto library = fs::path(core.string()+".modules")/"caml-base.so";
        require(metadata.at("library_sha256").string() == sha256(library),
                "The native base library is missing or has changed; rebuild the Caml image");
        return core.string()+".modules";
    }
    Json data = read_json(core.string()+".json");
    const Json &version = data.at("version");
    require(version.kind == Json::Number && version.text == "2" && data.at("fingerprint").string() == fingerprint(root),
            "Checkpoint belongs to a different runtime or port revision");
    require(data.at("sha256").string() == sha256(core), "Checkpoint core is incomplete or has changed");
    fs::path directory = data.at("module_directory").string(); const Json &modules = data.at("modules");
    require(!directory.empty() && !directory.is_absolute() && directory.string().find('\0') == std::string::npos &&
            std::none_of(directory.begin(), directory.end(), [](const fs::path &part) { return part == ".."; }) &&
            modules.kind == Json::Object && !modules.object.empty(), "Invalid checkpoint native module metadata");
    directory = fs::weakly_canonical(core.parent_path()/directory);
    for (const auto &[name, value] : modules.object) {
        require(!name.empty() && name != "." && name != ".." && name.find('\0') == std::string::npos &&
                fs::path(name).filename() == name && value.kind == Json::String && checksum(value.text),
                "Invalid checkpoint native module name or checksum");
        require(sha256(directory/name) == value.text, "Checkpoint native module is missing or has changed: " + name);
    }
    return directory;
}
static void sync_file(const fs::path &path, bool private_mode = false) {
    File file(path);
    require(!private_mode || !fchmod(file.fd, 0600), "Cannot protect checkpoint file");
    require(!fsync(file.fd), "Cannot flush checkpoint file");
}
static void write_metadata(const fs::path &path, const Json &metadata) {
    std::string text = caml::json_dump(metadata) + '\n';
    int fd = open(path.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
    require(fd >= 0, "Cannot create checkpoint metadata");
    int error = 0; size_t offset = 0;
    while (offset < text.size()) {
        ssize_t count = write(fd, text.data()+offset, text.size()-offset);
        if (count < 0 && errno == EINTR) continue;
        if (count <= 0) { error = errno ? errno : EIO; break; }
        offset += size_t(count);
    }
    if (!error && fsync(fd)) error = errno;
    if (close(fd) && !error) error = errno;
    if (error) { unlink(path.c_str()); throw std::runtime_error("Cannot write checkpoint metadata: " + std::string(strerror(error))); }
}
static void commit(const fs::path &root, const fs::path &stage, const fs::path &core) {
    std::string current = fingerprint(root); const char *expected = getenv("CAML_SESSION_FINGERPRINT");
    require(expected && current == expected, "Port sources changed during this session; start a fresh console");
    require(stage.parent_path() == fs::path(core.string()+".modules") && stage.filename().string().rfind("checkpoint-", 0) == 0,
            "Invalid checkpoint staging directory");
    Lock lock(core, LOCK_EX); fs::path temporary_core = stage/"image.core", modules = stage/"native.modules";
    Json data; data.kind = Json::Object; Json entries; entries.kind = Json::Object;
    for (const auto &path : matching(modules, ".so")) {
        entries.object[path.filename().string()] = Json::string(sha256(path)); sync_file(path, true);
    }
    require(!entries.object.empty(), "Checkpoint contains no native modules");
    data.object["version"] = Json::number("2"); data.object["fingerprint"] = Json::string(current);
    data.object["sha256"] = Json::string(sha256(temporary_core)); data.object["module_directory"] = Json::string(modules.lexically_relative(core.parent_path()).generic_string());
    data.object["modules"] = std::move(entries);
    sync_file(temporary_core, true);
    fs::path temporary_metadata = stage/"image.json", metadata = core.string()+".json";
    write_metadata(temporary_metadata, data);
    require(fingerprint(root) == current, "Port sources changed while saving; start a fresh console");
    fs::path old_core = stage/"previous.core", old_metadata = stage/"previous.json";
    bool backed_core = false, backed_metadata = false, published_core = false, published_metadata = false;
    try {
        if (fs::exists(core)) { require(fs::is_regular_file(core), "Invalid checkpoint target"); fs::create_hard_link(core, old_core); backed_core = true; }
        if (fs::exists(metadata)) { require(fs::is_regular_file(metadata), "Invalid checkpoint metadata target"); fs::create_hard_link(metadata, old_metadata); backed_metadata = true; }
        fs::rename(temporary_core, core); published_core = true;
        fs::rename(temporary_metadata, metadata); published_metadata = true;
        require(!fsync(lock.directory.fd), "Cannot flush checkpoint directory");
    } catch (...) {
        auto failure = std::current_exception();
        try {
            if (published_metadata) { if (backed_metadata) fs::rename(old_metadata, metadata); else fs::remove(metadata); }
            if (published_core) { if (backed_core) fs::rename(old_core, core); else fs::remove(core); }
            require(!fsync(lock.directory.fd), "Cannot flush checkpoint rollback");
        } catch (const std::exception &error) { throw std::runtime_error("Checkpoint rollback failed; previous files remain in " + stage.string() + ": " + error.what()); }
        std::error_code ignored; fs::remove(old_core, ignored); fs::remove(old_metadata, ignored);
        std::rethrow_exception(failure);
    }
    std::error_code ignored; fs::remove(old_core, ignored); fs::remove(old_metadata, ignored);
}
int main(int argc, char **argv) {
    try {
        fs::path root = root_path();
        if (argc == 2 && std::string(argv[1]) == "--fingerprint") std::cout << fingerprint(root) << '\n';
        else if (argc == 2 && std::string(argv[1]) == "--available") {
            try { validate(root, root/"build/caml.core"); return 0; } catch (...) { return 1; }
        }
        else if (argc == 2 && std::string(argv[1]) == "--base-fingerprint") std::cout << base_fingerprint(root) << '\n';
        else if (argc == 3 && std::string(argv[1]) == "--hash") std::cout << sha256(argv[2]) << '\n';
        else if (argc == 3 && std::string(argv[1]) == "--validate") validate(root, fs::weakly_canonical(fs::absolute(argv[2])));
        else if (argc == 3 && std::string(argv[1]) == "--module-directory")
            std::cout << validate(root, fs::weakly_canonical(fs::absolute(argv[2]))).string() << '\n';
        else if (argc == 4 && std::string(argv[1]) == "--commit")
            commit(root, fs::canonical(argv[2]), fs::weakly_canonical(fs::absolute(argv[3])));
        else throw std::runtime_error("usage: caml-session --fingerprint | --base-fingerprint | --hash FILE | --validate CORE | --module-directory CORE | --commit STAGE CORE");
        return 0;
    } catch (const std::exception &error) { std::cerr << "Caml checkpoint: " << error.what() << '\n'; return 1; }
}
