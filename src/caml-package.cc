// Stage and publish relocatable Caml Heavy installations and archives.
#include "native-json.hh"
#include "sha256.h"
#include <algorithm>
#include <array>
#include <cerrno>
#include <fcntl.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <set>
#include <stdexcept>
#include <sys/file.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>
namespace fs = std::filesystem;
using caml::Json;
static const std::string marker = "Caml Heavy installation v1\n";
static const std::string wrapper_marker = "# Caml Heavy installed launcher\n";
static void require(bool ok, const std::string &message) {
    if (!ok)
        throw std::runtime_error(message);
}
static fs::path root_path() {
    std::array<char, 4096> data;
    ssize_t size = readlink("/proc/self/exe", data.data(), data.size() - 1);
    require(size > 0 && size_t(size) < data.size() - 1, "Cannot locate package tool");
    return fs::path(std::string(data.data(), size_t(size))).parent_path().parent_path();
}
static std::string read_text(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    require(bool(file), "Cannot read " + path.string());
    std::string data((std::istreambuf_iterator<char>(file)), {});
    require(!file.bad(), "Cannot read " + path.string());
    return data;
}
static void write_text(const fs::path &path, const std::string &data,
                       fs::perms mode = fs::perms(0644)) {
    fs::create_directories(path.parent_path());
    std::ofstream file(path, std::ios::binary);
    require(bool(file), "Cannot create " + path.string());
    file << data;
    file.close();
    require(bool(file), "Cannot write " + path.string());
    fs::permissions(path, mode);
}
static void writable(const fs::path &path) {
    if (!fs::is_directory(fs::symlink_status(path)))
        return;
    fs::permissions(path, fs::perms::owner_all, fs::perm_options::add);
    for (const auto &entry : fs::directory_iterator(path))
        writable(entry.path());
}
struct Temporary {
    fs::path path;
    bool retain = false;
    explicit Temporary(const fs::path &parent) {
        fs::create_directories(parent);
        std::string pattern = (parent / ".caml-heavy-stage-XXXXXX").string();
        require(mkdtemp(pattern.data()), "Cannot create package staging directory");
        path = pattern;
    }
    ~Temporary() {
        if (retain)
            return;
        try {
            writable(path);
            fs::remove_all(path);
        } catch (const std::exception &error) {
            std::cerr << "Caml package cleanup: " << error.what() << '\n';
        }
    }
};
struct Lease {
    int fd;
    explicit Lease(const fs::path &root, bool exclusive = false) {
        fd = open((root / "build/.image-use.lock").c_str(), O_RDONLY | O_CLOEXEC);
        require(fd >= 0, "Missing image lock; run make image first");
        if (flock(fd, exclusive ? LOCK_EX | LOCK_NB : LOCK_SH)) {
            close(fd);
            throw std::runtime_error("Stop active Caml sessions before replacing the installation");
        }
    }
    ~Lease() {
        close(fd);
    }
};
static int run(std::vector<std::string> command) {
    std::vector<char *> args;
    for (auto &word : command)
        args.push_back(word.data());
    args.push_back(nullptr);
    pid_t child = fork();
    require(child >= 0, "Cannot start package subprocess");
    if (!child) {
        execv(args[0], args.data());
        _exit(127);
    }
    int status;
    pid_t waited;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited < 0 && errno == EINTR);
    return waited > 0 && WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}
