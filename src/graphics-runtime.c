/* XImage headers own no Caml/FFI buffer. Attach pixels only inside XPutImage. */
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stdint.h>
#include <stdlib.h>

struct image_header {
    XImage *image;
    struct image_header *next;
};
static struct image_header *images;
static const char *creation_error = "";

static int owned_image(const XImage *image) {
    struct image_header *entry;
    for (entry = images; entry; entry = entry->next)
        if (entry->image == image) return 1;
    return 0;
}
const char *ML_graphics_image_error(void) { return creation_error; }
long ML_graphics_image_count(void) {
    struct image_header *entry;
    long count = 0;
    for (entry = images; entry; entry = entry->next) ++count;
    return count;
}
XImage *ML_graphics_create_image(Display *display, Visual *visual, int depth, int format,
                               int offset, int width, int height, int pad, int stride) {
    struct image_header *entry;
    XImage *image;
    creation_error = "XCreateEmptyImage: invalid geometry or format";
    if (width < 1 || height < 1 || width > 65535 || height > 65535 ||
        offset < 0 || offset > 65535 || stride < 0 ||
        (pad != 8 && pad != 16 && pad != 32) ||
        (format != XYBitmap && format != ZPixmap) ||
        depth < 1 || depth > 32 || (format == XYBitmap && depth != 1)) return NULL;
    image = XCreateImage(display, visual, depth, format, offset, NULL,
                         width, height, pad, stride);
    if (!image) { creation_error = "XCreateEmptyImage: cannot create image"; return NULL; }
    if (image->bits_per_pixel < 1 || image->bits_per_pixel > 64 || image->bytes_per_line < 1 ||
        ((uint64_t)(width + offset) * image->bits_per_pixel + 7) / 8 >
        (uint64_t)image->bytes_per_line) {
        XDestroyImage(image); return NULL;
    }
    entry = malloc(sizeof(*entry));
    if (!entry) {
        XDestroyImage(image); creation_error = "XCreateEmptyImage: cannot allocate header";
        return NULL;
    }
    entry->image = image;
    entry->next = images;
    images = entry;
    creation_error = "";
    return image;
}
const char *ML_graphics_validate_image(XImage *image, long length) {
    uint64_t needed;
    if (!owned_image(image)) return "XImage: unknown or freed image";
    if (image->width < 1 || image->width > 65535 || image->height < 1 || image->height > 65535 ||
        image->xoffset < 0 || image->xoffset > 65535 || image->bytes_per_line < 1 ||
        (image->format != XYBitmap && image->format != ZPixmap) ||
        image->depth < 1 || image->depth > 32 || (image->format == XYBitmap && image->depth != 1) ||
        image->bits_per_pixel < 1 || image->bits_per_pixel > 64 ||
        ((uint64_t)(image->width + image->xoffset) * image->bits_per_pixel + 7) / 8 >
        (uint64_t)image->bytes_per_line) return "XImage: invalid layout";
    needed = (uint64_t)image->bytes_per_line * (uint64_t)image->height;
    if (length < 0 || (uint64_t)length < needed) return "XImage: pixel string is too short";
    return "";
}
const char *ML_graphics_put_image(Display *display, Drawable drawable, GC gc, XImage *image,
                                char *data, long length, int sx, int sy, int dx, int dy,
                                int width, int height) {
    const char *error = ML_graphics_validate_image(image, length);
    if (error[0]) return error;
    if (sx < 0 || sy < 0 || width < 0 || height < 0 || sx > image->width || sy > image->height ||
        width > image->width - sx || height > image->height - sy)
        return "XPutImageWithData: invalid source rectangle";
    image->data = data;
    XPutImage(display, drawable, gc, image, sx, sy, dx, dy, width, height);
    image->data = NULL;
    return "";
}
const char *ML_graphics_free_image(XImage *image) {
    struct image_header **link;
    for (link = &images; *link; link = &(*link)->next) {
        struct image_header *entry = *link;
        if (entry->image == image) {
            *link = entry->next;
            image->data = NULL;
            XDestroyImage(image);
            free(entry);
            return "";
        }
    }
    return "XImage: unknown or freed image";
}
