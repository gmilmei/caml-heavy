/* Process/filesystem operations for local Caml checkpoints; no kernel patch. */
#define _GNU_SOURCE
#include <errno.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <link.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "lelispc.h"

static char staging[PATH_MAX];
static char failure[256];

static void remember_error(void) {
    snprintf(failure, sizeof(failure), "%s", strerror(errno));
}

const char *caml_session_prepare(const char *core) {
    char directory[PATH_MAX];
    int count = snprintf(directory, sizeof(directory), "%s.modules", core);
    if (count < 0 || (size_t)count >= sizeof(directory)) {
        errno = ENAMETOOLONG;
        goto fail;
    }
    if (mkdir(directory, 0700) < 0 && errno != EEXIST) goto fail;
    count = snprintf(staging, sizeof(staging), "%s/checkpoint-XXXXXXXXXX", directory);
    if (count < 0 || (size_t)count >= sizeof(staging)) {
        errno = ENAMETOOLONG;
        goto fail;
    }
    if (!mkdtemp(staging)) goto fail;
    failure[0] = '\0';
    return staging;
fail:
    remember_error();
    return "";
}

static int native_action(const char *root, const char *action,
                         const char *first, const char *second) {
    char script[PATH_MAX];
    pid_t child, result;
    int status;
    int count = snprintf(script, sizeof(script), "%s/build/caml-session", root);
    if (count < 0 || (size_t)count >= sizeof(script)) return ENAMETOOLONG;
    child = fork();
    if (child < 0) { remember_error(); return errno; }
    if (child == 0) {
        execl(script, script, action, first, second, (char *)NULL);
        _exit(127);
    }
    do { result = waitpid(child, &status, 0); } while (result < 0 && errno == EINTR);
    if (result < 0) { remember_error(); return errno; }
    return WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
}

int caml_session_commit(const char *root, const char *stage, const char *core) {
    return native_action(root, "--commit", stage, core);
}

int caml_session_validate(const char *root, const char *core) {
    char executable[PATH_MAX], directory[PATH_MAX + 1];
    int channel[2], status; size_t used = 0; pid_t child, waited;
    if (snprintf(executable, sizeof(executable), "%s/build/caml-session", root) >= (int)sizeof(executable)) return ENAMETOOLONG;
    if (pipe2(channel, O_CLOEXEC)) { remember_error(); return errno; }
    child = fork();
    if (child < 0) { int saved = errno; close(channel[0]); close(channel[1]); errno = saved; remember_error(); return saved; }
    if (!child) {
        close(channel[0]); dup2(channel[1], STDOUT_FILENO); close(channel[1]);
        execl(executable, executable, "--module-directory", core, (char *)NULL); _exit(127);
    }
    close(channel[1]);
    while (used < sizeof(directory)-1) {
        ssize_t count = read(channel[0], directory + used, sizeof(directory)-1-used);
        if (count < 0 && errno == EINTR) continue;
        if (count <= 0) break;
        used += (size_t)count;
    }
    close(channel[0]);
    do { waited = waitpid(child, &status, 0); } while (waited < 0 && errno == EINTR);
    if (waited < 0 || !WIFEXITED(status) || WEXITSTATUS(status) || !used || directory[used-1] != '\n') return EINVAL;
    directory[--used] = 0;
    if (!used || memchr(directory, 0, used)) return EINVAL;
    if (setenv("CAML_IMAGE_MODULE_DIRECTORY", directory, 1)) { remember_error(); return errno; }
    return 0;
}

int caml_session_exec(const char *runtime, const char *core, const char *root) {
    char *arguments[] = {(char *)runtime, "-r", (char *)core, NULL};
    if (setenv("CAML_SESSION_CORE", core, 1) < 0) { remember_error(); return errno; }
    if (chdir(root) < 0) { remember_error(); return errno; }
    /* Keep the console pipes, but never carry old Lisp file channels into the
     * restarted runtime. CLOEXEC leaves the current session usable if exec fails. */
#ifdef CLOSE_RANGE_CLOEXEC
    if (close_range(3, ~0U, CLOSE_RANGE_CLOEXEC) != 0)
#endif
    {
        long limit = sysconf(_SC_OPEN_MAX);
        if (limit < 0) limit = 65536;
        if (limit > INT_MAX) limit = INT_MAX;
        for (int descriptor = 3; descriptor < limit; ++descriptor) {
            int flags = fcntl(descriptor, F_GETFD);
            if (flags >= 0) (void)fcntl(descriptor, F_SETFD, flags | FD_CLOEXEC);
        }
    }
    execv(runtime, arguments);
    remember_error();
    return errno;
}

