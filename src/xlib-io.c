/* POSIX adapters for the historical DDR file/select and XPoint bindings.
 * Return through libffi before the Caml wrapper raises an exception. */
#define _GNU_SOURCE
#include <X11/Xlib.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stddef.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

static char io_error[256];
static char reported_error[256];

static long failed(const char *operation, int code) {
    snprintf(io_error, sizeof(io_error), "%s: %s", operation, strerror(code));
    return -1;
}
const char *ML_ddr_take_error(void) {
    memcpy(reported_error, io_error, sizeof(reported_error));
    io_error[0] = 0;
    return reported_error;
}

void ML_FD_ZERO(fd_set *set) { FD_ZERO(set); }
void ML_FD_SET(int fd, fd_set *set) {
    if (fd < 0 || fd >= FD_SETSIZE) { failed("FD_SET", EINVAL); return; }
    FD_SET(fd, set);
}
long ML_FD_ISSET(int fd, const fd_set *set) {
    if (fd < 0 || fd >= FD_SETSIZE) return failed("FD_ISSET", EINVAL);
    return FD_ISSET(fd, set) != 0;
}
void ML_free_fd_set(fd_set *set) { free(set); }
long ML_fselect(int count, fd_set *set, long milliseconds) {
    struct timeval timeout;
    int result;
    if (count < 0 || count > FD_SETSIZE) return failed("fselect", EINVAL);
    timeout.tv_sec = milliseconds < 0 ? 0 : milliseconds / 1000;
    timeout.tv_usec = milliseconds < 0 ? 0 : milliseconds % 1000 * 1000;
    result = select(count, set, NULL, NULL, milliseconds < 0 ? NULL : &timeout);
    return result < 0 ? failed("fselect", errno) : result;
}

long ML_file_open(const char *path, int flags) {
    int result = open(path, flags | O_CLOEXEC, 0666);
    return result < 0 ? failed("file_open", errno) : result;
}
long ML_file_creat(const char *path, int mode) {
    int result = open(path, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, mode);
    return result < 0 ? failed("file_creat", errno) : result;
}
long ML_file_read(int fd, char *buffer, int count) {
    ssize_t result;
    if (count < 0) return failed("file_read", EINVAL);
    result = read(fd, buffer, (size_t)count);
    return result < 0 ? failed("file_read", errno) : (long)result;
}
long ML_file_write(int fd, const char *buffer, int count) {
    ssize_t result;
    sigset_t block, previous, pending;
    int was_pending, saved_errno;
    if (count < 0) return failed("file_write", EINVAL);
    sigemptyset(&block);
    sigaddset(&block, SIGPIPE);
    if (sigprocmask(SIG_BLOCK, &block, &previous)) return failed("file_write", errno);
    sigpending(&pending);
    was_pending = sigismember(&pending, SIGPIPE);
    result = write(fd, buffer, (size_t)count);
    saved_errno = errno;
    if (result < 0 && saved_errno == EPIPE && !was_pending) {
        struct timespec immediate = {0, 0};
        while (sigtimedwait(&block, NULL, &immediate) < 0 && errno == EINTR) {}
    }
    sigprocmask(SIG_SETMASK, &previous, NULL);
    return result < 0 ? failed("file_write", saved_errno) : (long)result;
}
long ML_file_close(int fd) {
    int result = close(fd);
    return result < 0 ? failed("file_close", errno) : result;
}

long ML_socket_server(int port) {
    struct sockaddr_in address;
    int listener, connection, enabled = 1, saved_errno;
    if (port < 1 || port > 65535) return failed("socket_server port", EINVAL);
    listener = socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, IPPROTO_TCP);
    if (listener < 0) return failed("socket_server socket", errno);
    if (setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &enabled, sizeof(enabled))) {
        saved_errno = errno; close(listener);
        return failed("socket_server reuseaddr", saved_errno);
    }
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons((unsigned short)port);
    if (bind(listener, (struct sockaddr *)&address, sizeof(address))) {
        saved_errno = errno; close(listener);
        return failed("socket_server bind", saved_errno);
    }
    if (listen(listener, 1)) {
        saved_errno = errno; close(listener);
        return failed("socket_server listen", saved_errno);
    }
    /* Like the historical API, accept one connection and close the listener. */
    connection = accept4(listener, NULL, NULL, SOCK_CLOEXEC);
    saved_errno = errno;
    close(listener);
    if (connection < 0) return failed("socket_server accept", saved_errno);
    if (setsockopt(connection, SOL_SOCKET, SO_KEEPALIVE, &enabled, sizeof(enabled))) {
        saved_errno = errno; close(connection);
        return failed("socket_server keepalive", saved_errno);
    }
    return connection;
}

