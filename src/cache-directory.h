/* Shared per-user cache selection for installed native tools. */
#ifndef CAML_CACHE_DIRECTORY_H
#define CAML_CACHE_DIRECTORY_H
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static inline char *caml_cache_base(const char *root) {
    const char *override = getenv("CAML_CACHE_DIRECTORY");
    const char *xdg;
    char *path;
    size_t size;
    struct stat info;
    errno = 0;
    if (override && *override) {
        if (*override != '/') { errno = EINVAL; return NULL; }
        path = strdup(override);
        if (!path) errno = ENOMEM;
        return path;
    }
    size = strlen(root) + sizeof("/runtime/installed");
    path = (char *)malloc(size);
    if (!path) { errno = ENOMEM; return NULL; }
    snprintf(path, size, "%s/runtime/installed", root);
    int installed = !stat(path, &info) && S_ISREG(info.st_mode);
    free(path);
    if (!installed) { errno = 0; return NULL; }
    xdg = getenv("XDG_CACHE_HOME");
    if (xdg && *xdg == '/') {
        size = strlen(xdg) + sizeof("/caml-heavy");
        path = (char *)malloc(size);
        if (path) snprintf(path, size, "%s/caml-heavy", xdg);
    } else {
        const char *home = getenv("HOME");
        if (!home || *home != '/') { errno = EINVAL; return NULL; }
        size = strlen(home) + sizeof("/.cache/caml-heavy");
        path = (char *)malloc(size);
        if (path) snprintf(path, size, "%s/.cache/caml-heavy", home);
    }
    if (!path) errno = ENOMEM;
    return path;
}
static inline int caml_make_private_directories(const char *path) {
    char *copy = strdup(path), *cursor;
    struct stat info;
    if (!copy) { errno = ENOMEM; return -1; }
    if (*copy != '/') { free(copy); errno = EINVAL; return -1; }
    for (cursor = copy+1;; ++cursor) {
        if (*cursor == '/' || !*cursor) {
            char saved = *cursor;
            *cursor = 0;
            if ((mkdir(copy, 0700) && errno != EEXIST) || stat(copy, &info) || !S_ISDIR(info.st_mode)) {
                int error = errno ? errno : ENOTDIR; free(copy); errno = error; return -1;
            }
            *cursor = saved;
            if (!saved) break;
        }
    }
    free(copy); return 0;
}
#endif
