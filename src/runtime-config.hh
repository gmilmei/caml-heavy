// Shared runtime selection; cold bootstrap still uses the installed package.
#ifndef CAML_RUNTIME_CONFIG_HH
#define CAML_RUNTIME_CONFIG_HH
#include <string>
#include <vector>
#include <filesystem>
#include <stdexcept>
#include "cache-directory.h"
namespace caml {
inline bool installed(const std::filesystem::path &root) {
    return std::filesystem::is_regular_file(root/"runtime/installed");
}
inline std::filesystem::path state_directory() {
    const char *xdg = getenv("XDG_STATE_HOME");
    if (xdg && *xdg == '/') return std::filesystem::path(xdg)/"caml-heavy";
    const char *home = getenv("HOME");
    if (!home || *home != '/') throw std::runtime_error("HOME or an absolute XDG_STATE_HOME is required");
    return std::filesystem::path(home)/".local/state/caml-heavy";
}
inline std::string runtime(const std::filesystem::path &root) {
    auto bundled = root/"runtime/lelisp/bin/lelisp64bin";
    return std::filesystem::is_regular_file(bundled) ? bundled.string() : "/usr/lib64/lelisp/C/lelisp64bin";
}
inline std::string include_directory(const std::filesystem::path &root) {
    auto bundled = root/"runtime/lelisp/include";
    return std::filesystem::is_regular_file(bundled/"lelispc.h") ? bundled.string() : "/usr/lib64/lelisp/C/include";
}
inline std::vector<std::string> cold_command(const std::filesystem::path &root) {
    return {runtime(root), "/usr/lib64/lelisp/llib/startup.ll", "-stack", "64", "-code", "0",
            "-heap", "32768", "-float", "128", "-vector", "512", "-string", "512",
            "-symbol", "128", "-cons", "1024"};
}
inline std::string bootstrap_program() {
    return "(load-std () t t t () ())\n(load \"/usr/lib64/lelisp/C/portable-init.ll\")\n"
           "(loadfile \"src/bootstrap.ll\" t)\n(loadfile \"src/bootstrap-prelude.ll\" t)\n"
           "(loadfile \"src/bootstrap-compiler.ll\" t)\n(loadfile \"src/bootstrap-language.ll\" t)\n"
           "(loadfile \"src/run-file.ll\" t)\n";
}
}
#endif
