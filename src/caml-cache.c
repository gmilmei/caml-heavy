#define _GNU_SOURCE
#include "sha256.h"
#include "cache-directory.h"
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <regex.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

struct text { char *data; size_t size, capacity; };
static char *project_root(void);
static int regular(const char *path);
static void fail(const char *format, ...) {
    va_list args;
    fprintf(stderr, "caml-cache: ");
    va_start(args, format); vfprintf(stderr, format, args); va_end(args);
    fputc('\n', stderr); exit(1);
}
static void add(struct text *out, const char *data, size_t size) {
    size_t needed;
    if (size > SIZE_MAX - out->size - 1) fail("input is too large");
    needed = out->size + size + 1;
    if (needed > out->capacity) {
        char *next;
        out->capacity = needed < 256 ? 256 : needed <= SIZE_MAX / 2 ? needed * 2 : needed;
        next = realloc(out->data, out->capacity);
        if (!next) fail("out of memory");
        out->data = next;
    }
    if (size) memcpy(out->data + out->size, data, size);
    out->size += size; out->data[out->size] = 0;
}
static char *format(const char *pattern, ...) {
    char *result; va_list args;
    va_start(args, pattern);
    if (vasprintf(&result, pattern, args) < 0) fail("out of memory");
    va_end(args); return result;
}
static struct text read_file(const char *path, int textual) {
    struct text out = {0}; char block[32768]; ssize_t count; struct stat info;
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) fail("cannot open %s: %s", path, strerror(errno));
    if (fstat(fd, &info) || !S_ISREG(info.st_mode)) fail("expected a regular file: %s", path);
    for (;;) {
        count = read(fd, block, sizeof(block));
        if (count < 0 && errno == EINTR) continue;
        if (count < 0) fail("cannot read %s: %s", path, strerror(errno));
        if (!count) break;
        add(&out, block, (size_t)count);
    }
    close(fd); add(&out, "", 0);
    if (textual) {
        size_t from, to = 0;
        for (from = 0; from < out.size; ++from) {
            char byte = out.data[from];
            if (!byte) fail("NUL in text file: %s", path);
            if (byte == '\r') {
                byte = '\n';
                if (from + 1 < out.size && out.data[from+1] == '\n') ++from;
            }
            out.data[to++] = byte;
        }
        out.size = to; out.data[to] = 0;
    }
    return out;
}
static void write_all(int fd, const char *data, size_t size) {
    while (size) {
        ssize_t count = write(fd, data, size);
        if (count < 0 && errno == EINTR) continue;
        if (count <= 0) fail("cannot write file: %s", strerror(errno));
        data += count; size -= (size_t)count;
    }
}
static void publish(const char *path, const char *data, size_t size) {
    char *temporary = format("%s.tmp.XXXXXX", path);
    int fd = mkstemp(temporary), error = 0;
    if (fd < 0) fail("cannot create %s: %s", temporary, strerror(errno));
    write_all(fd, data, size);
    if (fsync(fd)) error = errno;
    if (close(fd) && !error) error = errno;
    if (!error && rename(temporary, path)) error = errno;
    if (error) { unlink(temporary); fail("cannot publish %s: %s", path, strerror(error)); }
    free(temporary);
}
static void expression(regex_t *regex, const char *pattern) {
    if (regcomp(regex, pattern, REG_EXTENDED)) fail("invalid internal expression");
}
/* Replace a match with its first capture followed by a literal replacement. */
static struct text replace(const char *input, const char *pattern, const char *replacement, size_t *count) {
    struct text out = {0}; regex_t regex; regmatch_t match[2];
    expression(&regex, pattern); *count = 0;
    while (!regexec(&regex, input, 2, match, 0)) {
        if (!match[0].rm_eo) fail("empty internal match");
        add(&out, input, (size_t)match[0].rm_so);
        if (match[1].rm_so >= 0)
            add(&out, input + match[1].rm_so, (size_t)(match[1].rm_eo - match[1].rm_so));
        add(&out, replacement, strlen(replacement));
        input += match[0].rm_eo; ++*count;
    }
    add(&out, input, strlen(input)); regfree(&regex); return out;
}
#define STAMP_PATTERN "(static const char GTllmodule[0-9]+\\[\\][[:space:]]*=[[:space:]]*)\"[^\"]*\""
static struct text normalize(const char *input) {
    struct text stripped = {0}, stamped, renamed; size_t i = 0, count;
    /* Strings protect embedded comment delimiters, just as the old tokenizer did. */
    while (input[i]) {
        size_t start = i;
        if (input[i] == '"') {
            ++i;
            while (input[i] && input[i] != '"') {
                if (input[i] == '\\' && input[i+1]) i += 2;
                else ++i;
            }
            if (input[i]) ++i;
        } else if (input[i] == '/' && input[i+1] == '*') {
            const char *end = strstr(input+i+2, "*/");
            if (end) { i = (size_t)(end-input) + 2; continue; }
            ++i;
        } else ++i;
        add(&stripped, input+start, i-start);
    }
    add(&stripped, "", 0);
    stamped = replace(stripped.data, STAMP_PATTERN, "\"TIMESTAMP\"", &count);
    renamed = replace(stamped.data, "llmodule[0-9]+", "llmodule", &count);
    free(stripped.data); free(stamped.data); return renamed;
}
static char *capture(const char *input, const char *pattern) {
    regex_t regex; regmatch_t matches[2]; char *result = NULL;
    expression(&regex, pattern);
    if (!regexec(&regex, input, 2, matches, 0) && matches[1].rm_so >= 0)
        result = strndup(input+matches[1].rm_so, (size_t)(matches[1].rm_eo-matches[1].rm_so));
    regfree(&regex); return result;
}
static char *suffix(const char *path, const char *extension) {
    char *copy = strdup(path), *dot, *result;
    if (!copy) fail("out of memory");
    dot = strrchr(copy, '.');
    if (!dot || strchr(dot, '/')) fail("source has no extension: %s", path);
    *dot = 0; result = format("%s%s", copy, extension); free(copy); return result;
}
static void digest_file(struct caml_sha256 *digest, const char *path) {
    struct text data = read_file(path, 0);
    caml_sha256_update(digest, data.data, data.size); free(data.data);
}
static void python_repr(struct text *out, const char *input) {
    char quote = strchr(input, '\'') && !strchr(input, '"') ? '"' : '\'';
    const unsigned char *p = (const unsigned char *)input;
    add(out, &quote, 1);
    for (; *p; ++p) {
        char escaped[5];
        if (*p == quote || *p == '\\') { add(out, "\\", 1); add(out, (const char *)p, 1); }
        else if (*p == '\n') add(out, "\\n", 2);
        else if (*p == '\r') add(out, "\\r", 2);
        else if (*p == '\t') add(out, "\\t", 2);
        else if (*p < 32 || *p == 127) { snprintf(escaped, sizeof(escaped), "\\x%02x", *p); add(out, escaped, 4); }
        else add(out, (const char *)p, 1);
    }
    add(out, &quote, 1);
}
static void runtime_key(const char *include, const char **flags, size_t count, unsigned char key[32]) {
    struct caml_sha256 digest; struct text representation = {0};
    static const char prefix[] = "caml-gell-cache-v1";
    const char *headers[] = {"lelispc.h", "lldata.h", "llc.h"}; size_t i;
    caml_sha256_init(&digest); caml_sha256_update(&digest, prefix, sizeof(prefix));
    for (i = 0; i < 3; ++i) {
        char *path = format("%s/%s", include, headers[i]);
        digest_file(&digest, path); free(path);
    }
    {
        char *root = project_root(), *bundled = format("%s/runtime/lelisp/bin/lelisp64bin", root);
        digest_file(&digest, regular(bundled) ? bundled : "/usr/lib64/lelisp/C/lelisp64bin");
        free(bundled); free(root);
    }
    add(&representation, "[", 1);
    for (i = 0; i < count; ++i) {
        if (i) add(&representation, ", ", 2);
        if (flags[i] == include) {
            char *root = project_root(), *bundled = format("%s/runtime/lelisp/include", root);
            python_repr(&representation, !strcmp(include, bundled) ? "@caml-runtime/include" : flags[i]);
            free(bundled); free(root);
        } else python_repr(&representation, flags[i]);
    }
    add(&representation, "]", 1);
    caml_sha256_update(&digest, representation.data, representation.size);
    caml_sha256_final(&digest, key); free(representation.data);
}
static char *project_root(void) {
    char path[PATH_MAX], *last; ssize_t size = readlink("/proc/self/exe", path, sizeof(path)-1);
    if (size < 0 || (size_t)size >= sizeof(path)-1) fail("cannot locate cache executable");
    path[size] = 0;
    last = strrchr(path, '/'); if (!last) fail("invalid executable path"); *last = 0;
    last = strrchr(path, '/'); if (!last) fail("invalid project path"); *last = 0;
    return strdup(path);
}
static char *cache_directory(void) {
    char *root = project_root(), *base = caml_cache_base(root), *path;
    if (!base && errno) fail("cannot select cache directory: %s", strerror(errno));
    if (base && caml_make_private_directories(base)) fail("cannot create user cache: %s", strerror(errno));
    path = base ? format("%s/gell", base) : format("%s/build/cache", root);
    free(base);
    free(root); return path;
}
static int regular(const char *path) { struct stat info; return !stat(path, &info) && S_ISREG(info.st_mode); }
static int compile(const char *source, const char *output, const char **flags, size_t count) {
    char *args[32]; size_t i, n = 0; int status; pid_t child, waited;
    args[n++] = "/usr/bin/gcc";
    for (i = 0; i < count; ++i) args[n++] = (char *)flags[i];
    args[n++] = "-o"; args[n++] = (char *)output; args[n++] = (char *)source; args[n++] = "-lm"; args[n] = NULL;
    child = fork(); if (child < 0) fail("cannot start compiler: %s", strerror(errno));
    if (!child) { execv(args[0], args); _exit(127); }
    do { waited = waitpid(child, &status, 0); } while (waited < 0 && errno == EINTR);
    return waited > 0 && WIFEXITED(status) && !WEXITSTATUS(status);
}
static int safe_stamp(const char *text) {
    const unsigned char *p = (const unsigned char *)text;
    if (!text) return 0;
    for (; *p; ++p) if (*p < 32 || *p >= 127 || *p == '"' || *p == '\\') return 0;
    return 1;
}
static void patch(const char *source, const char *descriptor, const char *stamp) {
    char *path = suffix(source, ".le"), *replacement = format("\"%s\" \"%s\"", descriptor, stamp);
    struct text text = read_file(path, 1), elaboration, functions; size_t count;
    elaboration = replace(text.data, "(\\(defcelaborate[[:space:]]*)\"[^\"]*\"[[:space:]]*\"[^\"]*\"", replacement, &count);
    if (count != 1) fail("expected one elaboration descriptor in %s", path);
    free(replacement); replacement = format("\"%s\"", descriptor);
    functions = replace(elaboration.data, "(\\(defcsetfn[[:space:]]+'[^[:space:]()]+[[:space:]]+)\"[^\"]*\"", replacement, &count);
    /* Keep the fresh #:caml:take-literals name and all function/literal data. */
    publish(path, functions.data, functions.size);
    free(path); free(replacement); free(text.data); free(elaboration.data); free(functions.data);
}
int main(int argc, char **argv) {
    const char *include = getenv("LELISP_INCLUDE");
    const char *flags[] = {"-std=gnu89", "-O2", "-fPIC", "-shared", "-DLLC64BITS",
        "-Wno-int-to-pointer-cast", "-Wno-pointer-to-int-cast", "-I", NULL, "-Wl,-z,relro,-z,now"};
    const size_t flag_count = sizeof(flags)/sizeof(flags[0]);
    unsigned char runtime[32], digest[32]; char key[65]; struct caml_sha256 sha;
    char *source, *header_path, *descriptor, *stamp, *cache, *binary, *metadata, *lock_path;
    struct text code, header, normalized_code, normalized_header; int lock, hit = 0;
    int key_only = argc == 3 && !strcmp(argv[1], "--key");
    if (argc != 3) fail("usage: caml-cache SOURCE OUTPUT; or caml-cache --key SOURCE");
    if (!include) {
        char *root = project_root(), *bundled = format("%s/runtime/lelisp/include", root);
        char *probe = format("%s/lelispc.h", bundled);
        include = regular(probe) ? bundled : "/usr/lib64/lelisp/C/include";
        if (include != bundled) free(bundled);
        free(root); free(probe);
    }
    flags[8] = include;
    source = realpath(argv[key_only ? 2 : 1], NULL);
    if (!source) fail("cannot resolve source: %s", strerror(errno));
    header_path = suffix(source, ".h"); code = read_file(source, 1); header = read_file(header_path, 1);
    descriptor = capture(header.data, "struct GellModule (GZllmodule[0-9]+)[[:space:]]*=");
    stamp = capture(header.data, "static const char GTllmodule[0-9]+\\[\\][[:space:]]*=[[:space:]]*\"([^\"]*)\"");
    if (!descriptor || !safe_stamp(stamp)) fail("invalid generated module metadata in %s", header_path);
    runtime_key(include, flags, flag_count, runtime);
    normalized_code = normalize(code.data); normalized_header = normalize(header.data);
    caml_sha256_init(&sha); caml_sha256_update(&sha, runtime, sizeof(runtime));
    caml_sha256_update(&sha, normalized_code.data, normalized_code.size); caml_sha256_update(&sha, "", 1);
    caml_sha256_update(&sha, normalized_header.data, normalized_header.size);
    caml_sha256_final(&sha, digest); caml_sha256_hex(digest, key);
    if (key_only) { puts(key); return 0; }
    {
        const char *capture_directory = getenv("CAML_BASE_CAPTURE");
        const char *base_directory = getenv("CAML_BASE_BUILD");
        const char *filename = strrchr(source, '/');
        char *stem = strdup(filename ? filename+1 : source), *dot;
        if (!stem) fail("out of memory");
        dot = strrchr(stem, '.'); if (dot) *dot = 0;
        if (capture_directory && *capture_directory) {
            char *path = format("%s/%s.c", capture_directory, stem);
            char *json = format("{\"descriptor\":\"%s\",\"stamp\":\"%s\",\"key\":\"%s\"}\n", descriptor, stamp, key);
            publish(path, code.data, code.size); free(path);
            path = format("%s/%s.h", capture_directory, stem);
            publish(path, header.data, header.size); free(path);
            path = format("%s/%s.json", capture_directory, stem);
            publish(path, json, strlen(json)); free(path); free(json);
        }
        if (base_directory && *base_directory) {
            char *path = format("%s/%s.json", base_directory, stem);
            struct text saved = read_file(path, 1);
            char *saved_key = capture(saved.data, "\"key\"[[:space:]]*:[[:space:]]*\"([0-9a-f]+)\"");
            char *base_descriptor = capture(saved.data, "\"descriptor\"[[:space:]]*:[[:space:]]*\"(caml_base_llmodule[0-9]+)\"");
            char *base_stamp = capture(saved.data, "\"stamp\"[[:space:]]*:[[:space:]]*\"([^\"]*)\"");
            if (!saved_key || strcmp(saved_key, key) || !base_descriptor || !safe_stamp(base_stamp))
                fail("base module changed between translation passes: %s", stem);
            patch(source, base_descriptor, base_stamp);
            free(path); free(saved.data); free(saved_key); free(base_descriptor); free(base_stamp); free(stem);
            return 0;
        }
        free(stem);
    }
    cache = cache_directory();
    if (mkdir(cache, 0755) && errno != EEXIST) fail("cannot create cache: %s", strerror(errno));
    binary = format("%s/%s.so", cache, key); metadata = format("%s/%s.json", cache, key);
    lock_path = format("%s/%s.lock", cache, key);
    lock = open(lock_path, O_CREAT | O_RDWR | O_CLOEXEC, 0600);
    if (lock < 0 || flock(lock, LOCK_EX)) fail("cannot lock cache: %s", strerror(errno));
    if (regular(binary) && regular(metadata)) {
        struct text saved = read_file(metadata, 1);
        char *old_descriptor = capture(saved.data, "\"descriptor\"[[:space:]]*:[[:space:]]*\"(GZllmodule[0-9]+)\"");
        char *old_stamp = capture(saved.data, "\"stamp\"[[:space:]]*:[[:space:]]*\"([^\"]*)\"");
        if (old_descriptor && safe_stamp(old_stamp)) {
            struct text blob = read_file(binary, 0);
            /* Detect an interrupted binary/metadata publication or damaged entry. */
            if (blob.size >= 64 && !memcmp(blob.data, "\177ELF\002\001\001", 7) &&
                (unsigned char)blob.data[16] == 3 && !blob.data[17] &&
                (unsigned char)blob.data[18] == 62 && !blob.data[19] &&
                memmem(blob.data, blob.size, old_descriptor, strlen(old_descriptor)+1) &&
                memmem(blob.data, blob.size, old_stamp, strlen(old_stamp)+1)) {
                patch(source, old_descriptor, old_stamp); publish(argv[2], blob.data, blob.size); hit = 1;
            }
            free(blob.data);
        }
        free(saved.data); free(old_descriptor); free(old_stamp);
    }
    if (!hit) {
        /* Keep compiler scratch output with the caller's managed source files. */
        char *temporary = format("%s.compile-XXXXXX", source), *json;
        struct text blob; int fd = mkstemp(temporary), success;
        if (fd < 0) fail("cannot create compiler output: %s", strerror(errno));
        close(fd); success = compile(source, temporary, flags, flag_count);
        if (!success) { unlink(temporary); fail("native compilation failed"); }
        blob = read_file(temporary, 0); unlink(temporary);
        json = format("{\"descriptor\": \"%s\", \"stamp\": \"%s\"}", descriptor, stamp);
        publish(binary, blob.data, blob.size); publish(metadata, json, strlen(json));
        publish(argv[2], blob.data, blob.size); free(temporary); free(json); free(blob.data);
    }
    close(lock);
    {
        char *path = format("%s/events.log", cache), *entry = format("%s %s %s\n", hit ? "HIT" : "MISS", key, source);
        int fd = open(path, O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC, 0600);
        if (fd < 0) fail("cannot open cache log: %s", strerror(errno));
        write_all(fd, entry, strlen(entry)); close(fd); free(path); free(entry);
    }
    free(source); free(header_path); free(descriptor); free(stamp); free(cache); free(binary); free(metadata); free(lock_path);
    free(code.data); free(header.data); free(normalized_code.data); free(normalized_header.data);
    return 0;
}
