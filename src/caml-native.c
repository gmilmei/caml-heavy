#define _GNU_SOURCE
#include "sha256.h"
#include "cache-directory.h"
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

struct buffer { unsigned char *data; size_t size, capacity; };
static void publish(const char *path, const void *data, size_t size);
static const char *error_context = "caml-native";
static void fail(const char *format, ...) {
    va_list arguments;
    fprintf(stderr, "%s: ", error_context);
    va_start(arguments, format); vfprintf(stderr, format, arguments); va_end(arguments);
    fputc('\n', stderr);
    exit(1);
}
static void append(struct buffer *buffer, const void *data, size_t size) {
    size_t capacity;
    if (size > SIZE_MAX - buffer->size - 1) fail("input is too large");
    capacity = buffer->size + size + 1;
    if (capacity > buffer->capacity) {
        unsigned char *next;
        if (capacity < 128) capacity = 128;
        else if (capacity <= SIZE_MAX / 2) capacity *= 2;
        next = realloc(buffer->data, capacity);
        if (!next) fail("out of memory");
        buffer->data = next; buffer->capacity = capacity;
    }
    memcpy(buffer->data + buffer->size, data, size);
    buffer->size += size; buffer->data[buffer->size] = 0;
}
static void character(struct buffer *buffer, unsigned char byte) { append(buffer, &byte, 1); }
static struct buffer read_file(const char *path) {
    struct buffer result = {0};
    unsigned char data[32768];
    struct stat info;
    ssize_t count;
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) fail("cannot open %s: %s", path, strerror(errno));
    if (fstat(fd, &info) || !S_ISREG(info.st_mode)) fail("expected a regular file: %s", path);
    for (;;) {
        count = read(fd, data, sizeof(data));
        if (count < 0 && errno == EINTR) continue;
        if (count < 0) fail("cannot read %s: %s", path, strerror(errno));
        if (!count) break;
        append(&result, data, (size_t)count);
    }
    close(fd);
    return result;
}
static void write_all(int fd, const void *data, size_t size) {
    const unsigned char *bytes = data;
    while (size) {
        ssize_t count = write(fd, bytes, size);
        if (count < 0 && errno == EINTR) continue;
        if (count <= 0) fail("cannot write file: %s", strerror(errno));
        bytes += count; size -= (size_t)count;
    }
}
static char *format_string(const char *format, ...) {
    char *result;
    va_list arguments;
    va_start(arguments, format);
    if (vasprintf(&result, format, arguments) < 0) fail("out of memory");
    va_end(arguments);
    return result;
}
static void directory(const char *path) {
    struct stat info;
    if (mkdir(path, 0755) && errno != EEXIST) fail("cannot create %s: %s", path, strerror(errno));
    if (stat(path, &info) || !S_ISDIR(info.st_mode)) fail("expected a directory: %s", path);
}
static void hash(const void *data, size_t size, const char *suffix, unsigned char digest[32]) {
    struct caml_sha256 context;
    caml_sha256_init(&context);
    caml_sha256_update(&context, data, size);
    if (suffix) caml_sha256_update(&context, suffix, strlen(suffix));
    caml_sha256_final(&context, digest);
}