static void stage_file(const fs::path &source, const fs::path &target) {
    require(fs::is_regular_file(fs::symlink_status(source)),
            "Expected a regular distribution file: " + source.string());
    fs::create_directories(target.parent_path());
    fs::copy_file(source, target, fs::copy_options::overwrite_existing);
    fs::permissions(
        target,
        fs::perms((fs::status(source).permissions() & fs::perms(0111)) != fs::perms::none ? 0755
                                                                                          : 0644));
    fs::last_write_time(target, fs::last_write_time(source));
}
static void copy_tree(const fs::path &source, const fs::path &target) {
    fs::create_directories(target);
    for (const auto &entry : fs::directory_iterator(source)) {
        auto name = entry.path().filename();
        auto extension = entry.path().extension();
        if (name == ".build" || name == "__pycache__" || extension == ".py" || extension == ".pyc")
            continue;
        require(!fs::is_symlink(entry.symlink_status()),
                "Unexpected distribution symlink: " + entry.path().string());
        if (entry.is_directory())
            copy_tree(entry.path(), target / name);
        else
            stage_file(entry.path(), target / name);
    }
}
static void copy_docs(const fs::path &source, const fs::path &target, bool pdf_only) {
    if (!pdf_only) { copy_tree(source, target); return; }
    fs::create_directories(target);
    for (const auto &entry : fs::directory_iterator(source)) {
        auto name = entry.path().filename();
        if (name == "v2") {
            for (const char *manual : {"manual", "primer"})
                for (const auto &file : fs::directory_iterator(entry.path()/manual))
                    if (file.path().extension() == ".pdf")
                        stage_file(file.path(), target/name/manual/file.path().filename());
        } else if (entry.is_directory()) copy_tree(entry.path(), target/name);
        else stage_file(entry.path(), target/name);
    }
}
static std::string sha256(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    require(bool(file), "Cannot hash " + path.string());
    caml_sha256 state;
    caml_sha256_init(&state);
    std::array<char, 65536> buffer;
    while (file) {
        file.read(buffer.data(), buffer.size());
        caml_sha256_update(&state, buffer.data(), size_t(file.gcount()));
    }
    require(file.eof(), "Cannot hash " + path.string());
    unsigned char bytes[32];
    char result[65];
    caml_sha256_final(&state, bytes);
    caml_sha256_hex(bytes, result);
    return result;
}
static std::string version(const fs::path &root) {
    auto value = read_text(root/"VERSION");
    while (!value.empty() && (value.back() == '\n' || value.back() == '\r')) value.pop_back();
    require(!value.empty() && value.size() <= 64 &&
            std::all_of(value.begin(), value.end(), [](unsigned char c) {
                return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
                       (c >= 'A' && c <= 'Z') || c == '.' || c == '-' || c == '+';
            }), "Invalid distribution version");
    return value;
}
static void payload(const fs::path &root, const fs::path &target, bool pdf_docs, bool rpm_sources = false) {
    for (const char *name : {"src", "bin", "lib", "examples", "man", "runtime"})
        copy_tree(root / name, target / name);
    copy_docs(root/"docs", target/"docs", pdf_docs);
    if (rpm_sources) copy_tree(root/"rpm", target/"rpm");
    const bool graphics = fs::exists(root/"build/graphics/graphics.json");
    if (graphics) {
        require(!run({(root/"build/caml-graphics").string(), "--check"}),
                "Prepared graphics are outdated; run make graphics");
        auto text = read_text(root/"build/graphics/graphics.json");
        auto metadata = caml::JsonReader(text).parse();
        const auto &files = metadata.at("files");
        require(files.kind == Json::Object, "Invalid graphics inventory");
        for (const auto &[name, value] : files.object) {
            (void)value;
            require(!name.empty() && fs::path(name).filename() == name, "Invalid graphics filename");
            stage_file(root/"build/graphics"/name, target/"build/graphics"/name);
        }
        stage_file(root/"build/graphics/graphics.json", target/"build/graphics/graphics.json");
    }
    // Keep native image-validation inputs, without the development harnesses.
    copy_tree(root / "tests/lisp", target / "tests/lisp");
    for (const auto &entry : fs::directory_iterator(root / "tests"))
        if (entry.is_regular_file() &&
            (entry.path().extension() == ".ml" || entry.path().filename() == "statistics-probe.c" ||
             entry.path().filename() == "lambda.ly"))
            stage_file(entry.path(), target / "tests" / entry.path().filename());
    for (const char *name : {"Makefile", "README.md", "COPYRIGHT", "VERSION"})
        stage_file(root / name, target / name);
    for (const char *name : {"caml", "caml-native", "caml-cache", "caml-base", "caml-graphics", "caml-session", "camlyacc",
                             "caml-image", "caml-package", "sha256.o", "statistics-runtime.so",
                             "streams-runtime.so", "foreign-runtime.so", "session-runtime.so",
                             "image-relocate.so", "caml.core", "caml-image.json"})
        stage_file(root / "build" / name, target / "build" / name);
    std::string text = read_text(root / "build/caml-image.json");
    Json manifest = caml::JsonReader(text).parse();
    const Json &modules = manifest.at("modules");
    require(modules.kind == Json::Array && !modules.array.empty(),
            "Missing module inventory; rebuild the image");
    std::set<std::string> names;
    for (const auto &item : modules.array) {
        std::string name = item.string();
        require(!name.empty() && name.find('\0') == std::string::npos &&
                    fs::path(name).filename() == name && fs::path(name).extension() == ".so" &&
                    names.insert(name).second,
                "Invalid module inventory");
        stage_file(root / "build/caml.core.modules" / name,
                   target / "build/caml.core.modules" / name);
    }
    write_text(target / "build/.image-use.lock", "");
    write_text(target / "runtime/installed", marker);
    Json distribution;
    distribution.kind = Json::Object;
    Json files;
    files.kind = Json::Object;
    for (const auto &entry : fs::recursive_directory_iterator(target))
        if (entry.is_regular_file())
            files.object[entry.path().lexically_relative(target).generic_string()] =
                Json::string(sha256(entry.path()));
    distribution.object["format"] = Json::number("1");
    distribution.object["product"] = Json::string("Caml Heavy V"+version(root)+" for Linux/x86_64");
    distribution.object["files"] = std::move(files);
    write_text(target / "DISTRIBUTION.json", caml::json_dump(distribution) + '\n');
    require(!run({(target / "build/caml-session").string(), "--available"}),
            "Staged image does not match the copied runtime and sources");
    if (graphics) require(!run({(target/"build/caml-graphics").string(), "--check"}),
                          "Staged graphics do not match the copied sources");
}
static std::string quote(const std::string &value) {
    std::string result = "'";
    for (char c : value)
        result += c == '\'' ? "'\"'\"'" : std::string(1, c);
    return result + '\'';
}
struct Publication {
    fs::path source, target, backup;
    bool moved_old = false, published = false;
};
static void outside_sources(const fs::path &root, const fs::path &target) {
    auto destination = fs::weakly_canonical(target);
    for (const char *name : {"src", "bin", "lib", "examples", "man", "runtime", "docs", "tests", "rpm"}) {
        auto relative = destination.lexically_relative(fs::weakly_canonical(root / name));
        require(relative.empty() || *relative.begin() == "..",
                "Package destination must be outside copied source directories");
    }
}
static void managed_files(const fs::path &directory, const std::set<std::string> &known) {
    for (const auto &entry : fs::recursive_directory_iterator(directory)) {
        if (fs::is_directory(entry.symlink_status()))
            continue;
        std::string relative = entry.path().lexically_relative(directory).generic_string();
        require(known.count(relative),
                "Installation contains an unmanaged file; move it before updating: " +
                    entry.path().string());
    }
}
struct RollbackFailure : std::runtime_error {
    using std::runtime_error::runtime_error;
};
static void publish(std::vector<Publication> &items) {
    try {
        for (auto &item : items) {
            if (fs::exists(item.target) || fs::is_symlink(fs::symlink_status(item.target))) {
                fs::rename(item.target, item.backup);
                item.moved_old = true;
            }
            fs::rename(item.source, item.target);
            item.published = true;
        }
    } catch (...) {
        auto failure = std::current_exception();
        try {
            for (auto item = items.rbegin(); item != items.rend(); ++item) {
                if (item->published) {
                    writable(item->target);
                    fs::remove_all(item->target);
                }
                if (item->moved_old)
                    fs::rename(item->backup, item->target);
            }
        } catch (const std::exception &error) {
            throw RollbackFailure(std::string("Installation rollback failed: ") + error.what());
        }
        std::rethrow_exception(failure);
    }
}
static void install(const fs::path &root, const fs::path &prefix, const fs::path &destdir, bool pdf_docs) {
    require(prefix.is_absolute() && prefix.lexically_normal() != fs::path("/"),
            "An absolute non-root install prefix is required");
    fs::path base = destdir.empty() ? prefix.lexically_normal()
                                    : destdir / prefix.lexically_normal().relative_path();
    fs::path destination = base / "libexec/caml-heavy";
    outside_sources(root, destination);
    require(fs::weakly_canonical(destination) != fs::weakly_canonical(root),
            "Install from a source tree or a different prepared tree");
    bool existing = fs::exists(destination);
    require(!existing || read_text(destination / "runtime/installed") == marker,
            "Refusing to replace an unrecognized installation directory");
    for (const char *name : {"caml", "camlyacc"}) {
        auto command = base / "bin" / name;
        if (fs::exists(command))
            require(read_text(command).find(wrapper_marker) != std::string::npos,
                    "Refusing to replace an unrelated command: " + command.string());
        auto manual = base / "share/man/man1" / (std::string(name) + ".1");
        require(!fs::exists(manual) || existing,
                "Refusing to replace an unrelated manpage: " + manual.string());
    }
    fs::path docs = base / "share/doc/caml-heavy";
    require(!fs::exists(docs) || (existing && fs::is_regular_file(docs / ".caml-heavy-installed")),
            "Refusing to replace unrelated documentation");
    if (existing) {
        std::string text = read_text(destination / "DISTRIBUTION.json");
        Json previous = caml::JsonReader(text).parse();
        const Json &files = previous.at("files");
        require(files.kind == Json::Object, "Invalid installed file inventory");
        std::set<std::string> program_files{"DISTRIBUTION.json"},
            doc_files{".caml-heavy-installed", "README.md", "COPYRIGHT"};
        for (const auto &[name, value] : files.object) {
            (void)value;
            program_files.insert(name);
            if (name.rfind("docs/", 0) == 0)
                doc_files.insert(name);
        }
        managed_files(destination, program_files);
        if (fs::exists(docs))
            managed_files(docs, doc_files);
    }
    std::unique_ptr<Lease> target_lease;
    if (existing)
        target_lease = std::make_unique<Lease>(destination, true);
    Temporary program(destination.parent_path()), commands(base / "bin"),
        documentation(docs.parent_path()), manuals(base / "share/man/man1");
    payload(root, program.path / "tree", pdf_docs);
    std::vector<Publication> items{{program.path / "tree", destination, program.path / "previous"}};
    for (const char *name : {"caml", "camlyacc"}) {
        auto relative = (destination / "bin" / name).lexically_relative(base / "bin");
        auto wrapper = "#!/bin/sh\n" + wrapper_marker +
                       "set -eu\ntask_bin=$(CDPATH= cd -- \"$(dirname -- \"$0\")\" && pwd)\nexec "
                       "\"$task_bin\"/" +
                       quote(relative.generic_string()) + " \"$@\"\n";
        write_text(commands.path / name, wrapper, fs::perms(0755));
        items.push_back({commands.path / name, base / "bin" / name,
                         commands.path / (std::string(name) + ".previous")});
        stage_file(root / "man/man1" / (std::string(name) + ".1"),
                   manuals.path / (std::string(name) + ".1"));
        items.push_back({manuals.path / (std::string(name) + ".1"),
                         base / "share/man/man1" / (std::string(name) + ".1"),
                         manuals.path / (std::string(name) + ".previous")});
    }
    copy_docs(root / "docs", documentation.path / "docs/docs", pdf_docs);
    stage_file(root / "README.md", documentation.path / "docs/README.md");
    stage_file(root / "COPYRIGHT", documentation.path / "docs/COPYRIGHT");
    write_text(documentation.path / "docs/.caml-heavy-installed", marker);
    items.push_back({documentation.path / "docs", docs, documentation.path / "previous"});
    try {
        publish(items);
    } catch (const RollbackFailure &) {
        for (auto *stage : {&program, &commands, &documentation, &manuals}) {
            stage->retain = true;
            std::cerr << "Retained installation recovery directory: " << stage->path << '\n';
        }
        throw;
    }
    std::cout << "Installed Caml Heavy under " << base << '\n';
}
static void archive(const fs::path &root, const fs::path &output, bool pdf_docs) {
    outside_sources(root, output);
    require(output.filename().string().size() >= 7 &&
            output.filename().string().substr(output.filename().string().size()-7) == ".tar.xz",
            "Distribution archive must use the .tar.xz suffix");
    Temporary stage(output.parent_path());
    auto directory = "caml-heavy-"+version(root);
    payload(root, stage.path / directory, pdf_docs, true);
    const char *epoch = getenv("SOURCE_DATE_EPOCH");
    std::string time = epoch && *epoch ? epoch : "0";
    require(std::all_of(time.begin(), time.end(), [](char c) { return c >= '0' && c <= '9'; }),
            "Invalid SOURCE_DATE_EPOCH");
    auto temporary = stage.path / "archive.tar.xz";
    require(!run({"/usr/bin/tar", "--sort=name", "--owner=0", "--group=0", "--numeric-owner",
                  "--mtime=@" + time, "-cJf", temporary.string(), "-C", stage.path.string(),
                  directory}),
            "Cannot create distribution archive");
    fs::permissions(temporary, fs::perms(0644));
    fs::rename(temporary, output);
    std::cout << "Created " << output << '\n';
}
int main(int argc, char **argv) {
    try {
        fs::path root = root_path(), prefix = "/usr/local", destdir, output;
        bool installation = false, pdf_docs = false;
        for (int i = 1; i < argc; ++i) {
            std::string option = argv[i];
            if (option == "--install")
                installation = true;
            else if (option == "--pdf-docs")
                pdf_docs = true;
            else if ((option == "--prefix" || option == "--destdir" || option == "--dist") &&
                     i + 1 < argc) {
                std::string value = argv[++i];
                if (option == "--prefix")
                    prefix = value;
                else if (option == "--destdir") {
                    if (!value.empty())
                        destdir = fs::absolute(value);
                } else
                    output = fs::absolute(value);
            } else
                throw std::runtime_error("usage: caml-package --install [--prefix PREFIX] "
                                         "[--destdir DIR] | --dist FILE.tar.xz [--pdf-docs]");
        }
        require(installation != !output.empty(), "Select exactly one of --install or --dist");
        Lease source(root);
        require(!run({(root / "build/caml-session").string(), "--available"}),
                "Build a current Caml image before packaging");
        if (installation)
            install(root, prefix, destdir, pdf_docs);
        else
            archive(root, output, pdf_docs);
        return 0;
    } catch (const std::exception &error) {
        std::cerr << "Caml package: " << error.what() << '\n';
        return 1;
    }
}