long ML_socket_client(const char *host, int port) {
    struct addrinfo hints, *addresses, *address;
    char service[6];
    int result, connection = -1, saved_errno = EHOSTUNREACH;
    if (port < 1 || port > 65535) return failed("socket_client port", EINVAL);
    if (!host[0]) return failed("socket_client host", EINVAL);
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_NUMERICSERV;
    if (strspn(host, "0123456789.") == strlen(host) || strchr(host, ':'))
        hints.ai_flags |= AI_NUMERICHOST;
    snprintf(service, sizeof(service), "%u", (unsigned)port);
    result = getaddrinfo(host, service, &hints, &addresses);
    if (result) {
        if (result == EAI_SYSTEM) return failed("socket_client resolve", errno);
        snprintf(io_error, sizeof(io_error), "socket_client resolve: %s", gai_strerror(result));
        return -1;
    }
    for (address = addresses; address; address = address->ai_next) {
        connection = socket(address->ai_family, address->ai_socktype | SOCK_CLOEXEC,
                            address->ai_protocol);
        if (connection < 0) { saved_errno = errno; continue; }
        if (!connect(connection, address->ai_addr, address->ai_addrlen)) break;
        saved_errno = errno;
        close(connection);
        connection = -1;
        if (saved_errno == EINTR) break;
    }
    freeaddrinfo(addresses);
    return connection < 0 ? failed("socket_client connect", saved_errno) : connection;
}

/* Keep the array length outside XPoint storage passed to XDrawLines, etc. */
struct point_array {
    XPoint *points;
    int count;
    struct point_array *next;
};
static struct point_array *point_arrays;

XPoint *patch_ML_alloc_XPoint(int count) {
    struct point_array *array;
    if (count < 0 || (size_t)count > (size_t)-1 / sizeof(XPoint)) {
        failed("alloc_XPoint", EINVAL); return NULL;
    }
    array = malloc(sizeof(*array));
    if (!array) { failed("alloc_XPoint", ENOMEM); return NULL; }
    array->points = calloc(count ? (size_t)count : 1, sizeof(XPoint));
    if (!array->points) { free(array); failed("alloc_XPoint", ENOMEM); return NULL; }
    array->count = count;
    array->next = point_arrays;
    point_arrays = array;
    return array->points;
}
static XPoint *point_at(XPoint *points, int index) {
    struct point_array *array;
    for (array = point_arrays; array; array = array->next) {
        if (array->points == points) {
            if (index >= 0 && index < array->count) return points + index;
            break;
        }
    }
    failed("XPoint index", EINVAL);
    return NULL;
}
void patch_ML_set_XPoint_x(short coordinate, XPoint *points, int index) {
    XPoint *point = point_at(points, index);
    if (point) point->x = coordinate;
}
void patch_ML_set_XPoint_y(short coordinate, XPoint *points, int index) {
    XPoint *point = point_at(points, index);
    if (point) point->y = coordinate;
}
long patch_ML_XPoint_x(XPoint *points, int index) {
    XPoint *point = point_at(points, index);
    return point ? point->x : 0;
}
long patch_ML_XPoint_y(XPoint *points, int index) {
    XPoint *point = point_at(points, index);
    return point ? point->y : 0;
}
void patch_ML_free_XPoint(XPoint *points) {
    struct point_array **link;
    for (link = &point_arrays; *link; link = &(*link)->next) {
        struct point_array *array = *link;
        if (array->points == points) {
            *link = array->next;
            free(array->points);
            free(array);
            return;
        }
    }
    failed("free_XPoint", EINVAL);
}