/* Match compact ensure_ascii JSON used by the existing cx1 stub identity. */
static uint32_t codepoint(const unsigned char **cursor) {
    const unsigned char *p = *cursor;
    uint32_t cp;
    unsigned count, i;
    if (*p < 128) { *cursor = p+1; return *p; }
    count = *p >= 0xc2 && *p <= 0xdf ? 2 : *p >= 0xe0 && *p <= 0xef ? 3 :
            *p >= 0xf0 && *p <= 0xf4 ? 4 : 0;
    if (!count) goto invalid;
    cp = *p & ((1u << (7-count)) - 1);
    for (i = 1; i < count; ++i) {
        if ((p[i] & 0xc0) != 0x80) goto invalid;
        cp = (cp << 6) | (p[i] & 63);
    }
    if ((count == 2 && cp < 128) || (count == 3 && cp < 2048) ||
        (count == 4 && cp < 65536) || cp > 0x10ffff || (cp >= 0xd800 && cp <= 0xdfff)) goto invalid;
    *cursor = p+count;
    return cp;
invalid:
    *cursor = p+1;
    return 0xdc00 + *p; /* Unix argv's surrogateescape representation. */
}
static void escape_word(struct buffer *buffer, unsigned code) {
    char text[7];
    snprintf(text, sizeof(text), "\\u%04x", code);
    append(buffer, text, 6);
}
static void json_string(struct buffer *buffer, const char *text) {
    const unsigned char *cursor = (const unsigned char *)text;
    character(buffer, '"');
    while (*cursor) {
        uint32_t cp = codepoint(&cursor);
        if (cp == '"' || cp == '\\') { character(buffer, '\\'); character(buffer, (unsigned char)cp); }
        else if (cp == 8) append(buffer, "\\b", 2);
        else if (cp == 9) append(buffer, "\\t", 2);
        else if (cp == 10) append(buffer, "\\n", 2);
        else if (cp == 12) append(buffer, "\\f", 2);
        else if (cp == 13) append(buffer, "\\r", 2);
        else if (cp < 32 || cp >= 127) {
            if (cp <= 0xffff) escape_word(buffer, cp);
            else { cp -= 0x10000; escape_word(buffer, 0xd800+(cp>>10)); escape_word(buffer, 0xdc00+(cp&1023)); }
        } else character(buffer, (unsigned char)cp);
    }
    character(buffer, '"');
}
static void lisp_string(struct buffer *buffer, const char *text) {
    const unsigned char *p = (const unsigned char *)text;
    character(buffer, '"');
    for (; *p; ++p) { character(buffer, *p); if (*p == '"') character(buffer, '"'); }
    character(buffer, '"');
}
static void binding_key(struct buffer *result, const char *origin, const char *symbol, const char *codes) {
    static const char alphabet[] = "abcdefghijklmnopqrstuvwxyz234567";
    struct buffer identity = {0};
    unsigned char digest[32];
    char name[57] = "cx1-";
    unsigned i, accumulator = 0, bits = 0, at = 4;
    character(&identity, '['); json_string(&identity, origin); character(&identity, ',');
    json_string(&identity, symbol); character(&identity, ','); json_string(&identity, codes); character(&identity, ']');
    hash(identity.data, identity.size, NULL, digest);
    free(identity.data);
    for (i = 0; i < 32; ++i) {
        accumulator = (accumulator << 8) | digest[i]; bits += 8;
        while (bits >= 5) { bits -= 5; name[at++] = alphabet[(accumulator >> bits) & 31]; }
    }
    if (bits) name[at++] = alphabet[(accumulator << (5-bits)) & 31];
    name[at] = 0;
    lisp_string(result, name);
}
static char *project_root(void) {
    char path[PATH_MAX];
    ssize_t size = readlink("/proc/self/exe", path, sizeof(path)-1);
    char *last;
    if (size < 0 || (size_t)size >= sizeof(path)-1) fail("cannot locate native tool executable");
    path[size] = 0;
    last = strrchr(path, '/'); if (!last) fail("invalid executable path"); *last = 0;
    last = strrchr(path, '/'); if (!last) fail("invalid project path"); *last = 0;
    last = strdup(path);
    if (!last) fail("out of memory");
    return last;
}
static int link_object(const char *input, const char *output) {
    pid_t child = fork(), waited;
    int status;
    if (child < 0) return -1;
    if (!child) {
        char *arguments[] = {"gcc", "-shared", "-Wl,-z,relro,-z,now", "-o", (char *)output, (char *)input, NULL};
        dup2(STDERR_FILENO, STDOUT_FILENO);
        execv("/usr/bin/gcc", arguments);
        _exit(127);
    }
    do { waited = waitpid(child, &status, 0); } while (waited < 0 && errno == EINTR);
    return waited > 0 && WIFEXITED(status) && !WEXITSTATUS(status) ? 0 : -1;
}
static void prepare(struct buffer *result, const char *source) {
    char *canonical = realpath(source, NULL), *target;
    struct buffer data;
    unsigned char digest[32];
    char checksum[65];
    unsigned kind, machine;
    if (!canonical) fail("cannot resolve %s: %s", source, strerror(errno));
    data = read_file(canonical);
    if (data.size < 64 || memcmp(data.data, "\177ELF\002\001\001", 7))
        fail("Expected a 64-bit little-endian ELF object or shared library");
    kind = data.data[16] | (unsigned)data.data[17] << 8;
    machine = data.data[18] | (unsigned)data.data[19] << 8;
    if (machine != 62 || (kind != 1 && kind != 3))
        fail("Expected an x86_64 ELF relocatable object or shared library");
    hash(data.data, data.size, NULL, digest); caml_sha256_hex(digest, checksum);
    target = canonical;
    if (kind == 1) {
        char key[65], *root = project_root(), *cache, *lock_path;
        int lock;
        struct stat cached;
        /* Preserve the previous object-cache key and therefore existing cx1 callers. */
        hash(data.data, data.size, "['gcc', '-shared', '-Wl,-z,relro,-z,now']", digest);
        caml_sha256_hex(digest, key);
        {
            char *base = caml_cache_base(root);
            if (!base && errno) fail("cannot select object cache: %s", strerror(errno));
            if (base && caml_make_private_directories(base)) fail("cannot create user cache: %s", strerror(errno));
            cache = base ? format_string("%s/foreign", base) : format_string("%s/build/foreign", root);
            free(base);
        }
        directory(cache);
        target = format_string("%s/%s.so", cache, key);
        lock_path = format_string("%s/%s.lock", cache, key);
        lock = open(lock_path, O_CREAT | O_RDWR | O_CLOEXEC, 0600);
        if (lock < 0 || flock(lock, LOCK_EX)) fail("cannot lock object cache: %s", strerror(errno));
        if (stat(target, &cached) || !S_ISREG(cached.st_mode)) {
            const char *base = getenv("TMPDIR");
            char *work = format_string("%s/caml-link-XXXXXX", base && *base ? base : "/tmp"), *input, *output;
            int fd, status;
            if (!mkdtemp(work)) fail("cannot create linker directory: %s", strerror(errno));
            input = format_string("%s/input.o", work); output = format_string("%s/library.so", work);
            fd = open(input, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
            if (fd < 0) fail("cannot stage object: %s", strerror(errno));
            write_all(fd, data.data, data.size); close(fd);
            status = link_object(input, output);
            if (!status) {
                struct buffer library = read_file(output);
                publish(target, library.data, library.size);
                free(library.data);
            }
            unlink(input); unlink(output); rmdir(work);
            free(input); free(output); free(work);
            if (status) fail("Cannot link ELF object; compile C code with -fPIC");
        }
        close(lock); free(lock_path); free(cache); free(root);
    }
    character(result, '('); lisp_string(result, canonical); character(result, ' ');
    lisp_string(result, target); character(result, ' '); lisp_string(result, checksum); character(result, ')');
    if (target != canonical) free(target);
    free(canonical); free(data.data);
}
static void publish(const char *path, const void *data, size_t size) {
    char *temporary = format_string("%s.tmp.XXXXXX", path);
    int fd = mkstemp(temporary), saved;
    if (fd < 0) fail("cannot create result: %s", strerror(errno));
    write_all(fd, data, size);
    if (fsync(fd)) { saved = errno; close(fd); unlink(temporary); fail("cannot flush result: %s", strerror(saved)); }
    if (close(fd) || rename(temporary, path)) {
        saved = errno; unlink(temporary); fail("cannot publish result: %s", strerror(saved));
    }
    free(temporary);
}
static void commit(const char *path, struct buffer *result) {
    character(result, '\n'); publish(path, result->data, result->size);
}
int main(int argc, char **argv) {
    const char *source = NULL, *result_file = NULL, *origin = NULL, *symbol = NULL, *codes = NULL;
    struct buffer result = {0};
    int key = 0, i;
    if (argc == 3 && !strcmp(argv[1], "hash")) {
        struct buffer data = read_file(argv[2]);
        unsigned char digest[32]; char text[65];
        hash(data.data, data.size, NULL, digest); caml_sha256_hex(digest, text);
        puts(text); free(data.data); return 0;
    }
    if (argc < 2 || strcmp(argv[1], "foreign"))
        fail("usage: caml-native foreign [--binding-key --origin PATH --symbol NAME --codes CODES | OBJECT] --result FILE; or hash FILE");
    error_context = "load_external";
    for (i = 2; i < argc; ++i) {
        const char *arg = argv[i];
        if (!strcmp(arg, "--binding-key")) key = 1;
        else if (!strcmp(arg, "--result") || !strcmp(arg, "--origin") ||
                 !strcmp(arg, "--symbol") || !strcmp(arg, "--codes")) {
            const char **slot = !strcmp(arg, "--result") ? &result_file : !strcmp(arg, "--origin") ? &origin :
                                !strcmp(arg, "--symbol") ? &symbol : &codes;
            if (++i == argc || *slot) fail("missing or repeated option: %s", arg);
            *slot = argv[i];
        } else if (!source && (arg[0] != '-' || !arg[1])) source = arg;
        else fail("unexpected argument: %s", arg);
    }
    if (!result_file) fail("--result is required");
    if (key) {
        if (source || !origin || !symbol || !codes) fail("--binding-key requires --origin, --symbol and --codes");
        binding_key(&result, origin, symbol, codes);
    } else {
        if (!source || origin || symbol || codes) fail("an ELF input is required");
        prepare(&result, source);
    }
    commit(result_file, &result);
    free(result.data);
    return 0;
}