const char *caml_session_error(void) { return failure; }

/* This registry belongs to a shared library, outside the Le-Lisp core data
 * area. The kernel's private registry is copied into cores, including stale
 * dlopen pointers. It must not be queried after restoring a core. */
struct module_record { void *handle; struct GellModule *module; };
static struct module_record modules[32768];
static unsigned int module_count;
static char loader_error[512];

static Ptr car(Ptr value) { return value->Val; }
static Ptr cdr(Ptr value) { return (value + 1)->Val; }
static char *lisp_string(Ptr value) { return (char *)(value->Val + 2); }
static int loader_fail(const char *message) {
    snprintf(loader_error, sizeof(loader_error), "%s", message ? message : "native module error");
    return 0;
}
static struct GellModule *by_id(int id) {
    if (id <= 0 || (unsigned int)id > module_count) return NULL;
    return modules[id].module;
}
struct adoption { Ptr next; int failed; };
static int adopt_module(struct dl_phdr_info *info, size_t size, void *argument) {
    struct adoption *state = argument;
    const char *base = strrchr(info->dlpi_name, '/');
    Ptr record;
    void *handle;
    struct GellModule *module;
    (void)size;
    if (!base || strncmp(base + 1, "lelisp-load.", 12)) return 0;
    if (state->next == GInil || module_count == 32767) goto fail;
    record = car(state->next);
    handle = dlopen(info->dlpi_name, RTLD_NOLOAD | RTLD_LAZY);
    module = handle ? dlsym(handle, lisp_string(car(cdr(cdr(record))))) : NULL;
    if (!module || module->gellmodulestamp != GELLMODULESTAMP ||
        strcmp(module->timestamp, lisp_string(car(cdr(cdr(cdr(record))))))) {
        if (handle) dlclose(handle);
        goto fail;
    }
    modules[++module_count] = (struct module_record){handle, module};
    state->next = cdr(state->next);
    return 0;
fail:
    state->failed = 1;
    return 1;
}

int caml_session_adopt(Ptr records) {
    struct adoption state = {records, 0};
    unsigned int index;
    if (module_count) {
        unsigned int count = 0;
        for (Ptr record = records; record != GInil; record = cdr(record)) {
            int id = (int)(uintptr_t)car(car(record));
            struct GellModule *module = by_id(id);
            if (!module || strcmp(module->timestamp, lisp_string(car(cdr(cdr(cdr(car(record))))))))
                return loader_fail("native registry does not match the restored image");
            ++count;
        }
        return count == module_count ? 1 : loader_fail("incomplete native module registry");
    }
    dl_iterate_phdr(adopt_module, &state);
    if (state.failed || state.next != GInil) {
        while (module_count) dlclose(modules[module_count--].handle);
        return loader_fail("cannot identify restored native modules");
    }
    for (index = 1; records != GInil; ++index, records = cdr(records))
        car(records)->Val = (Ptr)(uintptr_t)index;
    return 1;
}

static int register_module(void *handle, const char *name) {
    struct GellModule *module = dlsym(handle, name);
    if (!module || module->gellmodulestamp != GELLMODULESTAMP || module->entriesize > 0x4000) {
        dlclose(handle);
        return loader_fail("invalid native module descriptor");
    }
    for (unsigned int index = 1; index <= module_count; ++index) {
        if (modules[index].module == module) {
            dlclose(handle);
            return loader_fail("native module instance is already loaded");
        }
    }
    modules[++module_count] = (struct module_record){handle, module};
    return (int)module_count;
}

/* Snapshot files are separate immutable copies, one per native instance. */
int caml_session_module_restore(const char *path, const char *name) {
    void *handle;
    char resolved[PATH_MAX];
    const char *directory = getenv("CAML_IMAGE_MODULE_DIRECTORY");
    const int base_module = !strncmp(name, "caml_base_", 10);
    if (module_count == 32767) return loader_fail("too many native modules");
    if (directory && *directory) {
        const char *base = strrchr(path, '/');
        int size = snprintf(resolved, sizeof(resolved), "%s/%s", directory,
                            base_module ? "caml-base.so" : base ? base+1 : path);
        if (size < 0 || (size_t)size >= sizeof(resolved)) return loader_fail("native module path is too long");
        path = resolved;
    } else if (base_module && getenv("CAML_BASE_LIBRARY")) {
        path = getenv("CAML_BASE_LIBRARY");
    }
    handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (!handle) return loader_fail(dlerror());
    return register_module(handle, name);
}

