/* Linux support for the historical, generated Xlib bindings. */
#include <X11/Xlib.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

static struct timespec sampled_time;
static char pending_error[256];
static char reported_error[256];

long ML_ctime(void) {
    clock_gettime(CLOCK_REALTIME, &sampled_time);
    return sampled_time.tv_sec;
}
short ML_ctime_ms(void) { return sampled_time.tv_nsec / 1000000; }
long ML_fdate(const char *name) {
    struct stat info;
    return stat(name, &info) ? -1 : info.st_mtime;
}

int *ML_alloc_IntRef(void) { return calloc(1, sizeof(int)); }
void ML_set_IntRef_value(int value, int *slot) { *slot = value; }
int ML_IntRef_value(const int *slot) { return *slot; }
long *ML_alloc_LongRef(void) { return calloc(1, sizeof(long)); }
void ML_set_LongRef_value(long value, long *slot) { *slot = value; }
long ML_LongRef_value(const long *slot) { return *slot; }

/* These standard operations were disabled in the distributed stub subset. */
void ML_XSync(Display *display, int discard) { XSync(display, discard); }
Window ML_XRootWindow(Display *display, int screen) { return RootWindow(display, screen); }
XWindowAttributes *ML_alloc_XWindowAttributes(void) {
    return calloc(1, sizeof(XWindowAttributes));
}
void ML_free_XWindowAttributes(XWindowAttributes *attributes) { free(attributes); }
void ML_free_XEvent(XEvent *event) { free(event); }
int ML_XGetWindowAttributes(Display *display, Window window, XWindowAttributes *attributes) {
    return XGetWindowAttributes(display, window, attributes);
}
int ML_XWindowAttributes_width(const XWindowAttributes *attributes) { return attributes->width; }
int ML_XWindowAttributes_height(const XWindowAttributes *attributes) { return attributes->height; }
int ML_XWindowAttributes_x(const XWindowAttributes *attributes) { return attributes->x; }
int ML_XWindowAttributes_y(const XWindowAttributes *attributes) { return attributes->y; }

/* Xlib invokes this inside a foreign call. Defer raising until that call
 * has returned, so libffi and its temporary buffers unwind normally. */
static int record_error(Display *display, XErrorEvent *event) {
    if (!pending_error[0]) {
        char text[160];
        XGetErrorText(display, event->error_code, text, sizeof(text));
        snprintf(pending_error, sizeof(pending_error), "X11: %s (request %u, resource 0x%lx)",
                 text, event->request_code, event->resourceid);
    }
    return 0;
}
void ML_XInitialize(void) { XSetErrorHandler(record_error); }
const char *ML_XTakeError(void) {
    memcpy(reported_error, pending_error, sizeof(reported_error));
    pending_error[0] = 0;
    return reported_error;
}