int caml_session_module_open(const char *path, const char *name) {
    char temporary[PATH_MAX];
    char buffer[16384];
    int input, output;
    ssize_t amount;
    void *handle = NULL;
    const char *base = getenv("TMPDIR");
    int length;
    if (!strncmp(name, "caml_base_", 10)) return caml_session_module_restore(path, name);
    if (!base || !*base) base = "/tmp";
    length = snprintf(temporary, sizeof(temporary), "%s/lelisp-load.XXXXXXXXXX", base);
    if (length < 0 || (size_t)length >= sizeof(temporary))
        return loader_fail("native temporary directory path is too long");
    if (module_count == 32767) return loader_fail("too many native modules");
    input = open(path, O_RDONLY | O_CLOEXEC);
    if (input < 0) return loader_fail(strerror(errno));
    output = mkstemp(temporary);
    if (output < 0) { close(input); return loader_fail(strerror(errno)); }
    for (;;) {
        do { amount = read(input, buffer, sizeof(buffer)); } while (amount < 0 && errno == EINTR);
        if (amount <= 0) break;
        for (ssize_t offset = 0; offset < amount;) {
            ssize_t written = write(output, buffer + offset, (size_t)(amount - offset));
            if (written < 0 && errno == EINTR) continue;
            if (written <= 0) { amount = -1; goto copied; }
            offset += written;
        }
    }
copied:
    close(input);
    close(output);
    if (amount == 0) handle = dlopen(temporary, RTLD_NOW | RTLD_LOCAL);
    if (!handle) loader_fail(amount < 0 ? strerror(errno) : dlerror());
    unlink(temporary);
    if (!handle) return 0;
    return register_module(handle, name);
}

int caml_session_module_check(int id, const char *stamp) {
    struct GellModule *module = by_id(id);
    return module && !strcmp(module->timestamp, stamp) ? 1 : loader_fail("native timestamp mismatch");
}

int caml_session_module_literals(int id, Ptr vector) {
    struct GellModule *module = by_id(id);
    if (!module || vector < GIbvect || vector >= GIbstrg ||
        (uintptr_t)(vector->Val + 1)->Val != module->literals_size)
        return loader_fail("invalid native literal table");
    memcpy(module->litable, vector->Val + 2, module->literals_size * sizeof(Ptr));
    return 1;
}

int caml_session_module_bind(int id, Ptr symbol, int index) {
    struct GellModule *module = by_id(id);
    struct GellEntry *entry;
    if (!module || symbol < GIbsymb || symbol >= GIbcons || index < 0 ||
        (unsigned int)(index & 0x3fff) >= module->entriesize)
        return loader_fail("invalid native function binding");
    entry = &module->entries[index & 0x3fff];
    (symbol + 2)->Val = (Ptr)((index & 0x4000) ? entry->tracepoint : entry->entrypoint);
    (symbol + 6)->Val = (Ptr)(((uintptr_t)(symbol + 6)->Val & ~0xffffUL) | entry->ftype);
    return 1;
}

Ptr caml_session_module_binding(Ptr symbol) {
    uintptr_t type;
    Ptr address;
    if (symbol < GIbsymb || symbol >= GIbcons) return GInil;
    type = (uintptr_t)(symbol + 6)->Val & 0xffff;
    if (!(type >= 1 && type <= 6) && type != 11 && type != 12) return GInil;
    address = (symbol + 2)->Val;
    for (unsigned int id = 1; id <= module_count; ++id) {
        struct GellModule *module = modules[id].module;
        for (unsigned int index = 0; index < module->entriesize; ++index) {
            struct GellEntry *entry = &module->entries[index];
            if ((Ptr)entry->entrypoint == address)
                return llrt_cons((Ptr)(uintptr_t)id, (Ptr)(uintptr_t)index);
            if ((Ptr)entry->tracepoint == address)
                return llrt_cons((Ptr)(uintptr_t)id, (Ptr)(uintptr_t)(index | 0x4000));
        }
    }
    return GInil;
}

const char *caml_session_loader_error(void) { return loader_error; }

/* Only the relocation helper uses this address; Lisp sees opaque integer IDs. */
struct GellModule *caml_session_module_descriptor(int id) { return by_id(id); }
