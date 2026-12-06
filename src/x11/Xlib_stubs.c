/* $Id: Xlib_stubs.c,v 7.3 91/08/02 14:48:12 ddr Exp $
 *
 * Xlib_stubs.c
 * Generated at 11:09:06 on the date 14/08/90
 * for CAML V2.6.1.
 * 
 * This file was generated automatically by GenStubs facility, to
 * provide a CAML interface to the C library Xlib.
 */


#include <X11/Xlib.h>
#include <X11/Xutil.h>
#if 0


quad *ML_alloc_quad(void)
{
	return(quad *)malloc(sizeof(quad));
}

void ML_free_quad(arg)
quad *arg;
{
	free(arg);
}

long ML_quad_val_el(arg, i0)
int i0;
quad *arg;
{
	return(((*(arg)).val)[i0]);
}

ML_set_quad_val_el(val, arg, i0)
int i0;
quad *arg;
long val;
{
	((*(arg)).val)[i0] = val;
}

#endif
fd_set *ML_alloc_fd_set(void)
{
	return(fd_set *)malloc(sizeof(fd_set));
}
#if 0
void ML_free_fd_set(arg)
fd_set *arg;
{
	free(arg);
}

int ML_fd_set_fds_bits_el(arg, i0)
int i0;
fd_set *arg;
{
	return(((*(arg)).fds_bits)[i0]);
}

ML_set_fd_set_fds_bits_el(val, arg, i0)
int i0;
fd_set *arg;
int val;
{
	((*(arg)).fds_bits)[i0] = val;
}


XExtData *ML_alloc_XExtData(void)
{
	return(XExtData *)malloc(sizeof(XExtData));
}

void ML_free_XExtData(arg)
XExtData *arg;
{
	free(arg);
}

char *ML_XExtData_private_data(arg)
XExtData *arg;
{
	return((*(arg)).private_data);
}

ML_set_XExtData_private_data(val, arg)
XExtData *arg;
char *val;
{
	(*(arg)).private_data = val;
}


struct _XExtData *ML_XExtData_next(arg)
XExtData *arg;
{
	return((*(arg)).next);
}

ML_set_XExtData_next(val, arg)
XExtData *arg;
struct _XExtData *val;
{
	(*(arg)).next = val;
}


int ML_XExtData_number(arg)
XExtData *arg;
{
	return((*(arg)).number);
}

ML_set_XExtData_number(val, arg)
XExtData *arg;
int val;
{
	(*(arg)).number = val;
}


XExtCodes *ML_alloc_XExtCodes(void)
{
	return(XExtCodes *)malloc(sizeof(XExtCodes));
}

void ML_free_XExtCodes(arg)
XExtCodes *arg;
{
	free(arg);
}

int ML_XExtCodes_first_error(arg)
XExtCodes *arg;
{
	return((*(arg)).first_error);
}

ML_set_XExtCodes_first_error(val, arg)
XExtCodes *arg;
int val;
{
	(*(arg)).first_error = val;
}


int ML_XExtCodes_first_event(arg)
XExtCodes *arg;
{
	return((*(arg)).first_event);
}

ML_set_XExtCodes_first_event(val, arg)
XExtCodes *arg;
int val;
{
	(*(arg)).first_event = val;
}


int ML_XExtCodes_major_opcode(arg)
XExtCodes *arg;
{
	return((*(arg)).major_opcode);
}

ML_set_XExtCodes_major_opcode(val, arg)
XExtCodes *arg;
int val;
{
	(*(arg)).major_opcode = val;
}


int ML_XExtCodes_extension(arg)
XExtCodes *arg;
{
	return((*(arg)).extension);
}

ML_set_XExtCodes_extension(val, arg)
XExtCodes *arg;
int val;
{
	(*(arg)).extension = val;
}


_XExtension *ML_alloc__XExtension(void)
{
	return(_XExtension *)malloc(sizeof(_XExtension));
}

void ML_free__XExtension(arg)
_XExtension *arg;
{
	free(arg);
}

char *ML__XExtension_name(arg)
_XExtension *arg;
{
	return((*(arg)).name);
}

ML_set__XExtension_name(val, arg)
_XExtension *arg;
char *val;
{
	(*(arg)).name = val;
}


XExtCodes *ML__XExtension_codes(arg)
_XExtension *arg;
{
	return(&(*(arg)).codes);
}

ML_set__XExtension_codes(val, arg)
_XExtension *arg;
XExtCodes *val;
{
	(*(arg)).codes = *val;
}


struct _XExten *ML__XExtension_next(arg)
_XExtension *arg;
{
	return((*(arg)).next);
}

ML_set__XExtension_next(val, arg)
_XExtension *arg;
struct _XExten *val;
{
	(*(arg)).next = val;
}


XPixmapFormatValues *ML_alloc_XPixmapFormatValues(void)
{
	return(XPixmapFormatValues *)malloc(sizeof(XPixmapFormatValues));
}

void ML_free_XPixmapFormatValues(arg)
XPixmapFormatValues *arg;
{
	free(arg);
}

int ML_XPixmapFormatValues_scanline_pad(arg)
XPixmapFormatValues *arg;
{
	return((*(arg)).scanline_pad);
}

ML_set_XPixmapFormatValues_scanline_pad(val, arg)
XPixmapFormatValues *arg;
int val;
{
	(*(arg)).scanline_pad = val;
}


int ML_XPixmapFormatValues_bits_per_pixel(arg)
XPixmapFormatValues *arg;
{
	return((*(arg)).bits_per_pixel);
}

ML_set_XPixmapFormatValues_bits_per_pixel(val, arg)
XPixmapFormatValues *arg;
int val;
{
	(*(arg)).bits_per_pixel = val;
}


int ML_XPixmapFormatValues_depth(arg)
XPixmapFormatValues *arg;
{
	return((*(arg)).depth);
}

ML_set_XPixmapFormatValues_depth(val, arg)
XPixmapFormatValues *arg;
int val;
{
	(*(arg)).depth = val;
}

#endif
XGCValues *ML_alloc_XGCValues(void)
{
	return(XGCValues *)malloc(sizeof(XGCValues));
}
#if 0
void ML_free_XGCValues(arg)
XGCValues *arg;
{
	free(arg);
}

char ML_XGCValues_dashes(arg)
XGCValues *arg;
{
	return((*(arg)).dashes);
}

ML_set_XGCValues_dashes(val, arg)
XGCValues *arg;
char val;
{
	(*(arg)).dashes = val;
}


int ML_XGCValues_dash_offset(arg)
XGCValues *arg;
{
	return((*(arg)).dash_offset);
}

ML_set_XGCValues_dash_offset(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).dash_offset = val;
}


Pixmap ML_XGCValues_clip_mask(arg)
XGCValues *arg;
{
	return((*(arg)).clip_mask);
}

ML_set_XGCValues_clip_mask(val, arg)
XGCValues *arg;
Pixmap val;
{
	(*(arg)).clip_mask = val;
}


int ML_XGCValues_clip_y_origin(arg)
XGCValues *arg;
{
	return((*(arg)).clip_y_origin);
}

ML_set_XGCValues_clip_y_origin(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).clip_y_origin = val;
}


int ML_XGCValues_clip_x_origin(arg)
XGCValues *arg;
{
	return((*(arg)).clip_x_origin);
}

ML_set_XGCValues_clip_x_origin(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).clip_x_origin = val;
}


int ML_XGCValues_graphics_exposures(arg)
XGCValues *arg;
{
	return((*(arg)).graphics_exposures);
}

ML_set_XGCValues_graphics_exposures(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).graphics_exposures = val;
}


int ML_XGCValues_subwindow_mode(arg)
XGCValues *arg;
{
	return((*(arg)).subwindow_mode);
}
#endif
ML_set_XGCValues_subwindow_mode(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).subwindow_mode = val;
}
#if 0

Font ML_XGCValues_font(arg)
XGCValues *arg;
{
	return((*(arg)).font);
}
#endif
ML_set_XGCValues_font(val, arg)
XGCValues *arg;
Font val;
{
	(*(arg)).font = val;
}
#if 0

int ML_XGCValues_ts_y_origin(arg)
XGCValues *arg;
{
	return((*(arg)).ts_y_origin);
}

ML_set_XGCValues_ts_y_origin(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).ts_y_origin = val;
}


int ML_XGCValues_ts_x_origin(arg)
XGCValues *arg;
{
	return((*(arg)).ts_x_origin);
}

ML_set_XGCValues_ts_x_origin(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).ts_x_origin = val;
}


Pixmap ML_XGCValues_stipple(arg)
XGCValues *arg;
{
	return((*(arg)).stipple);
}

ML_set_XGCValues_stipple(val, arg)
XGCValues *arg;
Pixmap val;
{
	(*(arg)).stipple = val;
}


Pixmap ML_XGCValues_tile(arg)
XGCValues *arg;
{
	return((*(arg)).tile);
}

ML_set_XGCValues_tile(val, arg)
XGCValues *arg;
Pixmap val;
{
	(*(arg)).tile = val;
}


int ML_XGCValues_arc_mode(arg)
XGCValues *arg;
{
	return((*(arg)).arc_mode);
}

ML_set_XGCValues_arc_mode(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).arc_mode = val;
}


int ML_XGCValues_fill_rule(arg)
XGCValues *arg;
{
	return((*(arg)).fill_rule);
}

ML_set_XGCValues_fill_rule(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).fill_rule = val;
}


int ML_XGCValues_fill_style(arg)
XGCValues *arg;
{
	return((*(arg)).fill_style);
}

ML_set_XGCValues_fill_style(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).fill_style = val;
}


int ML_XGCValues_join_style(arg)
XGCValues *arg;
{
	return((*(arg)).join_style);
}

ML_set_XGCValues_join_style(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).join_style = val;
}


int ML_XGCValues_cap_style(arg)
XGCValues *arg;
{
	return((*(arg)).cap_style);
}
#endif
ML_set_XGCValues_cap_style(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).cap_style = val;
}
#if 0

int ML_XGCValues_line_style(arg)
XGCValues *arg;
{
	return((*(arg)).line_style);
}

ML_set_XGCValues_line_style(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).line_style = val;
}


int ML_XGCValues_line_width(arg)
XGCValues *arg;
{
	return((*(arg)).line_width);
}
#endif
ML_set_XGCValues_line_width(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).line_width = val;
}
#if 0

long unsigned ML_XGCValues_background(arg)
XGCValues *arg;
{
	return((*(arg)).background);
}
#endif
ML_set_XGCValues_background(val, arg)
XGCValues *arg;
long unsigned val;
{
	(*(arg)).background = val;
}
#if 0

long unsigned ML_XGCValues_foreground(arg)
XGCValues *arg;
{
	return((*(arg)).foreground);
}
#endif
ML_set_XGCValues_foreground(val, arg)
XGCValues *arg;
long unsigned val;
{
	(*(arg)).foreground = val;
}
#if 0

long unsigned ML_XGCValues_plane_mask(arg)
XGCValues *arg;
{
	return((*(arg)).plane_mask);
}

ML_set_XGCValues_plane_mask(val, arg)
XGCValues *arg;
long unsigned val;
{
	(*(arg)).plane_mask = val;
}


int ML_XGCValues_function(arg)
XGCValues *arg;
{
	return((*(arg)).function);
}
#endif
ML_set_XGCValues_function(val, arg)
XGCValues *arg;
int val;
{
	(*(arg)).function = val;
}
#if 0

GC ML_alloc_GC(void)
{
	return(GC )malloc(sizeof(struct _XGC));
}

void ML_free_GC(arg)
GC arg;
{
	free(arg);
}

XGCValues *ML_GC_values(arg)
GC arg;
{
	return(&(*(arg)).values);
}

ML_set_GC_values(val, arg)
GC arg;
XGCValues *val;
{
	(*(arg)).values = *val;
}


long unsigned ML_GC_dirty(arg)
GC arg;
{
	return((*(arg)).dirty);
}

ML_set_GC_dirty(val, arg)
GC arg;
long unsigned val;
{
	(*(arg)).dirty = val;
}


int ML_GC_dashes(arg)
GC arg;
{
	return((*(arg)).dashes);
}

ML_set_GC_dashes(val, arg)
GC arg;
int val;
{
	(*(arg)).dashes = val;
}


int ML_GC_rects(arg)
GC arg;
{
	return((*(arg)).rects);
}

ML_set_GC_rects(val, arg)
GC arg;
int val;
{
	(*(arg)).rects = val;
}


GContext ML_GC_gid(arg)
GC arg;
{
	return((*(arg)).gid);
}

ML_set_GC_gid(val, arg)
GC arg;
GContext val;
{
	(*(arg)).gid = val;
}


XExtData *ML_GC_ext_data(arg)
GC arg;
{
	return((*(arg)).ext_data);
}

ML_set_GC_ext_data(val, arg)
GC arg;
XExtData *val;
{
	(*(arg)).ext_data = val;
}


Visual *ML_alloc_Visual(void)
{
	return(Visual *)malloc(sizeof(Visual));
}

void ML_free_Visual(arg)
Visual *arg;
{
	free(arg);
}

int ML_Visual_map_entries(arg)
Visual *arg;
{
	return((*(arg)).map_entries);
}

ML_set_Visual_map_entries(val, arg)
Visual *arg;
int val;
{
	(*(arg)).map_entries = val;
}


int ML_Visual_bits_per_rgb(arg)
Visual *arg;
{
	return((*(arg)).bits_per_rgb);
}

ML_set_Visual_bits_per_rgb(val, arg)
Visual *arg;
int val;
{
	(*(arg)).bits_per_rgb = val;
}


long unsigned ML_Visual_blue_mask(arg)
Visual *arg;
{
	return((*(arg)).blue_mask);
}

ML_set_Visual_blue_mask(val, arg)
Visual *arg;
long unsigned val;
{
	(*(arg)).blue_mask = val;
}


long unsigned ML_Visual_green_mask(arg)
Visual *arg;
{
	return((*(arg)).green_mask);
}

ML_set_Visual_green_mask(val, arg)
Visual *arg;
long unsigned val;
{
	(*(arg)).green_mask = val;
}


long unsigned ML_Visual_red_mask(arg)
Visual *arg;
{
	return((*(arg)).red_mask);
}

ML_set_Visual_red_mask(val, arg)
Visual *arg;
long unsigned val;
{
	(*(arg)).red_mask = val;
}


int ML_Visual_class(arg)
Visual *arg;
{
	return((*(arg)).class);
}

ML_set_Visual_class(val, arg)
Visual *arg;
int val;
{
	(*(arg)).class = val;
}


VisualID ML_Visual_visualid(arg)
Visual *arg;
{
	return((*(arg)).visualid);
}

ML_set_Visual_visualid(val, arg)
Visual *arg;
VisualID val;
{
	(*(arg)).visualid = val;
}


XExtData *ML_Visual_ext_data(arg)
Visual *arg;
{
	return((*(arg)).ext_data);
}

ML_set_Visual_ext_data(val, arg)
Visual *arg;
XExtData *val;
{
	(*(arg)).ext_data = val;
}


Depth *ML_alloc_Depth(void)
{
	return(Depth *)malloc(sizeof(Depth));
}

void ML_free_Depth(arg)
Depth *arg;
{
	free(arg);
}

Visual *ML_Depth_visuals_el(arg, i0)
int i0;
Depth *arg;
{
	return(&((*(arg)).visuals)[i0]);
}

ML_set_Depth_visuals_el(val, arg, i0)
int i0;
Depth *arg;
Visual *val;
{
	((*(arg)).visuals)[i0] = *val;
}


int ML_Depth_nvisuals(arg)
Depth *arg;
{
	return((*(arg)).nvisuals);
}

ML_set_Depth_nvisuals(val, arg)
Depth *arg;
int val;
{
	(*(arg)).nvisuals = val;
}


int ML_Depth_depth(arg)
Depth *arg;
{
	return((*(arg)).depth);
}

ML_set_Depth_depth(val, arg)
Depth *arg;
int val;
{
	(*(arg)).depth = val;
}


Screen *ML_alloc_Screen(void)
{
	return(Screen *)malloc(sizeof(Screen));
}

void ML_free_Screen(arg)
Screen *arg;
{
	free(arg);
}

long ML_Screen_root_input_mask(arg)
Screen *arg;
{
	return((*(arg)).root_input_mask);
}

ML_set_Screen_root_input_mask(val, arg)
Screen *arg;
long val;
{
	(*(arg)).root_input_mask = val;
}


int ML_Screen_save_unders(arg)
Screen *arg;
{
	return((*(arg)).save_unders);
}

ML_set_Screen_save_unders(val, arg)
Screen *arg;
int val;
{
	(*(arg)).save_unders = val;
}


int ML_Screen_backing_store(arg)
Screen *arg;
{
	return((*(arg)).backing_store);
}

ML_set_Screen_backing_store(val, arg)
Screen *arg;
int val;
{
	(*(arg)).backing_store = val;
}


int ML_Screen_min_maps(arg)
Screen *arg;
{
	return((*(arg)).min_maps);
}

ML_set_Screen_min_maps(val, arg)
Screen *arg;
int val;
{
	(*(arg)).min_maps = val;
}


int ML_Screen_max_maps(arg)
Screen *arg;
{
	return((*(arg)).max_maps);
}

ML_set_Screen_max_maps(val, arg)
Screen *arg;
int val;
{
	(*(arg)).max_maps = val;
}


long unsigned ML_Screen_black_pixel(arg)
Screen *arg;
{
	return((*(arg)).black_pixel);
}

ML_set_Screen_black_pixel(val, arg)
Screen *arg;
long unsigned val;
{
	(*(arg)).black_pixel = val;
}


long unsigned ML_Screen_white_pixel(arg)
Screen *arg;
{
	return((*(arg)).white_pixel);
}

ML_set_Screen_white_pixel(val, arg)
Screen *arg;
long unsigned val;
{
	(*(arg)).white_pixel = val;
}


Colormap ML_Screen_cmap(arg)
Screen *arg;
{
	return((*(arg)).cmap);
}

ML_set_Screen_cmap(val, arg)
Screen *arg;
Colormap val;
{
	(*(arg)).cmap = val;
}


GC *ML_Screen_default_gc(arg)
Screen *arg;
{
	return(&(*(arg)).default_gc);
}

ML_set_Screen_default_gc(val, arg)
Screen *arg;
GC *val;
{
	(*(arg)).default_gc = *val;
}


Visual *ML_Screen_root_visual(arg)
Screen *arg;
{
	return((*(arg)).root_visual);
}

ML_set_Screen_root_visual(val, arg)
Screen *arg;
Visual *val;
{
	(*(arg)).root_visual = val;
}


int ML_Screen_root_depth(arg)
Screen *arg;
{
	return((*(arg)).root_depth);
}

ML_set_Screen_root_depth(val, arg)
Screen *arg;
int val;
{
	(*(arg)).root_depth = val;
}


Depth *ML_Screen_depths_el(arg, i0)
int i0;
Screen *arg;
{
	return(&((*(arg)).depths)[i0]);
}

ML_set_Screen_depths_el(val, arg, i0)
int i0;
Screen *arg;
Depth *val;
{
	((*(arg)).depths)[i0] = *val;
}


int ML_Screen_ndepths(arg)
Screen *arg;
{
	return((*(arg)).ndepths);
}

ML_set_Screen_ndepths(val, arg)
Screen *arg;
int val;
{
	(*(arg)).ndepths = val;
}


int ML_Screen_mheight(arg)
Screen *arg;
{
	return((*(arg)).mheight);
}

ML_set_Screen_mheight(val, arg)
Screen *arg;
int val;
{
	(*(arg)).mheight = val;
}


int ML_Screen_mwidth(arg)
Screen *arg;
{
	return((*(arg)).mwidth);
}

ML_set_Screen_mwidth(val, arg)
Screen *arg;
int val;
{
	(*(arg)).mwidth = val;
}


int ML_Screen_height(arg)
Screen *arg;
{
	return((*(arg)).height);
}

ML_set_Screen_height(val, arg)
Screen *arg;
int val;
{
	(*(arg)).height = val;
}


int ML_Screen_width(arg)
Screen *arg;
{
	return((*(arg)).width);
}

ML_set_Screen_width(val, arg)
Screen *arg;
int val;
{
	(*(arg)).width = val;
}


Window ML_Screen_root(arg)
Screen *arg;
{
	return((*(arg)).root);
}

ML_set_Screen_root(val, arg)
Screen *arg;
Window val;
{
	(*(arg)).root = val;
}


struct _XDisplay *ML_Screen_display(arg)
Screen *arg;
{
	return((*(arg)).display);
}

ML_set_Screen_display(val, arg)
Screen *arg;
struct _XDisplay *val;
{
	(*(arg)).display = val;
}


XExtData *ML_Screen_ext_data(arg)
Screen *arg;
{
	return((*(arg)).ext_data);
}

ML_set_Screen_ext_data(val, arg)
Screen *arg;
XExtData *val;
{
	(*(arg)).ext_data = val;
}


ScreenFormat *ML_alloc_ScreenFormat(void)
{
	return(ScreenFormat *)malloc(sizeof(ScreenFormat));
}

void ML_free_ScreenFormat(arg)
ScreenFormat *arg;
{
	free(arg);
}

int ML_ScreenFormat_scanline_pad(arg)
ScreenFormat *arg;
{
	return((*(arg)).scanline_pad);
}

ML_set_ScreenFormat_scanline_pad(val, arg)
ScreenFormat *arg;
int val;
{
	(*(arg)).scanline_pad = val;
}


int ML_ScreenFormat_bits_per_pixel(arg)
ScreenFormat *arg;
{
	return((*(arg)).bits_per_pixel);
}

ML_set_ScreenFormat_bits_per_pixel(val, arg)
ScreenFormat *arg;
int val;
{
	(*(arg)).bits_per_pixel = val;
}


int ML_ScreenFormat_depth(arg)
ScreenFormat *arg;
{
	return((*(arg)).depth);
}

ML_set_ScreenFormat_depth(val, arg)
ScreenFormat *arg;
int val;
{
	(*(arg)).depth = val;
}


XExtData *ML_ScreenFormat_ext_data(arg)
ScreenFormat *arg;
{
	return((*(arg)).ext_data);
}

ML_set_ScreenFormat_ext_data(val, arg)
ScreenFormat *arg;
XExtData *val;
{
	(*(arg)).ext_data = val;
}
#endif
XSetWindowAttributes *ML_alloc_XSetWindowAttributes(void)
{
	return(XSetWindowAttributes *)malloc(sizeof(XSetWindowAttributes));
}
#if 0
void ML_free_XSetWindowAttributes(arg)
XSetWindowAttributes *arg;
{
	free(arg);
}

Cursor ML_XSetWindowAttributes_cursor(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).cursor);
}

ML_set_XSetWindowAttributes_cursor(val, arg)
XSetWindowAttributes *arg;
Cursor val;
{
	(*(arg)).cursor = val;
}


Colormap ML_XSetWindowAttributes_colormap(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).colormap);
}

ML_set_XSetWindowAttributes_colormap(val, arg)
XSetWindowAttributes *arg;
Colormap val;
{
	(*(arg)).colormap = val;
}


int ML_XSetWindowAttributes_override_redirect(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).override_redirect);
}
#endif
ML_set_XSetWindowAttributes_override_redirect(val, arg)
XSetWindowAttributes *arg;
int val;
{
	(*(arg)).override_redirect = val;
}
#if 0

long ML_XSetWindowAttributes_do_not_propagate_mask(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).do_not_propagate_mask);
}

ML_set_XSetWindowAttributes_do_not_propagate_mask(val, arg)
XSetWindowAttributes *arg;
long val;
{
	(*(arg)).do_not_propagate_mask = val;
}


long ML_XSetWindowAttributes_event_mask(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).event_mask);
}

ML_set_XSetWindowAttributes_event_mask(val, arg)
XSetWindowAttributes *arg;
long val;
{
	(*(arg)).event_mask = val;
}


int ML_XSetWindowAttributes_save_under(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).save_under);
}
#endif
ML_set_XSetWindowAttributes_save_under(val, arg)
XSetWindowAttributes *arg;
int val;
{
	(*(arg)).save_under = val;
}

#if 0
long unsigned ML_XSetWindowAttributes_backing_pixel(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).backing_pixel);
}

ML_set_XSetWindowAttributes_backing_pixel(val, arg)
XSetWindowAttributes *arg;
long unsigned val;
{
	(*(arg)).backing_pixel = val;
}


long unsigned ML_XSetWindowAttributes_backing_planes(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).backing_planes);
}

ML_set_XSetWindowAttributes_backing_planes(val, arg)
XSetWindowAttributes *arg;
long unsigned val;
{
	(*(arg)).backing_planes = val;
}


int ML_XSetWindowAttributes_backing_store(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).backing_store);
}
#endif
ML_set_XSetWindowAttributes_backing_store(val, arg)
XSetWindowAttributes *arg;
int val;
{
	(*(arg)).backing_store = val;
}
#if 0

int ML_XSetWindowAttributes_win_gravity(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).win_gravity);
}

ML_set_XSetWindowAttributes_win_gravity(val, arg)
XSetWindowAttributes *arg;
int val;
{
	(*(arg)).win_gravity = val;
}


int ML_XSetWindowAttributes_bit_gravity(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).bit_gravity);
}

ML_set_XSetWindowAttributes_bit_gravity(val, arg)
XSetWindowAttributes *arg;
int val;
{
	(*(arg)).bit_gravity = val;
}


long unsigned ML_XSetWindowAttributes_border_pixel(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).border_pixel);
}

ML_set_XSetWindowAttributes_border_pixel(val, arg)
XSetWindowAttributes *arg;
long unsigned val;
{
	(*(arg)).border_pixel = val;
}


Pixmap ML_XSetWindowAttributes_border_pixmap(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).border_pixmap);
}

ML_set_XSetWindowAttributes_border_pixmap(val, arg)
XSetWindowAttributes *arg;
Pixmap val;
{
	(*(arg)).border_pixmap = val;
}


long unsigned ML_XSetWindowAttributes_background_pixel(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).background_pixel);
}

ML_set_XSetWindowAttributes_background_pixel(val, arg)
XSetWindowAttributes *arg;
long unsigned val;
{
	(*(arg)).background_pixel = val;
}


Pixmap ML_XSetWindowAttributes_background_pixmap(arg)
XSetWindowAttributes *arg;
{
	return((*(arg)).background_pixmap);
}

ML_set_XSetWindowAttributes_background_pixmap(val, arg)
XSetWindowAttributes *arg;
Pixmap val;
{
	(*(arg)).background_pixmap = val;
}


XWindowAttributes *ML_alloc_XWindowAttributes(void)
{
	return(XWindowAttributes *)malloc(sizeof(XWindowAttributes));
}

void ML_free_XWindowAttributes(arg)
XWindowAttributes *arg;
{
	free(arg);
}

Screen *ML_XWindowAttributes_screen(arg)
XWindowAttributes *arg;
{
	return((*(arg)).screen);
}

ML_set_XWindowAttributes_screen(val, arg)
XWindowAttributes *arg;
Screen *val;
{
	(*(arg)).screen = val;
}


int ML_XWindowAttributes_override_redirect(arg)
XWindowAttributes *arg;
{
	return((*(arg)).override_redirect);
}

ML_set_XWindowAttributes_override_redirect(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).override_redirect = val;
}


long ML_XWindowAttributes_do_not_propagate_mask(arg)
XWindowAttributes *arg;
{
	return((*(arg)).do_not_propagate_mask);
}

ML_set_XWindowAttributes_do_not_propagate_mask(val, arg)
XWindowAttributes *arg;
long val;
{
	(*(arg)).do_not_propagate_mask = val;
}


long ML_XWindowAttributes_your_event_mask(arg)
XWindowAttributes *arg;
{
	return((*(arg)).your_event_mask);
}

ML_set_XWindowAttributes_your_event_mask(val, arg)
XWindowAttributes *arg;
long val;
{
	(*(arg)).your_event_mask = val;
}


long ML_XWindowAttributes_all_event_masks(arg)
XWindowAttributes *arg;
{
	return((*(arg)).all_event_masks);
}

ML_set_XWindowAttributes_all_event_masks(val, arg)
XWindowAttributes *arg;
long val;
{
	(*(arg)).all_event_masks = val;
}


int ML_XWindowAttributes_map_state(arg)
XWindowAttributes *arg;
{
	return((*(arg)).map_state);
}

ML_set_XWindowAttributes_map_state(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).map_state = val;
}


int ML_XWindowAttributes_map_installed(arg)
XWindowAttributes *arg;
{
	return((*(arg)).map_installed);
}

ML_set_XWindowAttributes_map_installed(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).map_installed = val;
}


Colormap ML_XWindowAttributes_colormap(arg)
XWindowAttributes *arg;
{
	return((*(arg)).colormap);
}

ML_set_XWindowAttributes_colormap(val, arg)
XWindowAttributes *arg;
Colormap val;
{
	(*(arg)).colormap = val;
}


int ML_XWindowAttributes_save_under(arg)
XWindowAttributes *arg;
{
	return((*(arg)).save_under);
}

ML_set_XWindowAttributes_save_under(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).save_under = val;
}


long unsigned ML_XWindowAttributes_backing_pixel(arg)
XWindowAttributes *arg;
{
	return((*(arg)).backing_pixel);
}

ML_set_XWindowAttributes_backing_pixel(val, arg)
XWindowAttributes *arg;
long unsigned val;
{
	(*(arg)).backing_pixel = val;
}


long unsigned ML_XWindowAttributes_backing_planes(arg)
XWindowAttributes *arg;
{
	return((*(arg)).backing_planes);
}

ML_set_XWindowAttributes_backing_planes(val, arg)
XWindowAttributes *arg;
long unsigned val;
{
	(*(arg)).backing_planes = val;
}


int ML_XWindowAttributes_backing_store(arg)
XWindowAttributes *arg;
{
	return((*(arg)).backing_store);
}

ML_set_XWindowAttributes_backing_store(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).backing_store = val;
}


int ML_XWindowAttributes_win_gravity(arg)
XWindowAttributes *arg;
{
	return((*(arg)).win_gravity);
}

ML_set_XWindowAttributes_win_gravity(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).win_gravity = val;
}


int ML_XWindowAttributes_bit_gravity(arg)
XWindowAttributes *arg;
{
	return((*(arg)).bit_gravity);
}

ML_set_XWindowAttributes_bit_gravity(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).bit_gravity = val;
}


int ML_XWindowAttributes_class(arg)
XWindowAttributes *arg;
{
	return((*(arg)).class);
}

ML_set_XWindowAttributes_class(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).class = val;
}


Window ML_XWindowAttributes_root(arg)
XWindowAttributes *arg;
{
	return((*(arg)).root);
}

ML_set_XWindowAttributes_root(val, arg)
XWindowAttributes *arg;
Window val;
{
	(*(arg)).root = val;
}


Visual *ML_XWindowAttributes_visual(arg)
XWindowAttributes *arg;
{
	return((*(arg)).visual);
}

ML_set_XWindowAttributes_visual(val, arg)
XWindowAttributes *arg;
Visual *val;
{
	(*(arg)).visual = val;
}


int ML_XWindowAttributes_depth(arg)
XWindowAttributes *arg;
{
	return((*(arg)).depth);
}

ML_set_XWindowAttributes_depth(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).depth = val;
}


int ML_XWindowAttributes_border_width(arg)
XWindowAttributes *arg;
{
	return((*(arg)).border_width);
}

ML_set_XWindowAttributes_border_width(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).border_width = val;
}


int ML_XWindowAttributes_height(arg)
XWindowAttributes *arg;
{
	return((*(arg)).height);
}

ML_set_XWindowAttributes_height(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).height = val;
}


int ML_XWindowAttributes_width(arg)
XWindowAttributes *arg;
{
	return((*(arg)).width);
}

ML_set_XWindowAttributes_width(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).width = val;
}


int ML_XWindowAttributes_y(arg)
XWindowAttributes *arg;
{
	return((*(arg)).y);
}

ML_set_XWindowAttributes_y(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).y = val;
}


int ML_XWindowAttributes_x(arg)
XWindowAttributes *arg;
{
	return((*(arg)).x);
}

ML_set_XWindowAttributes_x(val, arg)
XWindowAttributes *arg;
int val;
{
	(*(arg)).x = val;
}


XHostAddress *ML_alloc_XHostAddress(void)
{
	return(XHostAddress *)malloc(sizeof(XHostAddress));
}

void ML_free_XHostAddress(arg)
XHostAddress *arg;
{
	free(arg);
}

char *ML_XHostAddress_address(arg)
XHostAddress *arg;
{
	return((*(arg)).address);
}

ML_set_XHostAddress_address(val, arg)
XHostAddress *arg;
char *val;
{
	(*(arg)).address = val;
}


int ML_XHostAddress_length(arg)
XHostAddress *arg;
{
	return((*(arg)).length);
}

ML_set_XHostAddress_length(val, arg)
XHostAddress *arg;
int val;
{
	(*(arg)).length = val;
}


int ML_XHostAddress_family(arg)
XHostAddress *arg;
{
	return((*(arg)).family);
}

ML_set_XHostAddress_family(val, arg)
XHostAddress *arg;
int val;
{
	(*(arg)).family = val;
}


XImage *ML_alloc_XImage(void)
{
	return(XImage *)malloc(sizeof(XImage));
}
#endif
void ML_free_XImage(arg)
XImage *arg;
{
	free(arg);
}
#if 0
char *ML_XImage_obdata(arg)
XImage *arg;
{
	return((*(arg)).obdata);
}

ML_set_XImage_obdata(val, arg)
XImage *arg;
char *val;
{
	(*(arg)).obdata = val;
}


long unsigned ML_XImage_blue_mask(arg)
XImage *arg;
{
	return((*(arg)).blue_mask);
}

ML_set_XImage_blue_mask(val, arg)
XImage *arg;
long unsigned val;
{
	(*(arg)).blue_mask = val;
}


long unsigned ML_XImage_green_mask(arg)
XImage *arg;
{
	return((*(arg)).green_mask);
}

ML_set_XImage_green_mask(val, arg)
XImage *arg;
long unsigned val;
{
	(*(arg)).green_mask = val;
}


long unsigned ML_XImage_red_mask(arg)
XImage *arg;
{
	return((*(arg)).red_mask);
}

ML_set_XImage_red_mask(val, arg)
XImage *arg;
long unsigned val;
{
	(*(arg)).red_mask = val;
}


int ML_XImage_bits_per_pixel(arg)
XImage *arg;
{
	return((*(arg)).bits_per_pixel);
}

ML_set_XImage_bits_per_pixel(val, arg)
XImage *arg;
int val;
{
	(*(arg)).bits_per_pixel = val;
}


int ML_XImage_bytes_per_line(arg)
XImage *arg;
{
	return((*(arg)).bytes_per_line);
}

ML_set_XImage_bytes_per_line(val, arg)
XImage *arg;
int val;
{
	(*(arg)).bytes_per_line = val;
}


int ML_XImage_depth(arg)
XImage *arg;
{
	return((*(arg)).depth);
}

ML_set_XImage_depth(val, arg)
XImage *arg;
int val;
{
	(*(arg)).depth = val;
}


int ML_XImage_bitmap_pad(arg)
XImage *arg;
{
	return((*(arg)).bitmap_pad);
}

ML_set_XImage_bitmap_pad(val, arg)
XImage *arg;
int val;
{
	(*(arg)).bitmap_pad = val;
}


int ML_XImage_bitmap_bit_order(arg)
XImage *arg;
{
	return((*(arg)).bitmap_bit_order);
}
#endif
ML_set_XImage_bitmap_bit_order(val, arg)
XImage *arg;
int val;
{
	(*(arg)).bitmap_bit_order = val;
}
#if 0

int ML_XImage_bitmap_unit(arg)
XImage *arg;
{
	return((*(arg)).bitmap_unit);
}

ML_set_XImage_bitmap_unit(val, arg)
XImage *arg;
int val;
{
	(*(arg)).bitmap_unit = val;
}


int ML_XImage_byte_order(arg)
XImage *arg;
{
	return((*(arg)).byte_order);
}
#endif
ML_set_XImage_byte_order(val, arg)
XImage *arg;
int val;
{
	(*(arg)).byte_order = val;
}
#if 0

char *ML_XImage_data(arg)
XImage *arg;
{
	return((*(arg)).data);
}
#endif
ML_set_XImage_data(val, arg)
XImage *arg;
char *val;
{
	(*(arg)).data = val;
}
#if 0

int ML_XImage_format(arg)
XImage *arg;
{
	return((*(arg)).format);
}

ML_set_XImage_format(val, arg)
XImage *arg;
int val;
{
	(*(arg)).format = val;
}


int ML_XImage_xoffset(arg)
XImage *arg;
{
	return((*(arg)).xoffset);
}

ML_set_XImage_xoffset(val, arg)
XImage *arg;
int val;
{
	(*(arg)).xoffset = val;
}


int ML_XImage_height(arg)
XImage *arg;
{
	return((*(arg)).height);
}

ML_set_XImage_height(val, arg)
XImage *arg;
int val;
{
	(*(arg)).height = val;
}


int ML_XImage_width(arg)
XImage *arg;
{
	return((*(arg)).width);
}

ML_set_XImage_width(val, arg)
XImage *arg;
int val;
{
	(*(arg)).width = val;
}

#endif
XWindowChanges *ML_alloc_XWindowChanges(void)
{
	return(XWindowChanges *)malloc(sizeof(XWindowChanges));
}
#if 0
void ML_free_XWindowChanges(arg)
XWindowChanges *arg;
{
	free(arg);
}

int ML_XWindowChanges_stack_mode(arg)
XWindowChanges *arg;
{
	return((*(arg)).stack_mode);
}
#endif
ML_set_XWindowChanges_stack_mode(val, arg)
XWindowChanges *arg;
int val;
{
	(*(arg)).stack_mode = val;
}
#if 0

Window ML_XWindowChanges_sibling(arg)
XWindowChanges *arg;
{
	return((*(arg)).sibling);
}
#endif
ML_set_XWindowChanges_sibling(val, arg)
XWindowChanges *arg;
Window val;
{
	(*(arg)).sibling = val;
}
#if 0

int ML_XWindowChanges_border_width(arg)
XWindowChanges *arg;
{
	return((*(arg)).border_width);
}

ML_set_XWindowChanges_border_width(val, arg)
XWindowChanges *arg;
int val;
{
	(*(arg)).border_width = val;
}


int ML_XWindowChanges_height(arg)
XWindowChanges *arg;
{
	return((*(arg)).height);
}
#endif
ML_set_XWindowChanges_height(val, arg)
XWindowChanges *arg;
int val;
{
	(*(arg)).height = val;
}
#if 0

int ML_XWindowChanges_width(arg)
XWindowChanges *arg;
{
	return((*(arg)).width);
}
#endif
ML_set_XWindowChanges_width(val, arg)
XWindowChanges *arg;
int val;
{
	(*(arg)).width = val;
}
#if 0

int ML_XWindowChanges_y(arg)
XWindowChanges *arg;
{
	return((*(arg)).y);
}
#endif
ML_set_XWindowChanges_y(val, arg)
XWindowChanges *arg;
int val;
{
	(*(arg)).y = val;
}
#if 0

int ML_XWindowChanges_x(arg)
XWindowChanges *arg;
{
	return((*(arg)).x);
}
#endif
ML_set_XWindowChanges_x(val, arg)
XWindowChanges *arg;
int val;
{
	(*(arg)).x = val;
}


XColor *ML_alloc_XColor(void)
{
	return(XColor *)malloc(sizeof(XColor));
}
#if 0
void ML_free_XColor(arg)
XColor *arg;
{
	free(arg);
}

char ML_XColor_pad(arg)
XColor *arg;
{
	return((*(arg)).pad);
}

ML_set_XColor_pad(val, arg)
XColor *arg;
char val;
{
	(*(arg)).pad = val;
}


char ML_XColor_flags(arg)
XColor *arg;
{
	return((*(arg)).flags);
}
#endif
ML_set_XColor_flags(val, arg)
XColor *arg;
char val;
{
	(*(arg)).flags = val;
}
#if 0

short unsigned ML_XColor_blue(arg)
XColor *arg;
{
	return((*(arg)).blue);
}
#endif
ML_set_XColor_blue(val, arg)
XColor *arg;
short unsigned val;
{
	(*(arg)).blue = val;
}
#if 0

short unsigned ML_XColor_green(arg)
XColor *arg;
{
	return((*(arg)).green);
}
#endif
ML_set_XColor_green(val, arg)
XColor *arg;
short unsigned val;
{
	(*(arg)).green = val;
}
#if 0

short unsigned ML_XColor_red(arg)
XColor *arg;
{
	return((*(arg)).red);
}
#endif
ML_set_XColor_red(val, arg)
XColor *arg;
short unsigned val;
{
	(*(arg)).red = val;
}
#if 0

long unsigned ML_XColor_pixel(arg)
XColor *arg;
{
	return((*(arg)).pixel);
}
#endif
ML_set_XColor_pixel(val, arg)
XColor *arg;
long unsigned val;
{
	(*(arg)).pixel = val;
}
#if 0

XSegment *ML_alloc_XSegment(void)
{
	return(XSegment *)malloc(sizeof(XSegment));
}

void ML_free_XSegment(arg)
XSegment *arg;
{
	free(arg);
}

short ML_XSegment_y2(arg)
XSegment *arg;
{
	return((*(arg)).y2);
}

ML_set_XSegment_y2(val, arg)
XSegment *arg;
short val;
{
	(*(arg)).y2 = val;
}


short ML_XSegment_x2(arg)
XSegment *arg;
{
	return((*(arg)).x2);
}

ML_set_XSegment_x2(val, arg)
XSegment *arg;
short val;
{
	(*(arg)).x2 = val;
}


short ML_XSegment_y1(arg)
XSegment *arg;
{
	return((*(arg)).y1);
}

ML_set_XSegment_y1(val, arg)
XSegment *arg;
short val;
{
	(*(arg)).y1 = val;
}


short ML_XSegment_x1(arg)
XSegment *arg;
{
	return((*(arg)).x1);
}

ML_set_XSegment_x1(val, arg)
XSegment *arg;
short val;
{
	(*(arg)).x1 = val;
}


XPoint *ML_alloc_XPoint(void)
{
	return(XPoint *)malloc(sizeof(XPoint));
}
#endif
void ML_free_XPoint(arg)
XPoint *arg;
{
	free(arg);
}
#if 0
short ML_XPoint_y(arg)
XPoint *arg;
{
	return((*(arg)).y);
}

ML_set_XPoint_y(val, arg)
XPoint *arg;
short val;
{
	(*(arg)).y = val;
}


short ML_XPoint_x(arg)
XPoint *arg;
{
	return((*(arg)).x);
}

ML_set_XPoint_x(val, arg)
XPoint *arg;
short val;
{
	(*(arg)).x = val;
}


XRectangle *ML_alloc_XRectangle(void)
{
	return(XRectangle *)malloc(sizeof(XRectangle));
}

void ML_free_XRectangle(arg)
XRectangle *arg;
{
	free(arg);
}

short unsigned ML_XRectangle_height(arg)
XRectangle *arg;
{
	return((*(arg)).height);
}

ML_set_XRectangle_height(val, arg)
XRectangle *arg;
short unsigned val;
{
	(*(arg)).height = val;
}


short unsigned ML_XRectangle_width(arg)
XRectangle *arg;
{
	return((*(arg)).width);
}

ML_set_XRectangle_width(val, arg)
XRectangle *arg;
short unsigned val;
{
	(*(arg)).width = val;
}


short ML_XRectangle_y(arg)
XRectangle *arg;
{
	return((*(arg)).y);
}

ML_set_XRectangle_y(val, arg)
XRectangle *arg;
short val;
{
	(*(arg)).y = val;
}


short ML_XRectangle_x(arg)
XRectangle *arg;
{
	return((*(arg)).x);
}

ML_set_XRectangle_x(val, arg)
XRectangle *arg;
short val;
{
	(*(arg)).x = val;
}


XArc *ML_alloc_XArc(void)
{
	return(XArc *)malloc(sizeof(XArc));
}

void ML_free_XArc(arg)
XArc *arg;
{
	free(arg);
}

short ML_XArc_angle2(arg)
XArc *arg;
{
	return((*(arg)).angle2);
}

ML_set_XArc_angle2(val, arg)
XArc *arg;
short val;
{
	(*(arg)).angle2 = val;
}


short ML_XArc_angle1(arg)
XArc *arg;
{
	return((*(arg)).angle1);
}

ML_set_XArc_angle1(val, arg)
XArc *arg;
short val;
{
	(*(arg)).angle1 = val;
}


short unsigned ML_XArc_height(arg)
XArc *arg;
{
	return((*(arg)).height);
}

ML_set_XArc_height(val, arg)
XArc *arg;
short unsigned val;
{
	(*(arg)).height = val;
}


short unsigned ML_XArc_width(arg)
XArc *arg;
{
	return((*(arg)).width);
}

ML_set_XArc_width(val, arg)
XArc *arg;
short unsigned val;
{
	(*(arg)).width = val;
}


short ML_XArc_y(arg)
XArc *arg;
{
	return((*(arg)).y);
}

ML_set_XArc_y(val, arg)
XArc *arg;
short val;
{
	(*(arg)).y = val;
}


short ML_XArc_x(arg)
XArc *arg;
{
	return((*(arg)).x);
}

ML_set_XArc_x(val, arg)
XArc *arg;
short val;
{
	(*(arg)).x = val;
}


XKeyboardControl *ML_alloc_XKeyboardControl(void)
{
	return(XKeyboardControl *)malloc(sizeof(XKeyboardControl));
}

void ML_free_XKeyboardControl(arg)
XKeyboardControl *arg;
{
	free(arg);
}

int ML_XKeyboardControl_auto_repeat_mode(arg)
XKeyboardControl *arg;
{
	return((*(arg)).auto_repeat_mode);
}

ML_set_XKeyboardControl_auto_repeat_mode(val, arg)
XKeyboardControl *arg;
int val;
{
	(*(arg)).auto_repeat_mode = val;
}


int ML_XKeyboardControl_key(arg)
XKeyboardControl *arg;
{
	return((*(arg)).key);
}

ML_set_XKeyboardControl_key(val, arg)
XKeyboardControl *arg;
int val;
{
	(*(arg)).key = val;
}


int ML_XKeyboardControl_led_mode(arg)
XKeyboardControl *arg;
{
	return((*(arg)).led_mode);
}

ML_set_XKeyboardControl_led_mode(val, arg)
XKeyboardControl *arg;
int val;
{
	(*(arg)).led_mode = val;
}


int ML_XKeyboardControl_led(arg)
XKeyboardControl *arg;
{
	return((*(arg)).led);
}

ML_set_XKeyboardControl_led(val, arg)
XKeyboardControl *arg;
int val;
{
	(*(arg)).led = val;
}


int ML_XKeyboardControl_bell_duration(arg)
XKeyboardControl *arg;
{
	return((*(arg)).bell_duration);
}

ML_set_XKeyboardControl_bell_duration(val, arg)
XKeyboardControl *arg;
int val;
{
	(*(arg)).bell_duration = val;
}


int ML_XKeyboardControl_bell_pitch(arg)
XKeyboardControl *arg;
{
	return((*(arg)).bell_pitch);
}

ML_set_XKeyboardControl_bell_pitch(val, arg)
XKeyboardControl *arg;
int val;
{
	(*(arg)).bell_pitch = val;
}


int ML_XKeyboardControl_bell_percent(arg)
XKeyboardControl *arg;
{
	return((*(arg)).bell_percent);
}

ML_set_XKeyboardControl_bell_percent(val, arg)
XKeyboardControl *arg;
int val;
{
	(*(arg)).bell_percent = val;
}


int ML_XKeyboardControl_key_click_percent(arg)
XKeyboardControl *arg;
{
	return((*(arg)).key_click_percent);
}

ML_set_XKeyboardControl_key_click_percent(val, arg)
XKeyboardControl *arg;
int val;
{
	(*(arg)).key_click_percent = val;
}


XKeyboardState *ML_alloc_XKeyboardState(void)
{
	return(XKeyboardState *)malloc(sizeof(XKeyboardState));
}

void ML_free_XKeyboardState(arg)
XKeyboardState *arg;
{
	free(arg);
}

char ML_XKeyboardState_auto_repeats_el(arg, i0)
int i0;
XKeyboardState *arg;
{
	return(((*(arg)).auto_repeats)[i0]);
}

ML_set_XKeyboardState_auto_repeats_el(val, arg, i0)
int i0;
XKeyboardState *arg;
char val;
{
	((*(arg)).auto_repeats)[i0] = val;
}


int ML_XKeyboardState_global_auto_repeat(arg)
XKeyboardState *arg;
{
	return((*(arg)).global_auto_repeat);
}

ML_set_XKeyboardState_global_auto_repeat(val, arg)
XKeyboardState *arg;
int val;
{
	(*(arg)).global_auto_repeat = val;
}


long unsigned ML_XKeyboardState_led_mask(arg)
XKeyboardState *arg;
{
	return((*(arg)).led_mask);
}

ML_set_XKeyboardState_led_mask(val, arg)
XKeyboardState *arg;
long unsigned val;
{
	(*(arg)).led_mask = val;
}


int unsigned ML_XKeyboardState_bell_duration(arg)
XKeyboardState *arg;
{
	return((*(arg)).bell_duration);
}

ML_set_XKeyboardState_bell_duration(val, arg)
XKeyboardState *arg;
int unsigned val;
{
	(*(arg)).bell_duration = val;
}


int unsigned ML_XKeyboardState_bell_pitch(arg)
XKeyboardState *arg;
{
	return((*(arg)).bell_pitch);
}

ML_set_XKeyboardState_bell_pitch(val, arg)
XKeyboardState *arg;
int unsigned val;
{
	(*(arg)).bell_pitch = val;
}


int ML_XKeyboardState_bell_percent(arg)
XKeyboardState *arg;
{
	return((*(arg)).bell_percent);
}

ML_set_XKeyboardState_bell_percent(val, arg)
XKeyboardState *arg;
int val;
{
	(*(arg)).bell_percent = val;
}


int ML_XKeyboardState_key_click_percent(arg)
XKeyboardState *arg;
{
	return((*(arg)).key_click_percent);
}

ML_set_XKeyboardState_key_click_percent(val, arg)
XKeyboardState *arg;
int val;
{
	(*(arg)).key_click_percent = val;
}


XTimeCoord *ML_alloc_XTimeCoord(void)
{
	return(XTimeCoord *)malloc(sizeof(XTimeCoord));
}

void ML_free_XTimeCoord(arg)
XTimeCoord *arg;
{
	free(arg);
}

short ML_XTimeCoord_y(arg)
XTimeCoord *arg;
{
	return((*(arg)).y);
}

ML_set_XTimeCoord_y(val, arg)
XTimeCoord *arg;
short val;
{
	(*(arg)).y = val;
}


short ML_XTimeCoord_x(arg)
XTimeCoord *arg;
{
	return((*(arg)).x);
}

ML_set_XTimeCoord_x(val, arg)
XTimeCoord *arg;
short val;
{
	(*(arg)).x = val;
}


Time ML_XTimeCoord_time(arg)
XTimeCoord *arg;
{
	return((*(arg)).time);
}

ML_set_XTimeCoord_time(val, arg)
XTimeCoord *arg;
Time val;
{
	(*(arg)).time = val;
}


XModifierKeymap *ML_alloc_XModifierKeymap(void)
{
	return(XModifierKeymap *)malloc(sizeof(XModifierKeymap));
}

void ML_free_XModifierKeymap(arg)
XModifierKeymap *arg;
{
	free(arg);
}

KeyCode ML_XModifierKeymap_modifiermap(arg)
XModifierKeymap *arg;
{
	return(*((*(arg)).modifiermap));
}

ML_set_XModifierKeymap_modifiermap(val, arg)
XModifierKeymap *arg;
KeyCode val;
{
	*((*(arg)).modifiermap) = val;
}


int ML_XModifierKeymap_max_keypermod(arg)
XModifierKeymap *arg;
{
	return((*(arg)).max_keypermod);
}

ML_set_XModifierKeymap_max_keypermod(val, arg)
XModifierKeymap *arg;
int val;
{
	(*(arg)).max_keypermod = val;
}


Display *ML_alloc_Display(void)
{
	return(Display *)malloc(sizeof(Display));
}

void ML_free_Display(arg)
Display *arg;
{
	free(arg);
}

int unsigned ML_Display_mode_switch(arg)
Display *arg;
{
	return((*(arg)).mode_switch);
}

ML_set_Display_mode_switch(val, arg)
Display *arg;
int unsigned val;
{
	(*(arg)).mode_switch = val;
}


long unsigned ML_Display_flags(arg)
Display *arg;
{
	return((*(arg)).flags);
}

ML_set_Display_flags(val, arg)
Display *arg;
long unsigned val;
{
	(*(arg)).flags = val;
}


int ML_Display_reconfigure_wm_window_succeeded(arg)
Display *arg;
{
	return(((*(arg)).reconfigure_wm_window).succeeded);
}

ML_set_Display_reconfigure_wm_window_succeeded(val, arg)
Display *arg;
int val;
{
	((*(arg)).reconfigure_wm_window).succeeded = val;
}


long ML_Display_reconfigure_wm_window_sequence_number(arg)
Display *arg;
{
	return(((*(arg)).reconfigure_wm_window).sequence_number);
}

ML_set_Display_reconfigure_wm_window_sequence_number(val, arg)
Display *arg;
long val;
{
	((*(arg)).reconfigure_wm_window).sequence_number = val;
}


struct _DisplayAtoms *ML_Display_atoms(arg)
Display *arg;
{
	return((*(arg)).atoms);
}

ML_set_Display_atoms(val, arg)
Display *arg;
struct _DisplayAtoms *val;
{
	(*(arg)).atoms = val;
}


Font ML_Display_cursor_font(arg)
Display *arg;
{
	return((*(arg)).cursor_font);
}

ML_set_Display_cursor_font(val, arg)
Display *arg;
Font val;
{
	(*(arg)).cursor_font = val;
}


struct XKeytrans *ML_Display_key_bindings(arg)
Display *arg;
{
	return((*(arg)).key_bindings);
}

ML_set_Display_key_bindings(val, arg)
Display *arg;
struct XKeytrans *val;
{
	(*(arg)).key_bindings = val;
}


KeySym ML_Display_lock_meaning(arg)
Display *arg;
{
	return((*(arg)).lock_meaning);
}

ML_set_Display_lock_meaning(val, arg)
Display *arg;
KeySym val;
{
	(*(arg)).lock_meaning = val;
}


_XExtension *ML_Display_ext_procs(arg)
Display *arg;
{
	return((*(arg)).ext_procs);
}

ML_set_Display_ext_procs(val, arg)
Display *arg;
_XExtension *val;
{
	(*(arg)).ext_procs = val;
}


int ML_Display_ext_number(arg)
Display *arg;
{
	return((*(arg)).ext_number);
}

ML_set_Display_ext_number(val, arg)
Display *arg;
int val;
{
	(*(arg)).ext_number = val;
}


long unsigned ML_Display_scratch_length(arg)
Display *arg;
{
	return((*(arg)).scratch_length);
}

ML_set_Display_scratch_length(val, arg)
Display *arg;
long unsigned val;
{
	(*(arg)).scratch_length = val;
}


char *ML_Display_scratch_buffer(arg)
Display *arg;
{
	return((*(arg)).scratch_buffer);
}

ML_set_Display_scratch_buffer(val, arg)
Display *arg;
char *val;
{
	(*(arg)).scratch_buffer = val;
}


char *ML_Display_xdefaults(arg)
Display *arg;
{
	return((*(arg)).xdefaults);
}

ML_set_Display_xdefaults(val, arg)
Display *arg;
char *val;
{
	(*(arg)).xdefaults = val;
}


int ML_Display_keysyms_per_keycode(arg)
Display *arg;
{
	return((*(arg)).keysyms_per_keycode);
}

ML_set_Display_keysyms_per_keycode(val, arg)
Display *arg;
int val;
{
	(*(arg)).keysyms_per_keycode = val;
}


XModifierKeymap *ML_Display_modifiermap(arg)
Display *arg;
{
	return((*(arg)).modifiermap);
}

ML_set_Display_modifiermap(val, arg)
Display *arg;
XModifierKeymap *val;
{
	(*(arg)).modifiermap = val;
}


KeySym ML_Display_keysyms(arg)
Display *arg;
{
	return(*((*(arg)).keysyms));
}

ML_set_Display_keysyms(val, arg)
Display *arg;
KeySym val;
{
	*((*(arg)).keysyms) = val;
}


int ML_Display_max_keycode(arg)
Display *arg;
{
	return((*(arg)).max_keycode);
}

ML_set_Display_max_keycode(val, arg)
Display *arg;
int val;
{
	(*(arg)).max_keycode = val;
}


int ML_Display_min_keycode(arg)
Display *arg;
{
	return((*(arg)).min_keycode);
}

ML_set_Display_min_keycode(val, arg)
Display *arg;
int val;
{
	(*(arg)).min_keycode = val;
}


Window ML_Display_current(arg)
Display *arg;
{
	return((*(arg)).current);
}

ML_set_Display_current(val, arg)
Display *arg;
Window val;
{
	(*(arg)).current = val;
}


long unsigned ML_Display_motion_buffer(arg)
Display *arg;
{
	return((*(arg)).motion_buffer);
}

ML_set_Display_motion_buffer(val, arg)
Display *arg;
long unsigned val;
{
	(*(arg)).motion_buffer = val;
}


Screen *ML_Display_screens_el(arg, i0)
int i0;
Display *arg;
{
	return(&((*(arg)).screens)[i0]);
}

ML_set_Display_screens_el(val, arg, i0)
int i0;
Display *arg;
Screen *val;
{
	((*(arg)).screens)[i0] = *val;
}


int ML_Display_nscreens(arg)
Display *arg;
{
	return((*(arg)).nscreens);
}

ML_set_Display_nscreens(val, arg)
Display *arg;
int val;
{
	(*(arg)).nscreens = val;
}


int ML_Display_default_screen(arg)
Display *arg;
{
	return((*(arg)).default_screen);
}

ML_set_Display_default_screen(val, arg)
Display *arg;
int val;
{
	(*(arg)).default_screen = val;
}


char *ML_Display_display_name(arg)
Display *arg;
{
	return((*(arg)).display_name);
}

ML_set_Display_display_name(val, arg)
Display *arg;
char *val;
{
	(*(arg)).display_name = val;
}


struct _XrmHashBucketRec *ML_Display_db(arg)
Display *arg;
{
	return((*(arg)).db);
}

ML_set_Display_db(val, arg)
Display *arg;
struct _XrmHashBucketRec *val;
{
	(*(arg)).db = val;
}


unsigned ML_Display_max_request_size(arg)
Display *arg;
{
	return((*(arg)).max_request_size);
}

ML_set_Display_max_request_size(val, arg)
Display *arg;
unsigned val;
{
	(*(arg)).max_request_size = val;
}


char *ML_Display_bufmax(arg)
Display *arg;
{
	return((*(arg)).bufmax);
}

ML_set_Display_bufmax(val, arg)
Display *arg;
char *val;
{
	(*(arg)).bufmax = val;
}


char *ML_Display_bufptr(arg)
Display *arg;
{
	return((*(arg)).bufptr);
}

ML_set_Display_bufptr(val, arg)
Display *arg;
char *val;
{
	(*(arg)).bufptr = val;
}


char *ML_Display_buffer(arg)
Display *arg;
{
	return((*(arg)).buffer);
}

ML_set_Display_buffer(val, arg)
Display *arg;
char *val;
{
	(*(arg)).buffer = val;
}


char *ML_Display_last_req(arg)
Display *arg;
{
	return((*(arg)).last_req);
}

ML_set_Display_last_req(val, arg)
Display *arg;
char *val;
{
	(*(arg)).last_req = val;
}


long unsigned ML_Display_request(arg)
Display *arg;
{
	return((*(arg)).request);
}

ML_set_Display_request(val, arg)
Display *arg;
long unsigned val;
{
	(*(arg)).request = val;
}


long unsigned ML_Display_last_request_read(arg)
Display *arg;
{
	return((*(arg)).last_request_read);
}

ML_set_Display_last_request_read(val, arg)
Display *arg;
long unsigned val;
{
	(*(arg)).last_request_read = val;
}


int ML_Display_qlen(arg)
Display *arg;
{
	return((*(arg)).qlen);
}

ML_set_Display_qlen(val, arg)
Display *arg;
int val;
{
	(*(arg)).qlen = val;
}


struct _XSQEvent *ML_Display_tail(arg)
Display *arg;
{
	return((*(arg)).tail);
}

ML_set_Display_tail(val, arg)
Display *arg;
struct _XSQEvent *val;
{
	(*(arg)).tail = val;
}


struct _XSQEvent *ML_Display_head(arg)
Display *arg;
{
	return((*(arg)).head);
}

ML_set_Display_head(val, arg)
Display *arg;
struct _XSQEvent *val;
{
	(*(arg)).head = val;
}


int ML_Display_release(arg)
Display *arg;
{
	return((*(arg)).release);
}

ML_set_Display_release(val, arg)
Display *arg;
int val;
{
	(*(arg)).release = val;
}


int ML_Display_vnumber(arg)
Display *arg;
{
	return((*(arg)).vnumber);
}

ML_set_Display_vnumber(val, arg)
Display *arg;
int val;
{
	(*(arg)).vnumber = val;
}


ScreenFormat *ML_Display_pixmap_format_el(arg, i0)
int i0;
Display *arg;
{
	return(&((*(arg)).pixmap_format)[i0]);
}

ML_set_Display_pixmap_format_el(val, arg, i0)
int i0;
Display *arg;
ScreenFormat *val;
{
	((*(arg)).pixmap_format)[i0] = *val;
}


int ML_Display_nformats(arg)
Display *arg;
{
	return((*(arg)).nformats);
}

ML_set_Display_nformats(val, arg)
Display *arg;
int val;
{
	(*(arg)).nformats = val;
}


int ML_Display_bitmap_bit_order(arg)
Display *arg;
{
	return((*(arg)).bitmap_bit_order);
}

ML_set_Display_bitmap_bit_order(val, arg)
Display *arg;
int val;
{
	(*(arg)).bitmap_bit_order = val;
}


int ML_Display_bitmap_pad(arg)
Display *arg;
{
	return((*(arg)).bitmap_pad);
}

ML_set_Display_bitmap_pad(val, arg)
Display *arg;
int val;
{
	(*(arg)).bitmap_pad = val;
}


int ML_Display_bitmap_unit(arg)
Display *arg;
{
	return((*(arg)).bitmap_unit);
}

ML_set_Display_bitmap_unit(val, arg)
Display *arg;
int val;
{
	(*(arg)).bitmap_unit = val;
}


int ML_Display_byte_order(arg)
Display *arg;
{
	return((*(arg)).byte_order);
}

ML_set_Display_byte_order(val, arg)
Display *arg;
int val;
{
	(*(arg)).byte_order = val;
}


int ML_Display_resource_shift(arg)
Display *arg;
{
	return((*(arg)).resource_shift);
}

ML_set_Display_resource_shift(val, arg)
Display *arg;
int val;
{
	(*(arg)).resource_shift = val;
}


long ML_Display_resource_id(arg)
Display *arg;
{
	return((*(arg)).resource_id);
}

ML_set_Display_resource_id(val, arg)
Display *arg;
long val;
{
	(*(arg)).resource_id = val;
}


long ML_Display_resource_mask(arg)
Display *arg;
{
	return((*(arg)).resource_mask);
}

ML_set_Display_resource_mask(val, arg)
Display *arg;
long val;
{
	(*(arg)).resource_mask = val;
}


long ML_Display_resource_base(arg)
Display *arg;
{
	return((*(arg)).resource_base);
}

ML_set_Display_resource_base(val, arg)
Display *arg;
long val;
{
	(*(arg)).resource_base = val;
}


char *ML_Display_vendor(arg)
Display *arg;
{
	return((*(arg)).vendor);
}

ML_set_Display_vendor(val, arg)
Display *arg;
char *val;
{
	(*(arg)).vendor = val;
}


int ML_Display_proto_minor_version(arg)
Display *arg;
{
	return((*(arg)).proto_minor_version);
}

ML_set_Display_proto_minor_version(val, arg)
Display *arg;
int val;
{
	(*(arg)).proto_minor_version = val;
}


int ML_Display_proto_major_version(arg)
Display *arg;
{
	return((*(arg)).proto_major_version);
}

ML_set_Display_proto_major_version(val, arg)
Display *arg;
int val;
{
	(*(arg)).proto_major_version = val;
}


int ML_Display_lock(arg)
Display *arg;
{
	return((*(arg)).lock);
}

ML_set_Display_lock(val, arg)
Display *arg;
int val;
{
	(*(arg)).lock = val;
}


int ML_Display_fd(arg)
Display *arg;
{
	return((*(arg)).fd);
}

ML_set_Display_fd(val, arg)
Display *arg;
int val;
{
	(*(arg)).fd = val;
}


struct _XDisplay *ML_Display_next(arg)
Display *arg;
{
	return((*(arg)).next);
}

ML_set_Display_next(val, arg)
Display *arg;
struct _XDisplay *val;
{
	(*(arg)).next = val;
}


XExtData *ML_Display_ext_data(arg)
Display *arg;
{
	return((*(arg)).ext_data);
}

ML_set_Display_ext_data(val, arg)
Display *arg;
XExtData *val;
{
	(*(arg)).ext_data = val;
}


XKeyEvent *ML_alloc_XKeyEvent(void)
{
	return(XKeyEvent *)malloc(sizeof(XKeyEvent));
}

void ML_free_XKeyEvent(arg)
XKeyEvent *arg;
{
	free(arg);
}

int ML_XKeyEvent_same_screen(arg)
XKeyEvent *arg;
{
	return((*(arg)).same_screen);
}

ML_set_XKeyEvent_same_screen(val, arg)
XKeyEvent *arg;
int val;
{
	(*(arg)).same_screen = val;
}

#endif
int unsigned ML_XKeyEvent_keycode(arg)
XKeyEvent *arg;
{
	return((*(arg)).keycode);
}
#if 0
ML_set_XKeyEvent_keycode(val, arg)
XKeyEvent *arg;
int unsigned val;
{
	(*(arg)).keycode = val;
}

#endif
int unsigned ML_XKeyEvent_state(arg)
XKeyEvent *arg;
{
	return((*(arg)).state);
}
#if 0
ML_set_XKeyEvent_state(val, arg)
XKeyEvent *arg;
int unsigned val;
{
	(*(arg)).state = val;
}


int ML_XKeyEvent_y_root(arg)
XKeyEvent *arg;
{
	return((*(arg)).y_root);
}

ML_set_XKeyEvent_y_root(val, arg)
XKeyEvent *arg;
int val;
{
	(*(arg)).y_root = val;
}


int ML_XKeyEvent_x_root(arg)
XKeyEvent *arg;
{
	return((*(arg)).x_root);
}

ML_set_XKeyEvent_x_root(val, arg)
XKeyEvent *arg;
int val;
{
	(*(arg)).x_root = val;
}


int ML_XKeyEvent_y(arg)
XKeyEvent *arg;
{
	return((*(arg)).y);
}

ML_set_XKeyEvent_y(val, arg)
XKeyEvent *arg;
int val;
{
	(*(arg)).y = val;
}


int ML_XKeyEvent_x(arg)
XKeyEvent *arg;
{
	return((*(arg)).x);
}

ML_set_XKeyEvent_x(val, arg)
XKeyEvent *arg;
int val;
{
	(*(arg)).x = val;
}


Time ML_XKeyEvent_time(arg)
XKeyEvent *arg;
{
	return((*(arg)).time);
}

ML_set_XKeyEvent_time(val, arg)
XKeyEvent *arg;
Time val;
{
	(*(arg)).time = val;
}


Window ML_XKeyEvent_subwindow(arg)
XKeyEvent *arg;
{
	return((*(arg)).subwindow);
}

ML_set_XKeyEvent_subwindow(val, arg)
XKeyEvent *arg;
Window val;
{
	(*(arg)).subwindow = val;
}


Window ML_XKeyEvent_root(arg)
XKeyEvent *arg;
{
	return((*(arg)).root);
}

ML_set_XKeyEvent_root(val, arg)
XKeyEvent *arg;
Window val;
{
	(*(arg)).root = val;
}


Window ML_XKeyEvent_window(arg)
XKeyEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XKeyEvent_window(val, arg)
XKeyEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XKeyEvent_display(arg)
XKeyEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XKeyEvent_display(val, arg)
XKeyEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XKeyEvent_send_event(arg)
XKeyEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XKeyEvent_send_event(val, arg)
XKeyEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XKeyEvent_serial(arg)
XKeyEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XKeyEvent_serial(val, arg)
XKeyEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XKeyEvent_type(arg)
XKeyEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XKeyEvent_type(val, arg)
XKeyEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XButtonEvent *ML_alloc_XButtonEvent(void)
{
	return(XButtonEvent *)malloc(sizeof(XButtonEvent));
}

void ML_free_XButtonEvent(arg)
XButtonEvent *arg;
{
	free(arg);
}

int ML_XButtonEvent_same_screen(arg)
XButtonEvent *arg;
{
	return((*(arg)).same_screen);
}

ML_set_XButtonEvent_same_screen(val, arg)
XButtonEvent *arg;
int val;
{
	(*(arg)).same_screen = val;
}

#endif
int unsigned ML_XButtonEvent_button(arg)
XButtonEvent *arg;
{
	return((*(arg)).button);
}
#if 0
ML_set_XButtonEvent_button(val, arg)
XButtonEvent *arg;
int unsigned val;
{
	(*(arg)).button = val;
}


int unsigned ML_XButtonEvent_state(arg)
XButtonEvent *arg;
{
	return((*(arg)).state);
}

ML_set_XButtonEvent_state(val, arg)
XButtonEvent *arg;
int unsigned val;
{
	(*(arg)).state = val;
}

#endif
int ML_XButtonEvent_y_root(arg)
XButtonEvent *arg;
{
	return((*(arg)).y_root);
}
#if 0
ML_set_XButtonEvent_y_root(val, arg)
XButtonEvent *arg;
int val;
{
	(*(arg)).y_root = val;
}

#endif
int ML_XButtonEvent_x_root(arg)
XButtonEvent *arg;
{
	return((*(arg)).x_root);
}
#if 0
ML_set_XButtonEvent_x_root(val, arg)
XButtonEvent *arg;
int val;
{
	(*(arg)).x_root = val;
}

#endif
int ML_XButtonEvent_y(arg)
XButtonEvent *arg;
{
	return((*(arg)).y);
}
#if 0
ML_set_XButtonEvent_y(val, arg)
XButtonEvent *arg;
int val;
{
	(*(arg)).y = val;
}

#endif
int ML_XButtonEvent_x(arg)
XButtonEvent *arg;
{
	return((*(arg)).x);
}
#if 0
ML_set_XButtonEvent_x(val, arg)
XButtonEvent *arg;
int val;
{
	(*(arg)).x = val;
}


Time ML_XButtonEvent_time(arg)
XButtonEvent *arg;
{
	return((*(arg)).time);
}

ML_set_XButtonEvent_time(val, arg)
XButtonEvent *arg;
Time val;
{
	(*(arg)).time = val;
}


Window ML_XButtonEvent_subwindow(arg)
XButtonEvent *arg;
{
	return((*(arg)).subwindow);
}

ML_set_XButtonEvent_subwindow(val, arg)
XButtonEvent *arg;
Window val;
{
	(*(arg)).subwindow = val;
}


Window ML_XButtonEvent_root(arg)
XButtonEvent *arg;
{
	return((*(arg)).root);
}

ML_set_XButtonEvent_root(val, arg)
XButtonEvent *arg;
Window val;
{
	(*(arg)).root = val;
}


Window ML_XButtonEvent_window(arg)
XButtonEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XButtonEvent_window(val, arg)
XButtonEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XButtonEvent_display(arg)
XButtonEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XButtonEvent_display(val, arg)
XButtonEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XButtonEvent_send_event(arg)
XButtonEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XButtonEvent_send_event(val, arg)
XButtonEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XButtonEvent_serial(arg)
XButtonEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XButtonEvent_serial(val, arg)
XButtonEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XButtonEvent_type(arg)
XButtonEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XButtonEvent_type(val, arg)
XButtonEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XMotionEvent *ML_alloc_XMotionEvent(void)
{
	return(XMotionEvent *)malloc(sizeof(XMotionEvent));
}

void ML_free_XMotionEvent(arg)
XMotionEvent *arg;
{
	free(arg);
}

int ML_XMotionEvent_same_screen(arg)
XMotionEvent *arg;
{
	return((*(arg)).same_screen);
}

ML_set_XMotionEvent_same_screen(val, arg)
XMotionEvent *arg;
int val;
{
	(*(arg)).same_screen = val;
}


char ML_XMotionEvent_is_hint(arg)
XMotionEvent *arg;
{
	return((*(arg)).is_hint);
}

ML_set_XMotionEvent_is_hint(val, arg)
XMotionEvent *arg;
char val;
{
	(*(arg)).is_hint = val;
}


int unsigned ML_XMotionEvent_state(arg)
XMotionEvent *arg;
{
	return((*(arg)).state);
}

ML_set_XMotionEvent_state(val, arg)
XMotionEvent *arg;
int unsigned val;
{
	(*(arg)).state = val;
}


int ML_XMotionEvent_y_root(arg)
XMotionEvent *arg;
{
	return((*(arg)).y_root);
}

ML_set_XMotionEvent_y_root(val, arg)
XMotionEvent *arg;
int val;
{
	(*(arg)).y_root = val;
}


int ML_XMotionEvent_x_root(arg)
XMotionEvent *arg;
{
	return((*(arg)).x_root);
}

ML_set_XMotionEvent_x_root(val, arg)
XMotionEvent *arg;
int val;
{
	(*(arg)).x_root = val;
}

#endif
int ML_XMotionEvent_y(arg)
XMotionEvent *arg;
{
	return((*(arg)).y);
}
#if 0
ML_set_XMotionEvent_y(val, arg)
XMotionEvent *arg;
int val;
{
	(*(arg)).y = val;
}

#endif
int ML_XMotionEvent_x(arg)
XMotionEvent *arg;
{
	return((*(arg)).x);
}
#if 0
ML_set_XMotionEvent_x(val, arg)
XMotionEvent *arg;
int val;
{
	(*(arg)).x = val;
}


Time ML_XMotionEvent_time(arg)
XMotionEvent *arg;
{
	return((*(arg)).time);
}

ML_set_XMotionEvent_time(val, arg)
XMotionEvent *arg;
Time val;
{
	(*(arg)).time = val;
}


Window ML_XMotionEvent_subwindow(arg)
XMotionEvent *arg;
{
	return((*(arg)).subwindow);
}

ML_set_XMotionEvent_subwindow(val, arg)
XMotionEvent *arg;
Window val;
{
	(*(arg)).subwindow = val;
}


Window ML_XMotionEvent_root(arg)
XMotionEvent *arg;
{
	return((*(arg)).root);
}

ML_set_XMotionEvent_root(val, arg)
XMotionEvent *arg;
Window val;
{
	(*(arg)).root = val;
}


Window ML_XMotionEvent_window(arg)
XMotionEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XMotionEvent_window(val, arg)
XMotionEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XMotionEvent_display(arg)
XMotionEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XMotionEvent_display(val, arg)
XMotionEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XMotionEvent_send_event(arg)
XMotionEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XMotionEvent_send_event(val, arg)
XMotionEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XMotionEvent_serial(arg)
XMotionEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XMotionEvent_serial(val, arg)
XMotionEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XMotionEvent_type(arg)
XMotionEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XMotionEvent_type(val, arg)
XMotionEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XCrossingEvent *ML_alloc_XCrossingEvent(void)
{
	return(XCrossingEvent *)malloc(sizeof(XCrossingEvent));
}

void ML_free_XCrossingEvent(arg)
XCrossingEvent *arg;
{
	free(arg);
}

int unsigned ML_XCrossingEvent_state(arg)
XCrossingEvent *arg;
{
	return((*(arg)).state);
}

ML_set_XCrossingEvent_state(val, arg)
XCrossingEvent *arg;
int unsigned val;
{
	(*(arg)).state = val;
}


int ML_XCrossingEvent_focus(arg)
XCrossingEvent *arg;
{
	return((*(arg)).focus);
}

ML_set_XCrossingEvent_focus(val, arg)
XCrossingEvent *arg;
int val;
{
	(*(arg)).focus = val;
}


int ML_XCrossingEvent_same_screen(arg)
XCrossingEvent *arg;
{
	return((*(arg)).same_screen);
}

ML_set_XCrossingEvent_same_screen(val, arg)
XCrossingEvent *arg;
int val;
{
	(*(arg)).same_screen = val;
}


int ML_XCrossingEvent_detail(arg)
XCrossingEvent *arg;
{
	return((*(arg)).detail);
}

ML_set_XCrossingEvent_detail(val, arg)
XCrossingEvent *arg;
int val;
{
	(*(arg)).detail = val;
}


int ML_XCrossingEvent_mode(arg)
XCrossingEvent *arg;
{
	return((*(arg)).mode);
}

ML_set_XCrossingEvent_mode(val, arg)
XCrossingEvent *arg;
int val;
{
	(*(arg)).mode = val;
}

#endif
int ML_XCrossingEvent_y_root(arg)
XCrossingEvent *arg;
{
	return((*(arg)).y_root);
}
#if 0
ML_set_XCrossingEvent_y_root(val, arg)
XCrossingEvent *arg;
int val;
{
	(*(arg)).y_root = val;
}

#endif
int ML_XCrossingEvent_x_root(arg)
XCrossingEvent *arg;
{
	return((*(arg)).x_root);
}
#if 0
ML_set_XCrossingEvent_x_root(val, arg)
XCrossingEvent *arg;
int val;
{
	(*(arg)).x_root = val;
}

#endif
int ML_XCrossingEvent_y(arg)
XCrossingEvent *arg;
{
	return((*(arg)).y);
}
#if 0
ML_set_XCrossingEvent_y(val, arg)
XCrossingEvent *arg;
int val;
{
	(*(arg)).y = val;
}

#endif
int ML_XCrossingEvent_x(arg)
XCrossingEvent *arg;
{
	return((*(arg)).x);
}
#if 0
ML_set_XCrossingEvent_x(val, arg)
XCrossingEvent *arg;
int val;
{
	(*(arg)).x = val;
}


Time ML_XCrossingEvent_time(arg)
XCrossingEvent *arg;
{
	return((*(arg)).time);
}

ML_set_XCrossingEvent_time(val, arg)
XCrossingEvent *arg;
Time val;
{
	(*(arg)).time = val;
}


Window ML_XCrossingEvent_subwindow(arg)
XCrossingEvent *arg;
{
	return((*(arg)).subwindow);
}

ML_set_XCrossingEvent_subwindow(val, arg)
XCrossingEvent *arg;
Window val;
{
	(*(arg)).subwindow = val;
}


Window ML_XCrossingEvent_root(arg)
XCrossingEvent *arg;
{
	return((*(arg)).root);
}

ML_set_XCrossingEvent_root(val, arg)
XCrossingEvent *arg;
Window val;
{
	(*(arg)).root = val;
}


Window ML_XCrossingEvent_window(arg)
XCrossingEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XCrossingEvent_window(val, arg)
XCrossingEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XCrossingEvent_display(arg)
XCrossingEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XCrossingEvent_display(val, arg)
XCrossingEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XCrossingEvent_send_event(arg)
XCrossingEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XCrossingEvent_send_event(val, arg)
XCrossingEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XCrossingEvent_serial(arg)
XCrossingEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XCrossingEvent_serial(val, arg)
XCrossingEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XCrossingEvent_type(arg)
XCrossingEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XCrossingEvent_type(val, arg)
XCrossingEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XFocusChangeEvent *ML_alloc_XFocusChangeEvent(void)
{
	return(XFocusChangeEvent *)malloc(sizeof(XFocusChangeEvent));
}

void ML_free_XFocusChangeEvent(arg)
XFocusChangeEvent *arg;
{
	free(arg);
}

int ML_XFocusChangeEvent_detail(arg)
XFocusChangeEvent *arg;
{
	return((*(arg)).detail);
}

ML_set_XFocusChangeEvent_detail(val, arg)
XFocusChangeEvent *arg;
int val;
{
	(*(arg)).detail = val;
}


int ML_XFocusChangeEvent_mode(arg)
XFocusChangeEvent *arg;
{
	return((*(arg)).mode);
}

ML_set_XFocusChangeEvent_mode(val, arg)
XFocusChangeEvent *arg;
int val;
{
	(*(arg)).mode = val;
}


Window ML_XFocusChangeEvent_window(arg)
XFocusChangeEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XFocusChangeEvent_window(val, arg)
XFocusChangeEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XFocusChangeEvent_display(arg)
XFocusChangeEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XFocusChangeEvent_display(val, arg)
XFocusChangeEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XFocusChangeEvent_send_event(arg)
XFocusChangeEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XFocusChangeEvent_send_event(val, arg)
XFocusChangeEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XFocusChangeEvent_serial(arg)
XFocusChangeEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XFocusChangeEvent_serial(val, arg)
XFocusChangeEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XFocusChangeEvent_type(arg)
XFocusChangeEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XFocusChangeEvent_type(val, arg)
XFocusChangeEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XKeymapEvent *ML_alloc_XKeymapEvent(void)
{
	return(XKeymapEvent *)malloc(sizeof(XKeymapEvent));
}

void ML_free_XKeymapEvent(arg)
XKeymapEvent *arg;
{
	free(arg);
}

char ML_XKeymapEvent_key_vector_el(arg, i0)
int i0;
XKeymapEvent *arg;
{
	return(((*(arg)).key_vector)[i0]);
}

ML_set_XKeymapEvent_key_vector_el(val, arg, i0)
int i0;
XKeymapEvent *arg;
char val;
{
	((*(arg)).key_vector)[i0] = val;
}


Window ML_XKeymapEvent_window(arg)
XKeymapEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XKeymapEvent_window(val, arg)
XKeymapEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XKeymapEvent_display(arg)
XKeymapEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XKeymapEvent_display(val, arg)
XKeymapEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XKeymapEvent_send_event(arg)
XKeymapEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XKeymapEvent_send_event(val, arg)
XKeymapEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XKeymapEvent_serial(arg)
XKeymapEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XKeymapEvent_serial(val, arg)
XKeymapEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XKeymapEvent_type(arg)
XKeymapEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XKeymapEvent_type(val, arg)
XKeymapEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XExposeEvent *ML_alloc_XExposeEvent(void)
{
	return(XExposeEvent *)malloc(sizeof(XExposeEvent));
}

void ML_free_XExposeEvent(arg)
XExposeEvent *arg;
{
	free(arg);
}

int ML_XExposeEvent_count(arg)
XExposeEvent *arg;
{
	return((*(arg)).count);
}

ML_set_XExposeEvent_count(val, arg)
XExposeEvent *arg;
int val;
{
	(*(arg)).count = val;
}

#endif
int ML_XExposeEvent_height(arg)
XExposeEvent *arg;
{
	return((*(arg)).height);
}
#if 0
ML_set_XExposeEvent_height(val, arg)
XExposeEvent *arg;
int val;
{
	(*(arg)).height = val;
}

#endif
int ML_XExposeEvent_width(arg)
XExposeEvent *arg;
{
	return((*(arg)).width);
}
#if 0
ML_set_XExposeEvent_width(val, arg)
XExposeEvent *arg;
int val;
{
	(*(arg)).width = val;
}

#endif
int ML_XExposeEvent_y(arg)
XExposeEvent *arg;
{
	return((*(arg)).y);
}
#if 0
ML_set_XExposeEvent_y(val, arg)
XExposeEvent *arg;
int val;
{
	(*(arg)).y = val;
}

#endif
int ML_XExposeEvent_x(arg)
XExposeEvent *arg;
{
	return((*(arg)).x);
}
#if 0
ML_set_XExposeEvent_x(val, arg)
XExposeEvent *arg;
int val;
{
	(*(arg)).x = val;
}


Window ML_XExposeEvent_window(arg)
XExposeEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XExposeEvent_window(val, arg)
XExposeEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XExposeEvent_display(arg)
XExposeEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XExposeEvent_display(val, arg)
XExposeEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XExposeEvent_send_event(arg)
XExposeEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XExposeEvent_send_event(val, arg)
XExposeEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XExposeEvent_serial(arg)
XExposeEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XExposeEvent_serial(val, arg)
XExposeEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XExposeEvent_type(arg)
XExposeEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XExposeEvent_type(val, arg)
XExposeEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XGraphicsExposeEvent *ML_alloc_XGraphicsExposeEvent(void)
{
	return(XGraphicsExposeEvent *)malloc(sizeof(XGraphicsExposeEvent));
}

void ML_free_XGraphicsExposeEvent(arg)
XGraphicsExposeEvent *arg;
{
	free(arg);
}

int ML_XGraphicsExposeEvent_minor_code(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).minor_code);
}

ML_set_XGraphicsExposeEvent_minor_code(val, arg)
XGraphicsExposeEvent *arg;
int val;
{
	(*(arg)).minor_code = val;
}


int ML_XGraphicsExposeEvent_major_code(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).major_code);
}

ML_set_XGraphicsExposeEvent_major_code(val, arg)
XGraphicsExposeEvent *arg;
int val;
{
	(*(arg)).major_code = val;
}

#endif
int ML_XGraphicsExposeEvent_count(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).count);
}
#if 0
ML_set_XGraphicsExposeEvent_count(val, arg)
XGraphicsExposeEvent *arg;
int val;
{
	(*(arg)).count = val;
}

#endif
int ML_XGraphicsExposeEvent_height(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).height);
}
#if 0
ML_set_XGraphicsExposeEvent_height(val, arg)
XGraphicsExposeEvent *arg;
int val;
{
	(*(arg)).height = val;
}

#endif
int ML_XGraphicsExposeEvent_width(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).width);
}
#if 0
ML_set_XGraphicsExposeEvent_width(val, arg)
XGraphicsExposeEvent *arg;
int val;
{
	(*(arg)).width = val;
}

#endif
int ML_XGraphicsExposeEvent_y(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).y);
}
#if 0
ML_set_XGraphicsExposeEvent_y(val, arg)
XGraphicsExposeEvent *arg;
int val;
{
	(*(arg)).y = val;
}

#endif
int ML_XGraphicsExposeEvent_x(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).x);
}
#if 0
ML_set_XGraphicsExposeEvent_x(val, arg)
XGraphicsExposeEvent *arg;
int val;
{
	(*(arg)).x = val;
}


Drawable ML_XGraphicsExposeEvent_drawable(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).drawable);
}

ML_set_XGraphicsExposeEvent_drawable(val, arg)
XGraphicsExposeEvent *arg;
Drawable val;
{
	(*(arg)).drawable = val;
}


Display *ML_XGraphicsExposeEvent_display(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XGraphicsExposeEvent_display(val, arg)
XGraphicsExposeEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XGraphicsExposeEvent_send_event(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XGraphicsExposeEvent_send_event(val, arg)
XGraphicsExposeEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XGraphicsExposeEvent_serial(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XGraphicsExposeEvent_serial(val, arg)
XGraphicsExposeEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XGraphicsExposeEvent_type(arg)
XGraphicsExposeEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XGraphicsExposeEvent_type(val, arg)
XGraphicsExposeEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XNoExposeEvent *ML_alloc_XNoExposeEvent(void)
{
	return(XNoExposeEvent *)malloc(sizeof(XNoExposeEvent));
}

void ML_free_XNoExposeEvent(arg)
XNoExposeEvent *arg;
{
	free(arg);
}

int ML_XNoExposeEvent_minor_code(arg)
XNoExposeEvent *arg;
{
	return((*(arg)).minor_code);
}

ML_set_XNoExposeEvent_minor_code(val, arg)
XNoExposeEvent *arg;
int val;
{
	(*(arg)).minor_code = val;
}


int ML_XNoExposeEvent_major_code(arg)
XNoExposeEvent *arg;
{
	return((*(arg)).major_code);
}

ML_set_XNoExposeEvent_major_code(val, arg)
XNoExposeEvent *arg;
int val;
{
	(*(arg)).major_code = val;
}


Drawable ML_XNoExposeEvent_drawable(arg)
XNoExposeEvent *arg;
{
	return((*(arg)).drawable);
}

ML_set_XNoExposeEvent_drawable(val, arg)
XNoExposeEvent *arg;
Drawable val;
{
	(*(arg)).drawable = val;
}


Display *ML_XNoExposeEvent_display(arg)
XNoExposeEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XNoExposeEvent_display(val, arg)
XNoExposeEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XNoExposeEvent_send_event(arg)
XNoExposeEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XNoExposeEvent_send_event(val, arg)
XNoExposeEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XNoExposeEvent_serial(arg)
XNoExposeEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XNoExposeEvent_serial(val, arg)
XNoExposeEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XNoExposeEvent_type(arg)
XNoExposeEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XNoExposeEvent_type(val, arg)
XNoExposeEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XVisibilityEvent *ML_alloc_XVisibilityEvent(void)
{
	return(XVisibilityEvent *)malloc(sizeof(XVisibilityEvent));
}

void ML_free_XVisibilityEvent(arg)
XVisibilityEvent *arg;
{
	free(arg);
}

int ML_XVisibilityEvent_state(arg)
XVisibilityEvent *arg;
{
	return((*(arg)).state);
}

ML_set_XVisibilityEvent_state(val, arg)
XVisibilityEvent *arg;
int val;
{
	(*(arg)).state = val;
}


Window ML_XVisibilityEvent_window(arg)
XVisibilityEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XVisibilityEvent_window(val, arg)
XVisibilityEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XVisibilityEvent_display(arg)
XVisibilityEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XVisibilityEvent_display(val, arg)
XVisibilityEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XVisibilityEvent_send_event(arg)
XVisibilityEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XVisibilityEvent_send_event(val, arg)
XVisibilityEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XVisibilityEvent_serial(arg)
XVisibilityEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XVisibilityEvent_serial(val, arg)
XVisibilityEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XVisibilityEvent_type(arg)
XVisibilityEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XVisibilityEvent_type(val, arg)
XVisibilityEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XCreateWindowEvent *ML_alloc_XCreateWindowEvent(void)
{
	return(XCreateWindowEvent *)malloc(sizeof(XCreateWindowEvent));
}

void ML_free_XCreateWindowEvent(arg)
XCreateWindowEvent *arg;
{
	free(arg);
}

int ML_XCreateWindowEvent_override_redirect(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).override_redirect);
}

ML_set_XCreateWindowEvent_override_redirect(val, arg)
XCreateWindowEvent *arg;
int val;
{
	(*(arg)).override_redirect = val;
}


int ML_XCreateWindowEvent_border_width(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).border_width);
}

ML_set_XCreateWindowEvent_border_width(val, arg)
XCreateWindowEvent *arg;
int val;
{
	(*(arg)).border_width = val;
}


int ML_XCreateWindowEvent_height(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).height);
}

ML_set_XCreateWindowEvent_height(val, arg)
XCreateWindowEvent *arg;
int val;
{
	(*(arg)).height = val;
}


int ML_XCreateWindowEvent_width(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).width);
}

ML_set_XCreateWindowEvent_width(val, arg)
XCreateWindowEvent *arg;
int val;
{
	(*(arg)).width = val;
}


int ML_XCreateWindowEvent_y(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).y);
}

ML_set_XCreateWindowEvent_y(val, arg)
XCreateWindowEvent *arg;
int val;
{
	(*(arg)).y = val;
}


int ML_XCreateWindowEvent_x(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).x);
}

ML_set_XCreateWindowEvent_x(val, arg)
XCreateWindowEvent *arg;
int val;
{
	(*(arg)).x = val;
}


Window ML_XCreateWindowEvent_window(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XCreateWindowEvent_window(val, arg)
XCreateWindowEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Window ML_XCreateWindowEvent_parent(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).parent);
}

ML_set_XCreateWindowEvent_parent(val, arg)
XCreateWindowEvent *arg;
Window val;
{
	(*(arg)).parent = val;
}


Display *ML_XCreateWindowEvent_display(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XCreateWindowEvent_display(val, arg)
XCreateWindowEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XCreateWindowEvent_send_event(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XCreateWindowEvent_send_event(val, arg)
XCreateWindowEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XCreateWindowEvent_serial(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XCreateWindowEvent_serial(val, arg)
XCreateWindowEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XCreateWindowEvent_type(arg)
XCreateWindowEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XCreateWindowEvent_type(val, arg)
XCreateWindowEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XDestroyWindowEvent *ML_alloc_XDestroyWindowEvent(void)
{
	return(XDestroyWindowEvent *)malloc(sizeof(XDestroyWindowEvent));
}

void ML_free_XDestroyWindowEvent(arg)
XDestroyWindowEvent *arg;
{
	free(arg);
}

Window ML_XDestroyWindowEvent_window(arg)
XDestroyWindowEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XDestroyWindowEvent_window(val, arg)
XDestroyWindowEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Window ML_XDestroyWindowEvent_event(arg)
XDestroyWindowEvent *arg;
{
	return((*(arg)).event);
}

ML_set_XDestroyWindowEvent_event(val, arg)
XDestroyWindowEvent *arg;
Window val;
{
	(*(arg)).event = val;
}


Display *ML_XDestroyWindowEvent_display(arg)
XDestroyWindowEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XDestroyWindowEvent_display(val, arg)
XDestroyWindowEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XDestroyWindowEvent_send_event(arg)
XDestroyWindowEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XDestroyWindowEvent_send_event(val, arg)
XDestroyWindowEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XDestroyWindowEvent_serial(arg)
XDestroyWindowEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XDestroyWindowEvent_serial(val, arg)
XDestroyWindowEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XDestroyWindowEvent_type(arg)
XDestroyWindowEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XDestroyWindowEvent_type(val, arg)
XDestroyWindowEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XUnmapEvent *ML_alloc_XUnmapEvent(void)
{
	return(XUnmapEvent *)malloc(sizeof(XUnmapEvent));
}

void ML_free_XUnmapEvent(arg)
XUnmapEvent *arg;
{
	free(arg);
}

int ML_XUnmapEvent_from_configure(arg)
XUnmapEvent *arg;
{
	return((*(arg)).from_configure);
}

ML_set_XUnmapEvent_from_configure(val, arg)
XUnmapEvent *arg;
int val;
{
	(*(arg)).from_configure = val;
}


Window ML_XUnmapEvent_window(arg)
XUnmapEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XUnmapEvent_window(val, arg)
XUnmapEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Window ML_XUnmapEvent_event(arg)
XUnmapEvent *arg;
{
	return((*(arg)).event);
}

ML_set_XUnmapEvent_event(val, arg)
XUnmapEvent *arg;
Window val;
{
	(*(arg)).event = val;
}


Display *ML_XUnmapEvent_display(arg)
XUnmapEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XUnmapEvent_display(val, arg)
XUnmapEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XUnmapEvent_send_event(arg)
XUnmapEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XUnmapEvent_send_event(val, arg)
XUnmapEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XUnmapEvent_serial(arg)
XUnmapEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XUnmapEvent_serial(val, arg)
XUnmapEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XUnmapEvent_type(arg)
XUnmapEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XUnmapEvent_type(val, arg)
XUnmapEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XMapEvent *ML_alloc_XMapEvent(void)
{
	return(XMapEvent *)malloc(sizeof(XMapEvent));
}

void ML_free_XMapEvent(arg)
XMapEvent *arg;
{
	free(arg);
}

int ML_XMapEvent_override_redirect(arg)
XMapEvent *arg;
{
	return((*(arg)).override_redirect);
}

ML_set_XMapEvent_override_redirect(val, arg)
XMapEvent *arg;
int val;
{
	(*(arg)).override_redirect = val;
}


Window ML_XMapEvent_window(arg)
XMapEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XMapEvent_window(val, arg)
XMapEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Window ML_XMapEvent_event(arg)
XMapEvent *arg;
{
	return((*(arg)).event);
}

ML_set_XMapEvent_event(val, arg)
XMapEvent *arg;
Window val;
{
	(*(arg)).event = val;
}


Display *ML_XMapEvent_display(arg)
XMapEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XMapEvent_display(val, arg)
XMapEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XMapEvent_send_event(arg)
XMapEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XMapEvent_send_event(val, arg)
XMapEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XMapEvent_serial(arg)
XMapEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XMapEvent_serial(val, arg)
XMapEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XMapEvent_type(arg)
XMapEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XMapEvent_type(val, arg)
XMapEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XMapRequestEvent *ML_alloc_XMapRequestEvent(void)
{
	return(XMapRequestEvent *)malloc(sizeof(XMapRequestEvent));
}

void ML_free_XMapRequestEvent(arg)
XMapRequestEvent *arg;
{
	free(arg);
}

Window ML_XMapRequestEvent_window(arg)
XMapRequestEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XMapRequestEvent_window(val, arg)
XMapRequestEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Window ML_XMapRequestEvent_parent(arg)
XMapRequestEvent *arg;
{
	return((*(arg)).parent);
}

ML_set_XMapRequestEvent_parent(val, arg)
XMapRequestEvent *arg;
Window val;
{
	(*(arg)).parent = val;
}


Display *ML_XMapRequestEvent_display(arg)
XMapRequestEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XMapRequestEvent_display(val, arg)
XMapRequestEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XMapRequestEvent_send_event(arg)
XMapRequestEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XMapRequestEvent_send_event(val, arg)
XMapRequestEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XMapRequestEvent_serial(arg)
XMapRequestEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XMapRequestEvent_serial(val, arg)
XMapRequestEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XMapRequestEvent_type(arg)
XMapRequestEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XMapRequestEvent_type(val, arg)
XMapRequestEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XReparentEvent *ML_alloc_XReparentEvent(void)
{
	return(XReparentEvent *)malloc(sizeof(XReparentEvent));
}

void ML_free_XReparentEvent(arg)
XReparentEvent *arg;
{
	free(arg);
}

int ML_XReparentEvent_override_redirect(arg)
XReparentEvent *arg;
{
	return((*(arg)).override_redirect);
}

ML_set_XReparentEvent_override_redirect(val, arg)
XReparentEvent *arg;
int val;
{
	(*(arg)).override_redirect = val;
}


int ML_XReparentEvent_y(arg)
XReparentEvent *arg;
{
	return((*(arg)).y);
}

ML_set_XReparentEvent_y(val, arg)
XReparentEvent *arg;
int val;
{
	(*(arg)).y = val;
}


int ML_XReparentEvent_x(arg)
XReparentEvent *arg;
{
	return((*(arg)).x);
}

ML_set_XReparentEvent_x(val, arg)
XReparentEvent *arg;
int val;
{
	(*(arg)).x = val;
}


Window ML_XReparentEvent_parent(arg)
XReparentEvent *arg;
{
	return((*(arg)).parent);
}

ML_set_XReparentEvent_parent(val, arg)
XReparentEvent *arg;
Window val;
{
	(*(arg)).parent = val;
}


Window ML_XReparentEvent_window(arg)
XReparentEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XReparentEvent_window(val, arg)
XReparentEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Window ML_XReparentEvent_event(arg)
XReparentEvent *arg;
{
	return((*(arg)).event);
}

ML_set_XReparentEvent_event(val, arg)
XReparentEvent *arg;
Window val;
{
	(*(arg)).event = val;
}


Display *ML_XReparentEvent_display(arg)
XReparentEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XReparentEvent_display(val, arg)
XReparentEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XReparentEvent_send_event(arg)
XReparentEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XReparentEvent_send_event(val, arg)
XReparentEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XReparentEvent_serial(arg)
XReparentEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XReparentEvent_serial(val, arg)
XReparentEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XReparentEvent_type(arg)
XReparentEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XReparentEvent_type(val, arg)
XReparentEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XConfigureEvent *ML_alloc_XConfigureEvent(void)
{
	return(XConfigureEvent *)malloc(sizeof(XConfigureEvent));
}

void ML_free_XConfigureEvent(arg)
XConfigureEvent *arg;
{
	free(arg);
}

int ML_XConfigureEvent_override_redirect(arg)
XConfigureEvent *arg;
{
	return((*(arg)).override_redirect);
}

ML_set_XConfigureEvent_override_redirect(val, arg)
XConfigureEvent *arg;
int val;
{
	(*(arg)).override_redirect = val;
}


Window ML_XConfigureEvent_above(arg)
XConfigureEvent *arg;
{
	return((*(arg)).above);
}

ML_set_XConfigureEvent_above(val, arg)
XConfigureEvent *arg;
Window val;
{
	(*(arg)).above = val;
}


int ML_XConfigureEvent_border_width(arg)
XConfigureEvent *arg;
{
	return((*(arg)).border_width);
}

ML_set_XConfigureEvent_border_width(val, arg)
XConfigureEvent *arg;
int val;
{
	(*(arg)).border_width = val;
}

#endif
int ML_XConfigureEvent_height(arg)
XConfigureEvent *arg;
{
	return((*(arg)).height);
}
#if 0
ML_set_XConfigureEvent_height(val, arg)
XConfigureEvent *arg;
int val;
{
	(*(arg)).height = val;
}

#endif
int ML_XConfigureEvent_width(arg)
XConfigureEvent *arg;
{
	return((*(arg)).width);
}
#if 0
ML_set_XConfigureEvent_width(val, arg)
XConfigureEvent *arg;
int val;
{
	(*(arg)).width = val;
}

#endif
int ML_XConfigureEvent_y(arg)
XConfigureEvent *arg;
{
	return((*(arg)).y);
}
#if 0
ML_set_XConfigureEvent_y(val, arg)
XConfigureEvent *arg;
int val;
{
	(*(arg)).y = val;
}

#endif
int ML_XConfigureEvent_x(arg)
XConfigureEvent *arg;
{
	return((*(arg)).x);
}
#if 0
ML_set_XConfigureEvent_x(val, arg)
XConfigureEvent *arg;
int val;
{
	(*(arg)).x = val;
}


Window ML_XConfigureEvent_window(arg)
XConfigureEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XConfigureEvent_window(val, arg)
XConfigureEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Window ML_XConfigureEvent_event(arg)
XConfigureEvent *arg;
{
	return((*(arg)).event);
}

ML_set_XConfigureEvent_event(val, arg)
XConfigureEvent *arg;
Window val;
{
	(*(arg)).event = val;
}


Display *ML_XConfigureEvent_display(arg)
XConfigureEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XConfigureEvent_display(val, arg)
XConfigureEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XConfigureEvent_send_event(arg)
XConfigureEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XConfigureEvent_send_event(val, arg)
XConfigureEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XConfigureEvent_serial(arg)
XConfigureEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XConfigureEvent_serial(val, arg)
XConfigureEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XConfigureEvent_type(arg)
XConfigureEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XConfigureEvent_type(val, arg)
XConfigureEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XGravityEvent *ML_alloc_XGravityEvent(void)
{
	return(XGravityEvent *)malloc(sizeof(XGravityEvent));
}

void ML_free_XGravityEvent(arg)
XGravityEvent *arg;
{
	free(arg);
}

int ML_XGravityEvent_y(arg)
XGravityEvent *arg;
{
	return((*(arg)).y);
}

ML_set_XGravityEvent_y(val, arg)
XGravityEvent *arg;
int val;
{
	(*(arg)).y = val;
}


int ML_XGravityEvent_x(arg)
XGravityEvent *arg;
{
	return((*(arg)).x);
}

ML_set_XGravityEvent_x(val, arg)
XGravityEvent *arg;
int val;
{
	(*(arg)).x = val;
}


Window ML_XGravityEvent_window(arg)
XGravityEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XGravityEvent_window(val, arg)
XGravityEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Window ML_XGravityEvent_event(arg)
XGravityEvent *arg;
{
	return((*(arg)).event);
}

ML_set_XGravityEvent_event(val, arg)
XGravityEvent *arg;
Window val;
{
	(*(arg)).event = val;
}


Display *ML_XGravityEvent_display(arg)
XGravityEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XGravityEvent_display(val, arg)
XGravityEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XGravityEvent_send_event(arg)
XGravityEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XGravityEvent_send_event(val, arg)
XGravityEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XGravityEvent_serial(arg)
XGravityEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XGravityEvent_serial(val, arg)
XGravityEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XGravityEvent_type(arg)
XGravityEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XGravityEvent_type(val, arg)
XGravityEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XResizeRequestEvent *ML_alloc_XResizeRequestEvent(void)
{
	return(XResizeRequestEvent *)malloc(sizeof(XResizeRequestEvent));
}

void ML_free_XResizeRequestEvent(arg)
XResizeRequestEvent *arg;
{
	free(arg);
}

int ML_XResizeRequestEvent_height(arg)
XResizeRequestEvent *arg;
{
	return((*(arg)).height);
}

ML_set_XResizeRequestEvent_height(val, arg)
XResizeRequestEvent *arg;
int val;
{
	(*(arg)).height = val;
}


int ML_XResizeRequestEvent_width(arg)
XResizeRequestEvent *arg;
{
	return((*(arg)).width);
}

ML_set_XResizeRequestEvent_width(val, arg)
XResizeRequestEvent *arg;
int val;
{
	(*(arg)).width = val;
}


Window ML_XResizeRequestEvent_window(arg)
XResizeRequestEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XResizeRequestEvent_window(val, arg)
XResizeRequestEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XResizeRequestEvent_display(arg)
XResizeRequestEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XResizeRequestEvent_display(val, arg)
XResizeRequestEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XResizeRequestEvent_send_event(arg)
XResizeRequestEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XResizeRequestEvent_send_event(val, arg)
XResizeRequestEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XResizeRequestEvent_serial(arg)
XResizeRequestEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XResizeRequestEvent_serial(val, arg)
XResizeRequestEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XResizeRequestEvent_type(arg)
XResizeRequestEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XResizeRequestEvent_type(val, arg)
XResizeRequestEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XConfigureRequestEvent *ML_alloc_XConfigureRequestEvent(void)
{
	return(XConfigureRequestEvent *)malloc(sizeof(XConfigureRequestEvent));
}

void ML_free_XConfigureRequestEvent(arg)
XConfigureRequestEvent *arg;
{
	free(arg);
}

long unsigned ML_XConfigureRequestEvent_value_mask(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).value_mask);
}

ML_set_XConfigureRequestEvent_value_mask(val, arg)
XConfigureRequestEvent *arg;
long unsigned val;
{
	(*(arg)).value_mask = val;
}


int ML_XConfigureRequestEvent_detail(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).detail);
}

ML_set_XConfigureRequestEvent_detail(val, arg)
XConfigureRequestEvent *arg;
int val;
{
	(*(arg)).detail = val;
}


Window ML_XConfigureRequestEvent_above(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).above);
}

ML_set_XConfigureRequestEvent_above(val, arg)
XConfigureRequestEvent *arg;
Window val;
{
	(*(arg)).above = val;
}


int ML_XConfigureRequestEvent_border_width(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).border_width);
}

ML_set_XConfigureRequestEvent_border_width(val, arg)
XConfigureRequestEvent *arg;
int val;
{
	(*(arg)).border_width = val;
}


int ML_XConfigureRequestEvent_height(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).height);
}

ML_set_XConfigureRequestEvent_height(val, arg)
XConfigureRequestEvent *arg;
int val;
{
	(*(arg)).height = val;
}


int ML_XConfigureRequestEvent_width(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).width);
}

ML_set_XConfigureRequestEvent_width(val, arg)
XConfigureRequestEvent *arg;
int val;
{
	(*(arg)).width = val;
}


int ML_XConfigureRequestEvent_y(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).y);
}

ML_set_XConfigureRequestEvent_y(val, arg)
XConfigureRequestEvent *arg;
int val;
{
	(*(arg)).y = val;
}


int ML_XConfigureRequestEvent_x(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).x);
}

ML_set_XConfigureRequestEvent_x(val, arg)
XConfigureRequestEvent *arg;
int val;
{
	(*(arg)).x = val;
}


Window ML_XConfigureRequestEvent_window(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XConfigureRequestEvent_window(val, arg)
XConfigureRequestEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Window ML_XConfigureRequestEvent_parent(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).parent);
}

ML_set_XConfigureRequestEvent_parent(val, arg)
XConfigureRequestEvent *arg;
Window val;
{
	(*(arg)).parent = val;
}


Display *ML_XConfigureRequestEvent_display(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XConfigureRequestEvent_display(val, arg)
XConfigureRequestEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XConfigureRequestEvent_send_event(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XConfigureRequestEvent_send_event(val, arg)
XConfigureRequestEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XConfigureRequestEvent_serial(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XConfigureRequestEvent_serial(val, arg)
XConfigureRequestEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XConfigureRequestEvent_type(arg)
XConfigureRequestEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XConfigureRequestEvent_type(val, arg)
XConfigureRequestEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XCirculateEvent *ML_alloc_XCirculateEvent(void)
{
	return(XCirculateEvent *)malloc(sizeof(XCirculateEvent));
}

void ML_free_XCirculateEvent(arg)
XCirculateEvent *arg;
{
	free(arg);
}

int ML_XCirculateEvent_place(arg)
XCirculateEvent *arg;
{
	return((*(arg)).place);
}

ML_set_XCirculateEvent_place(val, arg)
XCirculateEvent *arg;
int val;
{
	(*(arg)).place = val;
}


Window ML_XCirculateEvent_window(arg)
XCirculateEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XCirculateEvent_window(val, arg)
XCirculateEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Window ML_XCirculateEvent_event(arg)
XCirculateEvent *arg;
{
	return((*(arg)).event);
}

ML_set_XCirculateEvent_event(val, arg)
XCirculateEvent *arg;
Window val;
{
	(*(arg)).event = val;
}


Display *ML_XCirculateEvent_display(arg)
XCirculateEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XCirculateEvent_display(val, arg)
XCirculateEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XCirculateEvent_send_event(arg)
XCirculateEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XCirculateEvent_send_event(val, arg)
XCirculateEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XCirculateEvent_serial(arg)
XCirculateEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XCirculateEvent_serial(val, arg)
XCirculateEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XCirculateEvent_type(arg)
XCirculateEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XCirculateEvent_type(val, arg)
XCirculateEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XCirculateRequestEvent *ML_alloc_XCirculateRequestEvent(void)
{
	return(XCirculateRequestEvent *)malloc(sizeof(XCirculateRequestEvent));
}

void ML_free_XCirculateRequestEvent(arg)
XCirculateRequestEvent *arg;
{
	free(arg);
}

int ML_XCirculateRequestEvent_place(arg)
XCirculateRequestEvent *arg;
{
	return((*(arg)).place);
}

ML_set_XCirculateRequestEvent_place(val, arg)
XCirculateRequestEvent *arg;
int val;
{
	(*(arg)).place = val;
}


Window ML_XCirculateRequestEvent_window(arg)
XCirculateRequestEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XCirculateRequestEvent_window(val, arg)
XCirculateRequestEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Window ML_XCirculateRequestEvent_parent(arg)
XCirculateRequestEvent *arg;
{
	return((*(arg)).parent);
}

ML_set_XCirculateRequestEvent_parent(val, arg)
XCirculateRequestEvent *arg;
Window val;
{
	(*(arg)).parent = val;
}


Display *ML_XCirculateRequestEvent_display(arg)
XCirculateRequestEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XCirculateRequestEvent_display(val, arg)
XCirculateRequestEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XCirculateRequestEvent_send_event(arg)
XCirculateRequestEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XCirculateRequestEvent_send_event(val, arg)
XCirculateRequestEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XCirculateRequestEvent_serial(arg)
XCirculateRequestEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XCirculateRequestEvent_serial(val, arg)
XCirculateRequestEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XCirculateRequestEvent_type(arg)
XCirculateRequestEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XCirculateRequestEvent_type(val, arg)
XCirculateRequestEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XPropertyEvent *ML_alloc_XPropertyEvent(void)
{
	return(XPropertyEvent *)malloc(sizeof(XPropertyEvent));
}

void ML_free_XPropertyEvent(arg)
XPropertyEvent *arg;
{
	free(arg);
}

int ML_XPropertyEvent_state(arg)
XPropertyEvent *arg;
{
	return((*(arg)).state);
}

ML_set_XPropertyEvent_state(val, arg)
XPropertyEvent *arg;
int val;
{
	(*(arg)).state = val;
}


Time ML_XPropertyEvent_time(arg)
XPropertyEvent *arg;
{
	return((*(arg)).time);
}

ML_set_XPropertyEvent_time(val, arg)
XPropertyEvent *arg;
Time val;
{
	(*(arg)).time = val;
}


Atom ML_XPropertyEvent_atom(arg)
XPropertyEvent *arg;
{
	return((*(arg)).atom);
}

ML_set_XPropertyEvent_atom(val, arg)
XPropertyEvent *arg;
Atom val;
{
	(*(arg)).atom = val;
}


Window ML_XPropertyEvent_window(arg)
XPropertyEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XPropertyEvent_window(val, arg)
XPropertyEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XPropertyEvent_display(arg)
XPropertyEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XPropertyEvent_display(val, arg)
XPropertyEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XPropertyEvent_send_event(arg)
XPropertyEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XPropertyEvent_send_event(val, arg)
XPropertyEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XPropertyEvent_serial(arg)
XPropertyEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XPropertyEvent_serial(val, arg)
XPropertyEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XPropertyEvent_type(arg)
XPropertyEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XPropertyEvent_type(val, arg)
XPropertyEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XSelectionClearEvent *ML_alloc_XSelectionClearEvent(void)
{
	return(XSelectionClearEvent *)malloc(sizeof(XSelectionClearEvent));
}

void ML_free_XSelectionClearEvent(arg)
XSelectionClearEvent *arg;
{
	free(arg);
}

Time ML_XSelectionClearEvent_time(arg)
XSelectionClearEvent *arg;
{
	return((*(arg)).time);
}

ML_set_XSelectionClearEvent_time(val, arg)
XSelectionClearEvent *arg;
Time val;
{
	(*(arg)).time = val;
}


Atom ML_XSelectionClearEvent_selection(arg)
XSelectionClearEvent *arg;
{
	return((*(arg)).selection);
}

ML_set_XSelectionClearEvent_selection(val, arg)
XSelectionClearEvent *arg;
Atom val;
{
	(*(arg)).selection = val;
}


Window ML_XSelectionClearEvent_window(arg)
XSelectionClearEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XSelectionClearEvent_window(val, arg)
XSelectionClearEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XSelectionClearEvent_display(arg)
XSelectionClearEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XSelectionClearEvent_display(val, arg)
XSelectionClearEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XSelectionClearEvent_send_event(arg)
XSelectionClearEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XSelectionClearEvent_send_event(val, arg)
XSelectionClearEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XSelectionClearEvent_serial(arg)
XSelectionClearEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XSelectionClearEvent_serial(val, arg)
XSelectionClearEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XSelectionClearEvent_type(arg)
XSelectionClearEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XSelectionClearEvent_type(val, arg)
XSelectionClearEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XSelectionRequestEvent *ML_alloc_XSelectionRequestEvent(void)
{
	return(XSelectionRequestEvent *)malloc(sizeof(XSelectionRequestEvent));
}

void ML_free_XSelectionRequestEvent(arg)
XSelectionRequestEvent *arg;
{
	free(arg);
}

Time ML_XSelectionRequestEvent_time(arg)
XSelectionRequestEvent *arg;
{
	return((*(arg)).time);
}

ML_set_XSelectionRequestEvent_time(val, arg)
XSelectionRequestEvent *arg;
Time val;
{
	(*(arg)).time = val;
}


Atom ML_XSelectionRequestEvent_property(arg)
XSelectionRequestEvent *arg;
{
	return((*(arg)).property);
}

ML_set_XSelectionRequestEvent_property(val, arg)
XSelectionRequestEvent *arg;
Atom val;
{
	(*(arg)).property = val;
}


Atom ML_XSelectionRequestEvent_target(arg)
XSelectionRequestEvent *arg;
{
	return((*(arg)).target);
}

ML_set_XSelectionRequestEvent_target(val, arg)
XSelectionRequestEvent *arg;
Atom val;
{
	(*(arg)).target = val;
}


Atom ML_XSelectionRequestEvent_selection(arg)
XSelectionRequestEvent *arg;
{
	return((*(arg)).selection);
}

ML_set_XSelectionRequestEvent_selection(val, arg)
XSelectionRequestEvent *arg;
Atom val;
{
	(*(arg)).selection = val;
}


Window ML_XSelectionRequestEvent_requestor(arg)
XSelectionRequestEvent *arg;
{
	return((*(arg)).requestor);
}

ML_set_XSelectionRequestEvent_requestor(val, arg)
XSelectionRequestEvent *arg;
Window val;
{
	(*(arg)).requestor = val;
}


Window ML_XSelectionRequestEvent_owner(arg)
XSelectionRequestEvent *arg;
{
	return((*(arg)).owner);
}

ML_set_XSelectionRequestEvent_owner(val, arg)
XSelectionRequestEvent *arg;
Window val;
{
	(*(arg)).owner = val;
}


Display *ML_XSelectionRequestEvent_display(arg)
XSelectionRequestEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XSelectionRequestEvent_display(val, arg)
XSelectionRequestEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XSelectionRequestEvent_send_event(arg)
XSelectionRequestEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XSelectionRequestEvent_send_event(val, arg)
XSelectionRequestEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XSelectionRequestEvent_serial(arg)
XSelectionRequestEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XSelectionRequestEvent_serial(val, arg)
XSelectionRequestEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XSelectionRequestEvent_type(arg)
XSelectionRequestEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XSelectionRequestEvent_type(val, arg)
XSelectionRequestEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XSelectionEvent *ML_alloc_XSelectionEvent(void)
{
	return(XSelectionEvent *)malloc(sizeof(XSelectionEvent));
}

void ML_free_XSelectionEvent(arg)
XSelectionEvent *arg;
{
	free(arg);
}

Time ML_XSelectionEvent_time(arg)
XSelectionEvent *arg;
{
	return((*(arg)).time);
}

ML_set_XSelectionEvent_time(val, arg)
XSelectionEvent *arg;
Time val;
{
	(*(arg)).time = val;
}


Atom ML_XSelectionEvent_property(arg)
XSelectionEvent *arg;
{
	return((*(arg)).property);
}

ML_set_XSelectionEvent_property(val, arg)
XSelectionEvent *arg;
Atom val;
{
	(*(arg)).property = val;
}


Atom ML_XSelectionEvent_target(arg)
XSelectionEvent *arg;
{
	return((*(arg)).target);
}

ML_set_XSelectionEvent_target(val, arg)
XSelectionEvent *arg;
Atom val;
{
	(*(arg)).target = val;
}


Atom ML_XSelectionEvent_selection(arg)
XSelectionEvent *arg;
{
	return((*(arg)).selection);
}

ML_set_XSelectionEvent_selection(val, arg)
XSelectionEvent *arg;
Atom val;
{
	(*(arg)).selection = val;
}


Window ML_XSelectionEvent_requestor(arg)
XSelectionEvent *arg;
{
	return((*(arg)).requestor);
}

ML_set_XSelectionEvent_requestor(val, arg)
XSelectionEvent *arg;
Window val;
{
	(*(arg)).requestor = val;
}


Display *ML_XSelectionEvent_display(arg)
XSelectionEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XSelectionEvent_display(val, arg)
XSelectionEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XSelectionEvent_send_event(arg)
XSelectionEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XSelectionEvent_send_event(val, arg)
XSelectionEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XSelectionEvent_serial(arg)
XSelectionEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XSelectionEvent_serial(val, arg)
XSelectionEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XSelectionEvent_type(arg)
XSelectionEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XSelectionEvent_type(val, arg)
XSelectionEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XColormapEvent *ML_alloc_XColormapEvent(void)
{
	return(XColormapEvent *)malloc(sizeof(XColormapEvent));
}

void ML_free_XColormapEvent(arg)
XColormapEvent *arg;
{
	free(arg);
}

int ML_XColormapEvent_state(arg)
XColormapEvent *arg;
{
	return((*(arg)).state);
}

ML_set_XColormapEvent_state(val, arg)
XColormapEvent *arg;
int val;
{
	(*(arg)).state = val;
}


int ML_XColormapEvent_new(arg)
XColormapEvent *arg;
{
	return((*(arg)).new);
}

ML_set_XColormapEvent_new(val, arg)
XColormapEvent *arg;
int val;
{
	(*(arg)).new = val;
}


Colormap ML_XColormapEvent_colormap(arg)
XColormapEvent *arg;
{
	return((*(arg)).colormap);
}

ML_set_XColormapEvent_colormap(val, arg)
XColormapEvent *arg;
Colormap val;
{
	(*(arg)).colormap = val;
}


Window ML_XColormapEvent_window(arg)
XColormapEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XColormapEvent_window(val, arg)
XColormapEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XColormapEvent_display(arg)
XColormapEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XColormapEvent_display(val, arg)
XColormapEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XColormapEvent_send_event(arg)
XColormapEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XColormapEvent_send_event(val, arg)
XColormapEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XColormapEvent_serial(arg)
XColormapEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XColormapEvent_serial(val, arg)
XColormapEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XColormapEvent_type(arg)
XColormapEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XColormapEvent_type(val, arg)
XColormapEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XClientMessageEvent *ML_alloc_XClientMessageEvent(void)
{
	return(XClientMessageEvent *)malloc(sizeof(XClientMessageEvent));
}

void ML_free_XClientMessageEvent(arg)
XClientMessageEvent *arg;
{
	free(arg);
}

long ML_XClientMessageEvent_data_l_el(arg, i0)
int i0;
XClientMessageEvent *arg;
{
	return((((*(arg)).data).l)[i0]);
}

ML_set_XClientMessageEvent_data_l_el(val, arg, i0)
int i0;
XClientMessageEvent *arg;
long val;
{
	(((*(arg)).data).l)[i0] = val;
}


short ML_XClientMessageEvent_data_s_el(arg, i0)
int i0;
XClientMessageEvent *arg;
{
	return((((*(arg)).data).s)[i0]);
}

ML_set_XClientMessageEvent_data_s_el(val, arg, i0)
int i0;
XClientMessageEvent *arg;
short val;
{
	(((*(arg)).data).s)[i0] = val;
}


char ML_XClientMessageEvent_data_b_el(arg, i0)
int i0;
XClientMessageEvent *arg;
{
	return((((*(arg)).data).b)[i0]);
}

ML_set_XClientMessageEvent_data_b_el(val, arg, i0)
int i0;
XClientMessageEvent *arg;
char val;
{
	(((*(arg)).data).b)[i0] = val;
}


int ML_XClientMessageEvent_format(arg)
XClientMessageEvent *arg;
{
	return((*(arg)).format);
}

ML_set_XClientMessageEvent_format(val, arg)
XClientMessageEvent *arg;
int val;
{
	(*(arg)).format = val;
}


Atom ML_XClientMessageEvent_message_type(arg)
XClientMessageEvent *arg;
{
	return((*(arg)).message_type);
}

ML_set_XClientMessageEvent_message_type(val, arg)
XClientMessageEvent *arg;
Atom val;
{
	(*(arg)).message_type = val;
}


Window ML_XClientMessageEvent_window(arg)
XClientMessageEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XClientMessageEvent_window(val, arg)
XClientMessageEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XClientMessageEvent_display(arg)
XClientMessageEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XClientMessageEvent_display(val, arg)
XClientMessageEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XClientMessageEvent_send_event(arg)
XClientMessageEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XClientMessageEvent_send_event(val, arg)
XClientMessageEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XClientMessageEvent_serial(arg)
XClientMessageEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XClientMessageEvent_serial(val, arg)
XClientMessageEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XClientMessageEvent_type(arg)
XClientMessageEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XClientMessageEvent_type(val, arg)
XClientMessageEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XMappingEvent *ML_alloc_XMappingEvent(void)
{
	return(XMappingEvent *)malloc(sizeof(XMappingEvent));
}

void ML_free_XMappingEvent(arg)
XMappingEvent *arg;
{
	free(arg);
}

int ML_XMappingEvent_count(arg)
XMappingEvent *arg;
{
	return((*(arg)).count);
}

ML_set_XMappingEvent_count(val, arg)
XMappingEvent *arg;
int val;
{
	(*(arg)).count = val;
}


int ML_XMappingEvent_first_keycode(arg)
XMappingEvent *arg;
{
	return((*(arg)).first_keycode);
}

ML_set_XMappingEvent_first_keycode(val, arg)
XMappingEvent *arg;
int val;
{
	(*(arg)).first_keycode = val;
}


int ML_XMappingEvent_request(arg)
XMappingEvent *arg;
{
	return((*(arg)).request);
}

ML_set_XMappingEvent_request(val, arg)
XMappingEvent *arg;
int val;
{
	(*(arg)).request = val;
}


Window ML_XMappingEvent_window(arg)
XMappingEvent *arg;
{
	return((*(arg)).window);
}

ML_set_XMappingEvent_window(val, arg)
XMappingEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XMappingEvent_display(arg)
XMappingEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XMappingEvent_display(val, arg)
XMappingEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XMappingEvent_send_event(arg)
XMappingEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XMappingEvent_send_event(val, arg)
XMappingEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XMappingEvent_serial(arg)
XMappingEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XMappingEvent_serial(val, arg)
XMappingEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XMappingEvent_type(arg)
XMappingEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XMappingEvent_type(val, arg)
XMappingEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XErrorEvent *ML_alloc_XErrorEvent(void)
{
	return(XErrorEvent *)malloc(sizeof(XErrorEvent));
}

void ML_free_XErrorEvent(arg)
XErrorEvent *arg;
{
	free(arg);
}

char unsigned ML_XErrorEvent_minor_code(arg)
XErrorEvent *arg;
{
	return((*(arg)).minor_code);
}

ML_set_XErrorEvent_minor_code(val, arg)
XErrorEvent *arg;
char unsigned val;
{
	(*(arg)).minor_code = val;
}


char unsigned ML_XErrorEvent_request_code(arg)
XErrorEvent *arg;
{
	return((*(arg)).request_code);
}

ML_set_XErrorEvent_request_code(val, arg)
XErrorEvent *arg;
char unsigned val;
{
	(*(arg)).request_code = val;
}


char unsigned ML_XErrorEvent_error_code(arg)
XErrorEvent *arg;
{
	return((*(arg)).error_code);
}

ML_set_XErrorEvent_error_code(val, arg)
XErrorEvent *arg;
char unsigned val;
{
	(*(arg)).error_code = val;
}


long unsigned ML_XErrorEvent_serial(arg)
XErrorEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XErrorEvent_serial(val, arg)
XErrorEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


XID ML_XErrorEvent_resourceid(arg)
XErrorEvent *arg;
{
	return((*(arg)).resourceid);
}

ML_set_XErrorEvent_resourceid(val, arg)
XErrorEvent *arg;
XID val;
{
	(*(arg)).resourceid = val;
}


Display *ML_XErrorEvent_display(arg)
XErrorEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XErrorEvent_display(val, arg)
XErrorEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XErrorEvent_type(arg)
XErrorEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XErrorEvent_type(val, arg)
XErrorEvent *arg;
int val;
{
	(*(arg)).type = val;
}


XAnyEvent *ML_alloc_XAnyEvent(void)
{
	return(XAnyEvent *)malloc(sizeof(XAnyEvent));
}

void ML_free_XAnyEvent(arg)
XAnyEvent *arg;
{
	free(arg);
}
#endif
Window ML_XAnyEvent_window(arg)
XAnyEvent *arg;
{
	return((*(arg)).window);
}
#if 0
ML_set_XAnyEvent_window(val, arg)
XAnyEvent *arg;
Window val;
{
	(*(arg)).window = val;
}


Display *ML_XAnyEvent_display(arg)
XAnyEvent *arg;
{
	return((*(arg)).display);
}

ML_set_XAnyEvent_display(val, arg)
XAnyEvent *arg;
Display *val;
{
	(*(arg)).display = val;
}


int ML_XAnyEvent_send_event(arg)
XAnyEvent *arg;
{
	return((*(arg)).send_event);
}

ML_set_XAnyEvent_send_event(val, arg)
XAnyEvent *arg;
int val;
{
	(*(arg)).send_event = val;
}


long unsigned ML_XAnyEvent_serial(arg)
XAnyEvent *arg;
{
	return((*(arg)).serial);
}

ML_set_XAnyEvent_serial(val, arg)
XAnyEvent *arg;
long unsigned val;
{
	(*(arg)).serial = val;
}


int ML_XAnyEvent_type(arg)
XAnyEvent *arg;
{
	return((*(arg)).type);
}

ML_set_XAnyEvent_type(val, arg)
XAnyEvent *arg;
int val;
{
	(*(arg)).type = val;
}

#endif
XEvent *ML_alloc_XEvent(void)
{
	return(XEvent *)malloc(sizeof(XEvent));
}
#if 0
void ML_free_XEvent(arg)
XEvent *arg;
{
	free(arg);
}

long ML_XEvent_pad_el(arg, i0)
int i0;
XEvent *arg;
{
	return(((*(arg)).pad)[i0]);
}

ML_set_XEvent_pad_el(val, arg, i0)
int i0;
XEvent *arg;
long val;
{
	((*(arg)).pad)[i0] = val;
}


XKeymapEvent *ML_XEvent_xkeymap(arg)
XEvent *arg;
{
	return(&(*(arg)).xkeymap);
}

ML_set_XEvent_xkeymap(val, arg)
XEvent *arg;
XKeymapEvent *val;
{
	(*(arg)).xkeymap = *val;
}


XErrorEvent *ML_XEvent_xerror(arg)
XEvent *arg;
{
	return(&(*(arg)).xerror);
}

ML_set_XEvent_xerror(val, arg)
XEvent *arg;
XErrorEvent *val;
{
	(*(arg)).xerror = *val;
}


XMappingEvent *ML_XEvent_xmapping(arg)
XEvent *arg;
{
	return(&(*(arg)).xmapping);
}

ML_set_XEvent_xmapping(val, arg)
XEvent *arg;
XMappingEvent *val;
{
	(*(arg)).xmapping = *val;
}


XClientMessageEvent *ML_XEvent_xclient(arg)
XEvent *arg;
{
	return(&(*(arg)).xclient);
}

ML_set_XEvent_xclient(val, arg)
XEvent *arg;
XClientMessageEvent *val;
{
	(*(arg)).xclient = *val;
}


XColormapEvent *ML_XEvent_xcolormap(arg)
XEvent *arg;
{
	return(&(*(arg)).xcolormap);
}

ML_set_XEvent_xcolormap(val, arg)
XEvent *arg;
XColormapEvent *val;
{
	(*(arg)).xcolormap = *val;
}


XSelectionEvent *ML_XEvent_xselection(arg)
XEvent *arg;
{
	return(&(*(arg)).xselection);
}

ML_set_XEvent_xselection(val, arg)
XEvent *arg;
XSelectionEvent *val;
{
	(*(arg)).xselection = *val;
}


XSelectionRequestEvent *ML_XEvent_xselectionrequest(arg)
XEvent *arg;
{
	return(&(*(arg)).xselectionrequest);
}

ML_set_XEvent_xselectionrequest(val, arg)
XEvent *arg;
XSelectionRequestEvent *val;
{
	(*(arg)).xselectionrequest = *val;
}


XSelectionClearEvent *ML_XEvent_xselectionclear(arg)
XEvent *arg;
{
	return(&(*(arg)).xselectionclear);
}

ML_set_XEvent_xselectionclear(val, arg)
XEvent *arg;
XSelectionClearEvent *val;
{
	(*(arg)).xselectionclear = *val;
}


XPropertyEvent *ML_XEvent_xproperty(arg)
XEvent *arg;
{
	return(&(*(arg)).xproperty);
}

ML_set_XEvent_xproperty(val, arg)
XEvent *arg;
XPropertyEvent *val;
{
	(*(arg)).xproperty = *val;
}


XCirculateRequestEvent *ML_XEvent_xcirculaterequest(arg)
XEvent *arg;
{
	return(&(*(arg)).xcirculaterequest);
}

ML_set_XEvent_xcirculaterequest(val, arg)
XEvent *arg;
XCirculateRequestEvent *val;
{
	(*(arg)).xcirculaterequest = *val;
}


XCirculateEvent *ML_XEvent_xcirculate(arg)
XEvent *arg;
{
	return(&(*(arg)).xcirculate);
}

ML_set_XEvent_xcirculate(val, arg)
XEvent *arg;
XCirculateEvent *val;
{
	(*(arg)).xcirculate = *val;
}


XConfigureRequestEvent *ML_XEvent_xconfigurerequest(arg)
XEvent *arg;
{
	return(&(*(arg)).xconfigurerequest);
}

ML_set_XEvent_xconfigurerequest(val, arg)
XEvent *arg;
XConfigureRequestEvent *val;
{
	(*(arg)).xconfigurerequest = *val;
}


XResizeRequestEvent *ML_XEvent_xresizerequest(arg)
XEvent *arg;
{
	return(&(*(arg)).xresizerequest);
}

ML_set_XEvent_xresizerequest(val, arg)
XEvent *arg;
XResizeRequestEvent *val;
{
	(*(arg)).xresizerequest = *val;
}


XGravityEvent *ML_XEvent_xgravity(arg)
XEvent *arg;
{
	return(&(*(arg)).xgravity);
}

ML_set_XEvent_xgravity(val, arg)
XEvent *arg;
XGravityEvent *val;
{
	(*(arg)).xgravity = *val;
}

#endif
XConfigureEvent *ML_XEvent_xconfigure(arg)
XEvent *arg;
{
	return(&(*(arg)).xconfigure);
}
#if 0
ML_set_XEvent_xconfigure(val, arg)
XEvent *arg;
XConfigureEvent *val;
{
	(*(arg)).xconfigure = *val;
}


XReparentEvent *ML_XEvent_xreparent(arg)
XEvent *arg;
{
	return(&(*(arg)).xreparent);
}

ML_set_XEvent_xreparent(val, arg)
XEvent *arg;
XReparentEvent *val;
{
	(*(arg)).xreparent = *val;
}


XMapRequestEvent *ML_XEvent_xmaprequest(arg)
XEvent *arg;
{
	return(&(*(arg)).xmaprequest);
}

ML_set_XEvent_xmaprequest(val, arg)
XEvent *arg;
XMapRequestEvent *val;
{
	(*(arg)).xmaprequest = *val;
}


XMapEvent *ML_XEvent_xmap(arg)
XEvent *arg;
{
	return(&(*(arg)).xmap);
}

ML_set_XEvent_xmap(val, arg)
XEvent *arg;
XMapEvent *val;
{
	(*(arg)).xmap = *val;
}


XUnmapEvent *ML_XEvent_xunmap(arg)
XEvent *arg;
{
	return(&(*(arg)).xunmap);
}

ML_set_XEvent_xunmap(val, arg)
XEvent *arg;
XUnmapEvent *val;
{
	(*(arg)).xunmap = *val;
}


XDestroyWindowEvent *ML_XEvent_xdestroywindow(arg)
XEvent *arg;
{
	return(&(*(arg)).xdestroywindow);
}

ML_set_XEvent_xdestroywindow(val, arg)
XEvent *arg;
XDestroyWindowEvent *val;
{
	(*(arg)).xdestroywindow = *val;
}


XCreateWindowEvent *ML_XEvent_xcreatewindow(arg)
XEvent *arg;
{
	return(&(*(arg)).xcreatewindow);
}

ML_set_XEvent_xcreatewindow(val, arg)
XEvent *arg;
XCreateWindowEvent *val;
{
	(*(arg)).xcreatewindow = *val;
}


XVisibilityEvent *ML_XEvent_xvisibility(arg)
XEvent *arg;
{
	return(&(*(arg)).xvisibility);
}

ML_set_XEvent_xvisibility(val, arg)
XEvent *arg;
XVisibilityEvent *val;
{
	(*(arg)).xvisibility = *val;
}


XNoExposeEvent *ML_XEvent_xnoexpose(arg)
XEvent *arg;
{
	return(&(*(arg)).xnoexpose);
}

ML_set_XEvent_xnoexpose(val, arg)
XEvent *arg;
XNoExposeEvent *val;
{
	(*(arg)).xnoexpose = *val;
}

#endif
XGraphicsExposeEvent *ML_XEvent_xgraphicsexpose(arg)
XEvent *arg;
{
	return(&(*(arg)).xgraphicsexpose);
}
#if 0
ML_set_XEvent_xgraphicsexpose(val, arg)
XEvent *arg;
XGraphicsExposeEvent *val;
{
	(*(arg)).xgraphicsexpose = *val;
}

#endif
XExposeEvent *ML_XEvent_xexpose(arg)
XEvent *arg;
{
	return(&(*(arg)).xexpose);
}
#if 0
ML_set_XEvent_xexpose(val, arg)
XEvent *arg;
XExposeEvent *val;
{
	(*(arg)).xexpose = *val;
}


XFocusChangeEvent *ML_XEvent_xfocus(arg)
XEvent *arg;
{
	return(&(*(arg)).xfocus);
}

ML_set_XEvent_xfocus(val, arg)
XEvent *arg;
XFocusChangeEvent *val;
{
	(*(arg)).xfocus = *val;
}

#endif
XCrossingEvent *ML_XEvent_xcrossing(arg)
XEvent *arg;
{
	return(&(*(arg)).xcrossing);
}
#if 0
ML_set_XEvent_xcrossing(val, arg)
XEvent *arg;
XCrossingEvent *val;
{
	(*(arg)).xcrossing = *val;
}

#endif
XMotionEvent *ML_XEvent_xmotion(arg)
XEvent *arg;
{
	return(&(*(arg)).xmotion);
}
#if 0
ML_set_XEvent_xmotion(val, arg)
XEvent *arg;
XMotionEvent *val;
{
	(*(arg)).xmotion = *val;
}

#endif
XButtonEvent *ML_XEvent_xbutton(arg)
XEvent *arg;
{
	return(&(*(arg)).xbutton);
}
#if 0
ML_set_XEvent_xbutton(val, arg)
XEvent *arg;
XButtonEvent *val;
{
	(*(arg)).xbutton = *val;
}

#endif
XKeyEvent *ML_XEvent_xkey(arg)
XEvent *arg;
{
	return(&(*(arg)).xkey);
}
#if 0
ML_set_XEvent_xkey(val, arg)
XEvent *arg;
XKeyEvent *val;
{
	(*(arg)).xkey = *val;
}

#endif
XAnyEvent *ML_XEvent_xany(arg)
XEvent *arg;
{
	return(&(*(arg)).xany);
}
#if 0
ML_set_XEvent_xany(val, arg)
XEvent *arg;
XAnyEvent *val;
{
	(*(arg)).xany = *val;
}

#endif
int ML_XEvent_type(arg)
XEvent *arg;
{
	return((*(arg)).type);
}
#if 0
ML_set_XEvent_type(val, arg)
XEvent *arg;
int val;
{
	(*(arg)).type = val;
}


_XQEvent *ML_alloc__XQEvent(void)
{
	return(_XQEvent *)malloc(sizeof(_XQEvent));
}

void ML_free__XQEvent(arg)
_XQEvent *arg;
{
	free(arg);
}

XEvent *ML__XQEvent_event(arg)
_XQEvent *arg;
{
	return(&(*(arg)).event);
}

ML_set__XQEvent_event(val, arg)
_XQEvent *arg;
XEvent *val;
{
	(*(arg)).event = *val;
}


struct _XSQEvent *ML__XQEvent_next(arg)
_XQEvent *arg;
{
	return((*(arg)).next);
}

ML_set__XQEvent_next(val, arg)
_XQEvent *arg;
struct _XSQEvent *val;
{
	(*(arg)).next = val;
}


XCharStruct *ML_alloc_XCharStruct(void)
{
	return(XCharStruct *)malloc(sizeof(XCharStruct));
}

void ML_free_XCharStruct(arg)
XCharStruct *arg;
{
	free(arg);
}

short unsigned ML_XCharStruct_attributes(arg)
XCharStruct *arg;
{
	return((*(arg)).attributes);
}

ML_set_XCharStruct_attributes(val, arg)
XCharStruct *arg;
short unsigned val;
{
	(*(arg)).attributes = val;
}


short ML_XCharStruct_descent(arg)
XCharStruct *arg;
{
	return((*(arg)).descent);
}

ML_set_XCharStruct_descent(val, arg)
XCharStruct *arg;
short val;
{
	(*(arg)).descent = val;
}


short ML_XCharStruct_ascent(arg)
XCharStruct *arg;
{
	return((*(arg)).ascent);
}

ML_set_XCharStruct_ascent(val, arg)
XCharStruct *arg;
short val;
{
	(*(arg)).ascent = val;
}


short ML_XCharStruct_width(arg)
XCharStruct *arg;
{
	return((*(arg)).width);
}

ML_set_XCharStruct_width(val, arg)
XCharStruct *arg;
short val;
{
	(*(arg)).width = val;
}


short ML_XCharStruct_rbearing(arg)
XCharStruct *arg;
{
	return((*(arg)).rbearing);
}

ML_set_XCharStruct_rbearing(val, arg)
XCharStruct *arg;
short val;
{
	(*(arg)).rbearing = val;
}


short ML_XCharStruct_lbearing(arg)
XCharStruct *arg;
{
	return((*(arg)).lbearing);
}

ML_set_XCharStruct_lbearing(val, arg)
XCharStruct *arg;
short val;
{
	(*(arg)).lbearing = val;
}


XFontProp *ML_alloc_XFontProp(void)
{
	return(XFontProp *)malloc(sizeof(XFontProp));
}

void ML_free_XFontProp(arg)
XFontProp *arg;
{
	free(arg);
}

long unsigned ML_XFontProp_card32(arg)
XFontProp *arg;
{
	return((*(arg)).card32);
}

ML_set_XFontProp_card32(val, arg)
XFontProp *arg;
long unsigned val;
{
	(*(arg)).card32 = val;
}


Atom ML_XFontProp_name(arg)
XFontProp *arg;
{
	return((*(arg)).name);
}

ML_set_XFontProp_name(val, arg)
XFontProp *arg;
Atom val;
{
	(*(arg)).name = val;
}


XFontStruct *ML_alloc_XFontStruct(void)
{
	return(XFontStruct *)malloc(sizeof(XFontStruct));
}

void ML_free_XFontStruct(arg)
XFontStruct *arg;
{
	free(arg);
}
#endif
int ML_XFontStruct_descent(arg)
XFontStruct *arg;
{
	return((*(arg)).descent);
}
#if 0
ML_set_XFontStruct_descent(val, arg)
XFontStruct *arg;
int val;
{
	(*(arg)).descent = val;
}

#endif
int ML_XFontStruct_ascent(arg)
XFontStruct *arg;
{
	return((*(arg)).ascent);
}
#if 0
ML_set_XFontStruct_ascent(val, arg)
XFontStruct *arg;
int val;
{
	(*(arg)).ascent = val;
}


XCharStruct *ML_XFontStruct_per_char(arg)
XFontStruct *arg;
{
	return((*(arg)).per_char);
}

ML_set_XFontStruct_per_char(val, arg)
XFontStruct *arg;
XCharStruct *val;
{
	(*(arg)).per_char = val;
}


XCharStruct *ML_XFontStruct_max_bounds(arg)
XFontStruct *arg;
{
	return(&(*(arg)).max_bounds);
}

ML_set_XFontStruct_max_bounds(val, arg)
XFontStruct *arg;
XCharStruct *val;
{
	(*(arg)).max_bounds = *val;
}


XCharStruct *ML_XFontStruct_min_bounds(arg)
XFontStruct *arg;
{
	return(&(*(arg)).min_bounds);
}

ML_set_XFontStruct_min_bounds(val, arg)
XFontStruct *arg;
XCharStruct *val;
{
	(*(arg)).min_bounds = *val;
}


XFontProp *ML_XFontStruct_properties_el(arg, i0)
int i0;
XFontStruct *arg;
{
	return(&((*(arg)).properties)[i0]);
}

ML_set_XFontStruct_properties_el(val, arg, i0)
int i0;
XFontStruct *arg;
XFontProp *val;
{
	((*(arg)).properties)[i0] = *val;
}


int ML_XFontStruct_n_properties(arg)
XFontStruct *arg;
{
	return((*(arg)).n_properties);
}

ML_set_XFontStruct_n_properties(val, arg)
XFontStruct *arg;
int val;
{
	(*(arg)).n_properties = val;
}


unsigned ML_XFontStruct_default_char(arg)
XFontStruct *arg;
{
	return((*(arg)).default_char);
}

ML_set_XFontStruct_default_char(val, arg)
XFontStruct *arg;
unsigned val;
{
	(*(arg)).default_char = val;
}


int ML_XFontStruct_all_chars_exist(arg)
XFontStruct *arg;
{
	return((*(arg)).all_chars_exist);
}

ML_set_XFontStruct_all_chars_exist(val, arg)
XFontStruct *arg;
int val;
{
	(*(arg)).all_chars_exist = val;
}


unsigned ML_XFontStruct_max_byte1(arg)
XFontStruct *arg;
{
	return((*(arg)).max_byte1);
}

ML_set_XFontStruct_max_byte1(val, arg)
XFontStruct *arg;
unsigned val;
{
	(*(arg)).max_byte1 = val;
}


unsigned ML_XFontStruct_min_byte1(arg)
XFontStruct *arg;
{
	return((*(arg)).min_byte1);
}

ML_set_XFontStruct_min_byte1(val, arg)
XFontStruct *arg;
unsigned val;
{
	(*(arg)).min_byte1 = val;
}


unsigned ML_XFontStruct_max_char_or_byte2(arg)
XFontStruct *arg;
{
	return((*(arg)).max_char_or_byte2);
}

ML_set_XFontStruct_max_char_or_byte2(val, arg)
XFontStruct *arg;
unsigned val;
{
	(*(arg)).max_char_or_byte2 = val;
}


unsigned ML_XFontStruct_min_char_or_byte2(arg)
XFontStruct *arg;
{
	return((*(arg)).min_char_or_byte2);
}

ML_set_XFontStruct_min_char_or_byte2(val, arg)
XFontStruct *arg;
unsigned val;
{
	(*(arg)).min_char_or_byte2 = val;
}


unsigned ML_XFontStruct_direction(arg)
XFontStruct *arg;
{
	return((*(arg)).direction);
}

ML_set_XFontStruct_direction(val, arg)
XFontStruct *arg;
unsigned val;
{
	(*(arg)).direction = val;
}

#endif
Font ML_XFontStruct_fid(arg)
XFontStruct *arg;
{
	return((*(arg)).fid);
}
#if 0
ML_set_XFontStruct_fid(val, arg)
XFontStruct *arg;
Font val;
{
	(*(arg)).fid = val;
}


XExtData *ML_XFontStruct_ext_data(arg)
XFontStruct *arg;
{
	return((*(arg)).ext_data);
}

ML_set_XFontStruct_ext_data(val, arg)
XFontStruct *arg;
XExtData *val;
{
	(*(arg)).ext_data = val;
}


XTextItem *ML_alloc_XTextItem(void)
{
	return(XTextItem *)malloc(sizeof(XTextItem));
}

void ML_free_XTextItem(arg)
XTextItem *arg;
{
	free(arg);
}

Font ML_XTextItem_font(arg)
XTextItem *arg;
{
	return((*(arg)).font);
}

ML_set_XTextItem_font(val, arg)
XTextItem *arg;
Font val;
{
	(*(arg)).font = val;
}


int ML_XTextItem_delta(arg)
XTextItem *arg;
{
	return((*(arg)).delta);
}

ML_set_XTextItem_delta(val, arg)
XTextItem *arg;
int val;
{
	(*(arg)).delta = val;
}


int ML_XTextItem_nchars(arg)
XTextItem *arg;
{
	return((*(arg)).nchars);
}

ML_set_XTextItem_nchars(val, arg)
XTextItem *arg;
int val;
{
	(*(arg)).nchars = val;
}


char *ML_XTextItem_chars(arg)
XTextItem *arg;
{
	return((*(arg)).chars);
}

ML_set_XTextItem_chars(val, arg)
XTextItem *arg;
char *val;
{
	(*(arg)).chars = val;
}


XChar2b *ML_alloc_XChar2b(void)
{
	return(XChar2b *)malloc(sizeof(XChar2b));
}

void ML_free_XChar2b(arg)
XChar2b *arg;
{
	free(arg);
}

char unsigned ML_XChar2b_byte2(arg)
XChar2b *arg;
{
	return((*(arg)).byte2);
}

ML_set_XChar2b_byte2(val, arg)
XChar2b *arg;
char unsigned val;
{
	(*(arg)).byte2 = val;
}


char unsigned ML_XChar2b_byte1(arg)
XChar2b *arg;
{
	return((*(arg)).byte1);
}

ML_set_XChar2b_byte1(val, arg)
XChar2b *arg;
char unsigned val;
{
	(*(arg)).byte1 = val;
}


XTextItem16 *ML_alloc_XTextItem16(void)
{
	return(XTextItem16 *)malloc(sizeof(XTextItem16));
}

void ML_free_XTextItem16(arg)
XTextItem16 *arg;
{
	free(arg);
}

Font ML_XTextItem16_font(arg)
XTextItem16 *arg;
{
	return((*(arg)).font);
}

ML_set_XTextItem16_font(val, arg)
XTextItem16 *arg;
Font val;
{
	(*(arg)).font = val;
}


int ML_XTextItem16_delta(arg)
XTextItem16 *arg;
{
	return((*(arg)).delta);
}

ML_set_XTextItem16_delta(val, arg)
XTextItem16 *arg;
int val;
{
	(*(arg)).delta = val;
}


int ML_XTextItem16_nchars(arg)
XTextItem16 *arg;
{
	return((*(arg)).nchars);
}

ML_set_XTextItem16_nchars(val, arg)
XTextItem16 *arg;
int val;
{
	(*(arg)).nchars = val;
}


XChar2b *ML_XTextItem16_chars(arg)
XTextItem16 *arg;
{
	return((*(arg)).chars);
}

ML_set_XTextItem16_chars(val, arg)
XTextItem16 *arg;
XChar2b *val;
{
	(*(arg)).chars = val;
}


XEDataObject *ML_alloc_XEDataObject(void)
{
	return(XEDataObject *)malloc(sizeof(XEDataObject));
}

void ML_free_XEDataObject(arg)
XEDataObject *arg;
{
	free(arg);
}

XFontStruct *ML_XEDataObject_font(arg)
XEDataObject *arg;
{
	return((*(arg)).font);
}

ML_set_XEDataObject_font(val, arg)
XEDataObject *arg;
XFontStruct *val;
{
	(*(arg)).font = val;
}


ScreenFormat *ML_XEDataObject_pixmap_format(arg)
XEDataObject *arg;
{
	return((*(arg)).pixmap_format);
}

ML_set_XEDataObject_pixmap_format(val, arg)
XEDataObject *arg;
ScreenFormat *val;
{
	(*(arg)).pixmap_format = val;
}


Screen *ML_XEDataObject_screen(arg)
XEDataObject *arg;
{
	return((*(arg)).screen);
}

ML_set_XEDataObject_screen(val, arg)
XEDataObject *arg;
Screen *val;
{
	(*(arg)).screen = val;
}


Visual *ML_XEDataObject_visual(arg)
XEDataObject *arg;
{
	return((*(arg)).visual);
}

ML_set_XEDataObject_visual(val, arg)
XEDataObject *arg;
Visual *val;
{
	(*(arg)).visual = val;
}


GC *ML_XEDataObject_gc(arg)
XEDataObject *arg;
{
	return(&(*(arg)).gc);
}

ML_set_XEDataObject_gc(val, arg)
XEDataObject *arg;
GC *val;
{
	(*(arg)).gc = *val;
}


Display *ML_XEDataObject_display(arg)
XEDataObject *arg;
{
	return((*(arg)).display);
}

ML_set_XEDataObject_display(val, arg)
XEDataObject *arg;
Display *val;
{
	(*(arg)).display = val;
}

#endif
XFontStruct *ML_XLoadQueryFont(p1, p2)
const char *p2;
Display *p1;
{
  return XLoadQueryFont(p1, p2);
}
#if 0
XFontStruct *ML_XQueryFont(p1, p2)
XID p2;
Display *p1;
{
  return XQueryFont(p1, p2);
}

XTimeCoord *ML_XGetMotionEvents(p1, p2, p3, p4, p5)
int *p5;
Time p4;
Time p3;
Window p2;
Display *p1;
{
  return XGetMotionEvents(p1, p2, p3, p4, p5);
}

XModifierKeymap *ML_XDeleteModifiermapEntry(p1, p2, p3)
int p3;
unsigned int p2;
XModifierKeymap *p1;
{
  return XDeleteModifiermapEntry(p1, p2, p3);
}

XModifierKeymap *ML_XGetModifierMapping(p1)
Display *p1;
{
  return XGetModifierMapping(p1);
}

XModifierKeymap *ML_XInsertModifiermapEntry(p1, p2, p3)
int p3;
unsigned int p2;
XModifierKeymap *p1;
{
  return XInsertModifiermapEntry(p1, p2, p3);
}

XModifierKeymap *ML_XNewModifiermap(p1)
int p1;
{
  return XNewModifiermap(p1);
}
#endif
XImage *ML_XCreateImage(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10)
int p10;
int p9;
unsigned int p8;
unsigned int p7;
char *p6;
int p5;
int p4;
unsigned int p3;
Visual *p2;
Display *p1;
{
  return XCreateImage(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}
#if 0
XImage *ML_XGetImage(p1, p2, p3, p4, p5, p6, p7, p8)
int p8;
unsigned long p7;
unsigned int p6;
unsigned int p5;
int p4;
int p3;
Drawable p2;
Display *p1;
{
  return XGetImage(p1, p2, p3, p4, p5, p6, p7, p8);
}

XImage *ML_XGetSubImage(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11)
int p11;
int p10;
XImage *p9;
int p8;
unsigned long p7;
unsigned int p6;
unsigned int p5;
int p4;
int p3;
Drawable p2;
Display *p1;
{
  return XGetSubImage(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
}
#endif
Display *ML_XOpenDisplay(p1)
const char *p1;
{
  return XOpenDisplay(p1);
}
#if 0
void ML_XrmInitialize()
{
  XrmInitialize();
}
#endif
char *ML_XFetchBytes(p1, p2)
int *p2;
Display *p1;
{
  return XFetchBytes(p1, p2);
}
#if 0
char *ML_XFetchBuffer(p1, p2, p3)
int p3;
int *p2;
Display *p1;
{
  return XFetchBuffer(p1, p2, p3);
}

char *ML_XGetAtomName(p1, p2)
Atom p2;
Display *p1;
{
  return XGetAtomName(p1, p2);
}

char *ML_XGetDefault(p1, p2, p3)
const char *p3;
const char *p2;
Display *p1;
{
  return XGetDefault(p1, p2, p3);
}
#endif
char *ML_XDisplayName(p1)
const char *p1;
{
  return XDisplayName(p1);
}
#if 0
char *ML_XKeysymToString(p1)
KeySym p1;
{
  return XKeysymToString(p1);
}

Atom ML_XInternAtom(p1, p2, p3)
int p3;
const char *p2;
Display *p1;
{
  return XInternAtom(p1, p2, p3);
}

Colormap ML_XCopyColormapAndFree(p1, p2)
Colormap p2;
Display *p1;
{
  return XCopyColormapAndFree(p1, p2);
}

Colormap ML_XCreateColormap(p1, p2, p3, p4)
int p4;
Visual *p3;
Window p2;
Display *p1;
{
  return XCreateColormap(p1, p2, p3, p4);
}

Cursor ML_XCreatePixmapCursor(p1, p2, p3, p4, p5, p6, p7)
unsigned int p7;
unsigned int p6;
XColor *p5;
XColor *p4;
Pixmap p3;
Pixmap p2;
Display *p1;
{
  return XCreatePixmapCursor(p1, p2, p3, p4, p5, p6, p7);
}

Cursor ML_XCreateGlyphCursor(p1, p2, p3, p4, p5, p6, p7)
XColor *p7;
XColor *p6;
unsigned int p5;
unsigned int p4;
Font p3;
Font p2;
Display *p1;
{
  return XCreateGlyphCursor(p1, p2, p3, p4, p5, p6, p7);
}

Cursor ML_XCreateFontCursor(p1, p2)
unsigned int p2;
Display *p1;
{
  return XCreateFontCursor(p1, p2);
}

Font ML_XLoadFont(p1, p2)
const char *p2;
Display *p1;
{
  return XLoadFont(p1, p2);
}
#endif
GC ML_XCreateGC(p1, p2, p3, p4)
XGCValues *p4;
unsigned long p3;
Drawable p2;
Display *p1;
{
  return XCreateGC(p1, p2, p3, p4);
}

GContext ML_XGContextFromGC(p1)
GC p1;
{
  return XGContextFromGC(p1);
}

Pixmap ML_XCreatePixmap(p1, p2, p3, p4, p5)
unsigned int p5;
unsigned int p4;
unsigned int p3;
Drawable p2;
Display *p1;
{
  return XCreatePixmap(p1, p2, p3, p4, p5);
}

Pixmap ML_XCreateBitmapFromData(p1, p2, p3, p4, p5)
unsigned int p5;
unsigned int p4;
const char *p3;
Drawable p2;
Display *p1;
{
  return XCreateBitmapFromData(p1, p2, p3, p4, p5);
}

Pixmap ML_XCreatePixmapFromBitmapData(p1, p2, p3, p4, p5, p6, p7, p8)
unsigned int p8;
unsigned long p7;
unsigned long p6;
unsigned int p5;
unsigned int p4;
char *p3;
Drawable p2;
Display *p1;
{
  return XCreatePixmapFromBitmapData(p1, p2, p3, p4, p5, p6, p7, p8);
}

Window ML_XCreateSimpleWindow(p1, p2, p3, p4, p5, p6, p7, p8, p9)
unsigned long p9;
unsigned long p8;
unsigned int p7;
unsigned int p6;
unsigned int p5;
int p4;
int p3;
Window p2;
Display *p1;
{
  return XCreateSimpleWindow(p1, p2, p3, p4, p5, p6, p7, p8, p9);
}
#if 0
Window ML_XGetSelectionOwner(p1, p2)
Atom p2;
Display *p1;
{
  return XGetSelectionOwner(p1, p2);
}

Window ML_XCreateWindow(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12)
XSetWindowAttributes *p12;
unsigned long p11;
Visual *p10;
unsigned int p9;
int p8;
unsigned int p7;
unsigned int p6;
unsigned int p5;
int p4;
int p3;
Window p2;
Display *p1;
{
  return XCreateWindow(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12);
}

Colormap *ML_XListInstalledColormaps(p1, p2, p3)
int *p3;
Window p2;
Display *p1;
{
  return XListInstalledColormaps(p1, p2, p3);
}

char **ML_XListFonts(p1, p2, p3, p4)
int *p4;
int p3;
const char *p2;
Display *p1;
{
  return XListFonts(p1, p2, p3, p4);
}

char **ML_XListFontsWithInfo(p1, p2, p3, p4, p5)
XFontStruct **p5;
int *p4;
int p3;
const char *p2;
Display *p1;
{
  return XListFontsWithInfo(p1, p2, p3, p4, p5);
}

char **ML_XGetFontPath(p1, p2)
int *p2;
Display *p1;
{
  return XGetFontPath(p1, p2);
}

char **ML_XListExtensions(p1, p2)
int *p2;
Display *p1;
{
  return XListExtensions(p1, p2);
}

Atom *ML_XListProperties(p1, p2, p3)
int *p3;
Window p2;
Display *p1;
{
  return XListProperties(p1, p2, p3);
}

XHostAddress *ML_XListHosts(p1, p2, p3)
int *p3;
int *p2;
Display *p1;
{
  return XListHosts(p1, p2, p3);
}
#endif
KeySym ML_XKeycodeToKeysym(p1, p2, p3)
int p3;
unsigned int p2;
Display *p1;
{
  return XKeycodeToKeysym(p1, p2, p3);
}
#if 0
KeySym ML_XLookupKeysym(p1, p2)
int p2;
XKeyEvent *p1;
{
  return XLookupKeysym(p1, p2);
}

KeySym *ML_XGetKeyboardMapping(p1, p2, p3, p4)
int *p4;
int p3;
unsigned int p2;
Display *p1;
{
  return XGetKeyboardMapping(p1, p2, p3, p4);
}

KeySym ML_XStringToKeysym(p1)
const char *p1;
{
  return XStringToKeysym(p1);
}

long ML_XMaxRequestSize(p1)
Display *p1;
{
  return XMaxRequestSize(p1);
}

char *ML_XResourceManagerString(p1)
Display *p1;
{
  return XResourceManagerString(p1);
}

unsigned long ML_XDisplayMotionBufferSize(p1)
Display *p1;
{
  return XDisplayMotionBufferSize(p1);
}

VisualID ML_XVisualIDFromVisual(p1)
Visual *p1;
{
  return XVisualIDFromVisual(p1);
}

XExtCodes *ML_XInitExtension(p1, p2)
const char *p2;
Display *p1;
{
  return XInitExtension(p1, p2);
}

XExtCodes *ML_XAddExtension(p1)
Display *p1;
{
  return XAddExtension(p1);
}

XExtData *ML_XFindOnExtensionList(p1, p2)
int p2;
XExtData **p1;
{
  return XFindOnExtensionList(p1, p2);
}

XExtData **ML_XEHeadOfExtensionList(p1)
XEDataObject p1;
{
  return XEHeadOfExtensionList(p1);
}

Window ML_XRootWindow(p1, p2)
int p2;
Display *p1;
{
  return XRootWindow(p1, p2);
}
#endif
Window ML_XDefaultRootWindow(p1)
Display *p1;
{
  return XDefaultRootWindow(p1);
}
#if 0
Window ML_XRootWindowOfScreen(p1)
Screen *p1;
{
  return XRootWindowOfScreen(p1);
}
#endif
Visual *ML_XDefaultVisual(p1, p2)
int p2;
Display *p1;
{
  return XDefaultVisual(p1, p2);
}
#if 0
Visual *ML_XDefaultVisualOfScreen(p1)
Screen *p1;
{
  return XDefaultVisualOfScreen(p1);
}
#endif
GC ML_XDefaultGC(p1, p2)
int p2;
Display *p1;
{
  return XDefaultGC(p1, p2);
}
#if 0
GC ML_XDefaultGCOfScreen(p1)
Screen *p1;
{
  return XDefaultGCOfScreen(p1);
}
#endif
unsigned long ML_XBlackPixel(p1, p2)
int p2;
Display *p1;
{
  return XBlackPixel(p1, p2);
}

unsigned long ML_XWhitePixel(p1, p2)
int p2;
Display *p1;
{
  return XWhitePixel(p1, p2);
}
#if 0
unsigned long ML_XAllPlanes()
{
  return XAllPlanes();
}

unsigned long ML_XBlackPixelOfScreen(p1)
Screen *p1;
{
  return XBlackPixelOfScreen(p1);
}

unsigned long ML_XWhitePixelOfScreen(p1)
Screen *p1;
{
  return XWhitePixelOfScreen(p1);
}

unsigned long ML_XNextRequest(p1)
Display *p1;
{
  return XNextRequest(p1);
}

unsigned long ML_XLastKnownRequestProcessed(p1)
Display *p1;
{
  return XLastKnownRequestProcessed(p1);
}

char *ML_XServerVendor(p1)
Display *p1;
{
  return XServerVendor(p1);
}

char *ML_XDisplayString(p1)
Display *p1;
{
  return XDisplayString(p1);
}
#endif
Colormap ML_XDefaultColormap(p1, p2)
int p2;
Display *p1;
{
  return XDefaultColormap(p1, p2);
}
#if 0
Colormap ML_XDefaultColormapOfScreen(p1)
Screen *p1;
{
  return XDefaultColormapOfScreen(p1);
}

Display *ML_XDisplayOfScreen(p1)
Screen *p1;
{
  return XDisplayOfScreen(p1);
}

Screen *ML_XScreenOfDisplay(p1, p2)
int p2;
Display *p1;
{
  return XScreenOfDisplay(p1, p2);
}

Screen *ML_XDefaultScreenOfDisplay(p1)
Display *p1;
{
  return XDefaultScreenOfDisplay(p1);
}

long ML_XEventMaskOfScreen(p1)
Screen *p1;
{
  return XEventMaskOfScreen(p1);
}

int ML_XScreenNumberOfScreen(p1)
Screen *p1;
{
  return XScreenNumberOfScreen(p1);
}

XErrorHandler ML_XSetErrorHandler(p1)
XErrorHandler p1;
{
  return XSetErrorHandler(p1);
}

XIOErrorHandler ML_XSetIOErrorHandler(p1)
XIOErrorHandler p1;
{
  return XSetIOErrorHandler(p1);
}

XPixmapFormatValues *ML_XListPixmapFormats(p1, p2)
int *p2;
Display *p1;
{
  return XListPixmapFormats(p1, p2);
}

int *ML_XListDepths(p1, p2, p3)
int *p3;
int p2;
Display *p1;
{
  return XListDepths(p1, p2, p3);
}

int ML_XReconfigureWMWindow(p1, p2, p3, p4, p5)
XWindowChanges *p5;
unsigned int p4;
int p3;
Window p2;
Display *p1;
{
  return XReconfigureWMWindow(p1, p2, p3, p4, p5);
}

int ML_XGetWMProtocols(p1, p2, p3, p4)
int *p4;
Atom **p3;
Window p2;
Display *p1;
{
  return XGetWMProtocols(p1, p2, p3, p4);
}

int ML_XSetWMProtocols(p1, p2, p3, p4)
int p4;
Atom *p3;
Window p2;
Display *p1;
{
  return XSetWMProtocols(p1, p2, p3, p4);
}

int ML_XIconifyWindow(p1, p2, p3)
int p3;
Window p2;
Display *p1;
{
  return XIconifyWindow(p1, p2, p3);
}

int ML_XWithdrawWindow(p1, p2, p3)
int p3;
Window p2;
Display *p1;
{
  return XWithdrawWindow(p1, p2, p3);
}

int ML_XGetCommand(p1, p2, p3, p4)
int *p4;
char ***p3;
Window p2;
Display *p1;
{
  return XGetCommand(p1, p2, p3, p4);
}

int ML_XGetWMColormapWindows(p1, p2, p3, p4)
int *p4;
Window **p3;
Window p2;
Display *p1;
{
  return XGetWMColormapWindows(p1, p2, p3, p4);
}

int ML_XSetWMColormapWindows(p1, p2, p3, p4)
int p4;
Window *p3;
Window p2;
Display *p1;
{
  return XSetWMColormapWindows(p1, p2, p3, p4);
}

void ML_XFreeStringList(p1)
char **p1;
{
  XFreeStringList(p1);
}
#endif
ML_XSetTransientForHint(p1, p2, p3)
Window p3;
Window p2;
Display *p1;
{
  XSetTransientForHint(p1, p2, p3);
}
#if 0
ML_XActivateScreenSaver(p1)
Display *p1;
{
  XActivateScreenSaver(p1);
}

ML_XAddHost(p1, p2)
XHostAddress *p2;
Display *p1;
{
  XAddHost(p1, p2);
}

ML_XAddHosts(p1, p2, p3)
int p3;
XHostAddress *p2;
Display *p1;
{
  XAddHosts(p1, p2, p3);
}

ML_XAddToExtensionList(p1, p2)
XExtData *p2;
struct _XExtData **p1;
{
  XAddToExtensionList(p1, p2);
}

ML_XAddToSaveSet(p1, p2)
Window p2;
Display *p1;
{
  XAddToSaveSet(p1, p2);
}

int ML_XAllocColor(p1, p2, p3)
XColor *p3;
Colormap p2;
Display *p1;
{
  return XAllocColor(p1, p2, p3);
}
#endif
int ML_XAllocColorCells(p1, p2, p3, p4, p5, p6, p7)
unsigned int p7;
unsigned long *p6;
unsigned int p5;
unsigned long *p4;
int p3;
Colormap p2;
Display *p1;
{
  return XAllocColorCells(p1, p2, p3, p4, p5, p6, p7);
}
#if 0
int ML_XAllocColorPlanes(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11)
unsigned long *p11;
unsigned long *p10;
unsigned long *p9;
int p8;
int p7;
int p6;
int p5;
unsigned long *p4;
int p3;
Colormap p2;
Display *p1;
{
  return XAllocColorPlanes(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
}

int ML_XAllocNamedColor(p1, p2, p3, p4, p5)
XColor *p5;
XColor *p4;
const char *p3;
Colormap p2;
Display *p1;
{
  return XAllocNamedColor(p1, p2, p3, p4, p5);
}

ML_XAllowEvents(p1, p2, p3)
Time p3;
int p2;
Display *p1;
{
  XAllowEvents(p1, p2, p3);
}

ML_XAutoRepeatOff(p1)
Display *p1;
{
  XAutoRepeatOff(p1);
}

ML_XAutoRepeatOn(p1)
Display *p1;
{
  XAutoRepeatOn(p1);
}

ML_XBell(p1, p2)
int p2;
Display *p1;
{
  XBell(p1, p2);
}

int ML_XBitmapBitOrder(p1)
Display *p1;
{
  return XBitmapBitOrder(p1);
}

int ML_XBitmapPad(p1)
Display *p1;
{
  return XBitmapPad(p1);
}

int ML_XBitmapUnit(p1)
Display *p1;
{
  return XBitmapUnit(p1);
}

int ML_XCellsOfScreen(p1)
Screen *p1;
{
  return XCellsOfScreen(p1);
}

ML_XChangeActivePointerGrab(p1, p2, p3, p4)
Time p4;
Cursor p3;
unsigned int p2;
Display *p1;
{
  XChangeActivePointerGrab(p1, p2, p3, p4);
}

ML_XChangeGC(p1, p2, p3, p4)
XGCValues *p4;
unsigned long p3;
GC p2;
Display *p1;
{
  XChangeGC(p1, p2, p3, p4);
}

ML_XChangeKeyboardControl(p1, p2, p3)
XKeyboardControl *p3;
unsigned long p2;
Display *p1;
{
  XChangeKeyboardControl(p1, p2, p3);
}

ML_XChangeKeyboardMapping(p1, p2, p3, p4, p5)
int p5;
KeySym *p4;
int p3;
int p2;
Display *p1;
{
  XChangeKeyboardMapping(p1, p2, p3, p4, p5);
}

ML_XChangePointerControl(p1, p2, p3, p4, p5, p6)
int p6;
int p5;
int p4;
int p3;
int p2;
Display *p1;
{
  XChangePointerControl(p1, p2, p3, p4, p5, p6);
}

ML_XChangeProperty(p1, p2, p3, p4, p5, p6, p7, p8)
int p8;
const unsigned char *p7;
int p6;
int p5;
Atom p4;
Atom p3;
Window p2;
Display *p1;
{
  XChangeProperty(p1, p2, p3, p4, p5, p6, p7, p8);
}

ML_XChangeSaveSet(p1, p2, p3)
int p3;
Window p2;
Display *p1;
{
  XChangeSaveSet(p1, p2, p3);
}
#endif
ML_XChangeWindowAttributes(p1, p2, p3, p4)
XSetWindowAttributes *p4;
unsigned long p3;
Window p2;
Display *p1;
{
  XChangeWindowAttributes(p1, p2, p3, p4);
}
#if 0
int ML_XCheckIfEvent(p1, p2, p3, p4)
char *p4;
int (*p3)(Display *, XEvent *, char *);
XEvent *p2;
Display *p1;
{
  return XCheckIfEvent(p1, p2, p3, p4);
}
#endif
int ML_XCheckMaskEvent(p1, p2, p3)
XEvent *p3;
long p2;
Display *p1;
{
  return XCheckMaskEvent(p1, p2, p3);
}
#if 0
int ML_XCheckTypedEvent(p1, p2, p3)
XEvent *p3;
int p2;
Display *p1;
{
  return XCheckTypedEvent(p1, p2, p3);
}

int ML_XCheckTypedWindowEvent(p1, p2, p3, p4)
XEvent *p4;
int p3;
Window p2;
Display *p1;
{
  return XCheckTypedWindowEvent(p1, p2, p3, p4);
}

int ML_XCheckWindowEvent(p1, p2, p3, p4)
XEvent *p4;
long p3;
Window p2;
Display *p1;
{
  return XCheckWindowEvent(p1, p2, p3, p4);
}

ML_XCirculateSubwindows(p1, p2, p3)
int p3;
Window p2;
Display *p1;
{
  XCirculateSubwindows(p1, p2, p3);
}

ML_XCirculateSubwindowsDown(p1, p2)
Window p2;
Display *p1;
{
  XCirculateSubwindowsDown(p1, p2);
}

ML_XCirculateSubwindowsUp(p1, p2)
Window p2;
Display *p1;
{
  XCirculateSubwindowsUp(p1, p2);
}
#endif
ML_XClearArea(p1, p2, p3, p4, p5, p6, p7)
int p7;
unsigned int p6;
unsigned int p5;
int p4;
int p3;
Window p2;
Display *p1;
{
  XClearArea(p1, p2, p3, p4, p5, p6, p7);
}

ML_XClearWindow(p1, p2)
Window p2;
Display *p1;
{
  XClearWindow(p1, p2);
}

ML_XCloseDisplay(p1)
Display *p1;
{
  XCloseDisplay(p1);
}

ML_XConfigureWindow(p1, p2, p3, p4)
XWindowChanges *p4;
unsigned int p3;
Window p2;
Display *p1;
{
  XConfigureWindow(p1, p2, p3, p4);
}

int ML_XConnectionNumber(p1)
Display *p1;
{
  return XConnectionNumber(p1);
}
#if 0
ML_XConvertSelection(p1, p2, p3, p4, p5, p6)
Time p6;
Window p5;
Atom p4;
Atom p3;
Atom p2;
Display *p1;
{
  XConvertSelection(p1, p2, p3, p4, p5, p6);
}
#endif
ML_XCopyArea(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10)
int p10;
int p9;
unsigned int p8;
unsigned int p7;
int p6;
int p5;
GC p4;
Drawable p3;
Drawable p2;
Display *p1;
{
  XCopyArea(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}
#if 0
ML_XCopyGC(p1, p2, p3, p4)
GC p4;
unsigned long p3;
GC p2;
Display *p1;
{
  XCopyGC(p1, p2, p3, p4);
}

ML_XCopyPlane(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11)
unsigned long p11;
int p10;
int p9;
unsigned int p8;
unsigned int p7;
int p6;
int p5;
GC p4;
Drawable p3;
Drawable p2;
Display *p1;
{
  XCopyPlane(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
}
#endif
int ML_XDefaultDepth(p1, p2)
int p2;
Display *p1;
{
  return XDefaultDepth(p1, p2);
}
#if 0
int ML_XDefaultDepthOfScreen(p1)
Screen *p1;
{
  return XDefaultDepthOfScreen(p1);
}
#endif
int ML_XDefaultScreen(p1)
Display *p1;
{
  return XDefaultScreen(p1);
}
#if 0
ML_XDefineCursor(p1, p2, p3)
Cursor p3;
Window p2;
Display *p1;
{
  XDefineCursor(p1, p2, p3);
}

ML_XDeleteProperty(p1, p2, p3)
Atom p3;
Window p2;
Display *p1;
{
  XDeleteProperty(p1, p2, p3);
}
#endif
ML_XDestroyWindow(p1, p2)
Window p2;
Display *p1;
{
  XDestroyWindow(p1, p2);
}

ML_XDestroySubwindows(p1, p2)
Window p2;
Display *p1;
{
  XDestroySubwindows(p1, p2);
}
#if 0
int ML_XDoesBackingStore(p1)
Screen *p1;
{
  return XDoesBackingStore(p1);
}

int ML_XDoesSaveUnders(p1)
Screen *p1;
{
  return XDoesSaveUnders(p1);
}

ML_XDisableAccessControl(p1)
Display *p1;
{
  XDisableAccessControl(p1);
}

int ML_XDisplayCells(p1, p2)
int p2;
Display *p1;
{
  return XDisplayCells(p1, p2);
}
#endif
int ML_XDisplayHeight(p1, p2)
int p2;
Display *p1;
{
  return XDisplayHeight(p1, p2);
}
#if 0
int ML_XDisplayHeightMM(p1, p2)
int p2;
Display *p1;
{
  return XDisplayHeightMM(p1, p2);
}

ML_XDisplayKeycodes(p1, p2, p3)
int *p3;
int *p2;
Display *p1;
{
  XDisplayKeycodes(p1, p2, p3);
}

int ML_XDisplayPlanes(p1, p2)
int p2;
Display *p1;
{
  return XDisplayPlanes(p1, p2);
}
#endif
int ML_XDisplayWidth(p1, p2)
int p2;
Display *p1;
{
  return XDisplayWidth(p1, p2);
}
#if 0
int ML_XDisplayWidthMM(p1, p2)
int p2;
Display *p1;
{
  return XDisplayWidthMM(p1, p2);
}

ML_XDrawArc(p1, p2, p3, p4, p5, p6, p7, p8, p9)
int p9;
int p8;
unsigned int p7;
unsigned int p6;
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawArc(p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

ML_XDrawArcs(p1, p2, p3, p4, p5)
int p5;
XArc *p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawArcs(p1, p2, p3, p4, p5);
}
#endif
ML_XDrawImageString(p1, p2, p3, p4, p5, p6, p7)
int p7;
const char *p6;
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawImageString(p1, p2, p3, p4, p5, p6, p7);
}
#if 0
ML_XDrawImageString16(p1, p2, p3, p4, p5, p6, p7)
int p7;
const XChar2b *p6;
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawImageString16(p1, p2, p3, p4, p5, p6, p7);
}
#endif
ML_XDrawLine(p1, p2, p3, p4, p5, p6, p7)
int p7;
int p6;
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawLine(p1, p2, p3, p4, p5, p6, p7);
}

ML_XDrawLines(p1, p2, p3, p4, p5, p6)
int p6;
int p5;
XPoint *p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawLines(p1, p2, p3, p4, p5, p6);
}
#if 0
ML_XDrawPoint(p1, p2, p3, p4, p5)
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawPoint(p1, p2, p3, p4, p5);
}

ML_XDrawPoints(p1, p2, p3, p4, p5, p6)
int p6;
int p5;
XPoint *p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawPoints(p1, p2, p3, p4, p5, p6);
}
#endif
ML_XDrawRectangle(p1, p2, p3, p4, p5, p6, p7)
unsigned int p7;
unsigned int p6;
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawRectangle(p1, p2, p3, p4, p5, p6, p7);
}
#if 0
ML_XDrawRectangles(p1, p2, p3, p4, p5)
int p5;
XRectangle *p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawRectangles(p1, p2, p3, p4, p5);
}

ML_XDrawSegments(p1, p2, p3, p4, p5)
int p5;
XSegment *p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawSegments(p1, p2, p3, p4, p5);
}
#endif
ML_XDrawString(p1, p2, p3, p4, p5, p6, p7)
int p7;
const char *p6;
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawString(p1, p2, p3, p4, p5, p6, p7);
}
#if 0
ML_XDrawString16(p1, p2, p3, p4, p5, p6, p7)
int p7;
const XChar2b *p6;
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawString16(p1, p2, p3, p4, p5, p6, p7);
}

ML_XDrawText(p1, p2, p3, p4, p5, p6, p7)
int p7;
XTextItem *p6;
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawText(p1, p2, p3, p4, p5, p6, p7);
}

ML_XDrawText16(p1, p2, p3, p4, p5, p6, p7)
int p7;
XTextItem16 *p6;
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XDrawText16(p1, p2, p3, p4, p5, p6, p7);
}

ML_XEnableAccessControl(p1)
Display *p1;
{
  XEnableAccessControl(p1);
}

int ML_XEventsQueued(p1, p2)
int p2;
Display *p1;
{
  return XEventsQueued(p1, p2);
}

int ML_XFetchName(p1, p2, p3)
char **p3;
Window p2;
Display *p1;
{
  return XFetchName(p1, p2, p3);
}

ML_XFillArc(p1, p2, p3, p4, p5, p6, p7, p8, p9)
int p9;
int p8;
unsigned int p7;
unsigned int p6;
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XFillArc(p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

ML_XFillArcs(p1, p2, p3, p4, p5)
int p5;
XArc *p4;
GC p3;
Drawable p2;
Display *p1;
{
  XFillArcs(p1, p2, p3, p4, p5);
}
#endif
ML_XFillPolygon(p1, p2, p3, p4, p5, p6, p7)
int p7;
int p6;
int p5;
XPoint *p4;
GC p3;
Drawable p2;
Display *p1;
{
  XFillPolygon(p1, p2, p3, p4, p5, p6, p7);
}

ML_XFillRectangle(p1, p2, p3, p4, p5, p6, p7)
unsigned int p7;
unsigned int p6;
int p5;
int p4;
GC p3;
Drawable p2;
Display *p1;
{
  XFillRectangle(p1, p2, p3, p4, p5, p6, p7);
}
#if 0
ML_XFillRectangles(p1, p2, p3, p4, p5)
int p5;
XRectangle *p4;
GC p3;
Drawable p2;
Display *p1;
{
  XFillRectangles(p1, p2, p3, p4, p5);
}

ML_XFlush(p1)
Display *p1;
{
  XFlush(p1);
}

ML_XForceScreenSaver(p1, p2)
int p2;
Display *p1;
{
  XForceScreenSaver(p1, p2);
}
#endif
ML_XFree(p1)
char *p1;
{
  XFree(p1);
}
#if 0
ML_XFreeColormap(p1, p2)
Colormap p2;
Display *p1;
{
  XFreeColormap(p1, p2);
}

ML_XFreeColors(p1, p2, p3, p4, p5)
unsigned long p5;
int p4;
unsigned long *p3;
Colormap p2;
Display *p1;
{
  XFreeColors(p1, p2, p3, p4, p5);
}

ML_XFreeCursor(p1, p2)
Cursor p2;
Display *p1;
{
  XFreeCursor(p1, p2);
}

ML_XFreeExtensionList(p1)
char **p1;
{
  XFreeExtensionList(p1);
}
#endif
ML_XFreeFont(p1, p2)
XFontStruct *p2;
Display *p1;
{
  XFreeFont(p1, p2);
}
#if 0
ML_XFreeFontInfo(p1, p2, p3)
int p3;
XFontStruct *p2;
char **p1;
{
  XFreeFontInfo(p1, p2, p3);
}

ML_XFreeFontNames(p1)
char **p1;
{
  XFreeFontNames(p1);
}

ML_XFreeFontPath(p1)
char **p1;
{
  XFreeFontPath(p1);
}
#endif
ML_XFreeGC(p1, p2)
GC p2;
Display *p1;
{
  XFreeGC(p1, p2);
}
#if 0
ML_XFreeModifiermap(p1)
XModifierKeymap *p1;
{
  XFreeModifiermap(p1);
}
#endif
ML_XFreePixmap(p1, p2)
Pixmap p2;
Display *p1;
{
  XFreePixmap(p1, p2);
}
#if 0
int ML_XGeometry(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13)
int *p13;
int *p12;
int *p11;
int *p10;
int p9;
int p8;
unsigned int p7;
unsigned int p6;
unsigned int p5;
const char *p4;
const char *p3;
int p2;
Display *p1;
{
  return XGeometry(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13);
}

ML_XGetErrorDatabaseText(p1, p2, p3, p4, p5, p6)
int p6;
char *p5;
const char *p4;
const char *p3;
const char *p2;
Display *p1;
{
  XGetErrorDatabaseText(p1, p2, p3, p4, p5, p6);
}

ML_XGetErrorText(p1, p2, p3, p4)
int p4;
char *p3;
int p2;
Display *p1;
{
  XGetErrorText(p1, p2, p3, p4);
}

int ML_XGetFontProperty(p1, p2, p3)
unsigned long *p3;
Atom p2;
XFontStruct *p1;
{
  return XGetFontProperty(p1, p2, p3);
}

int ML_XGetGCValues(p1, p2, p3, p4)
XGCValues *p4;
unsigned long p3;
GC p2;
Display *p1;
{
  return XGetGCValues(p1, p2, p3, p4);
}

int ML_XGetGeometry(p1, p2, p3, p4, p5, p6, p7, p8, p9)
unsigned int *p9;
unsigned int *p8;
unsigned int *p7;
unsigned int *p6;
int *p5;
int *p4;
Window *p3;
Drawable p2;
Display *p1;
{
  return XGetGeometry(p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

int ML_XGetIconName(p1, p2, p3)
char **p3;
Window p2;
Display *p1;
{
  return XGetIconName(p1, p2, p3);
}

ML_XGetInputFocus(p1, p2, p3)
int *p3;
Window *p2;
Display *p1;
{
  XGetInputFocus(p1, p2, p3);
}

ML_XGetKeyboardControl(p1, p2)
XKeyboardState *p2;
Display *p1;
{
  XGetKeyboardControl(p1, p2);
}

ML_XGetPointerControl(p1, p2, p3, p4)
int *p4;
int *p3;
int *p2;
Display *p1;
{
  XGetPointerControl(p1, p2, p3, p4);
}

int ML_XGetPointerMapping(p1, p2, p3)
int p3;
unsigned char *p2;
Display *p1;
{
  return XGetPointerMapping(p1, p2, p3);
}

ML_XGetScreenSaver(p1, p2, p3, p4, p5)
int *p5;
int *p4;
int *p3;
int *p2;
Display *p1;
{
  XGetScreenSaver(p1, p2, p3, p4, p5);
}

int ML_XGetTransientForHint(p1, p2, p3)
Window *p3;
Window p2;
Display *p1;
{
  return XGetTransientForHint(p1, p2, p3);
}

int ML_XGetWindowProperty(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12)
unsigned char **p12;
unsigned long *p11;
unsigned long *p10;
int *p9;
Atom *p8;
Atom p7;
int p6;
long p5;
long p4;
Atom p3;
Window p2;
Display *p1;
{
  return XGetWindowProperty(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12);
}

int ML_XGetWindowAttributes(p1, p2, p3)
XWindowAttributes *p3;
Window p2;
Display *p1;
{
  return XGetWindowAttributes(p1, p2, p3);
}

ML_XGrabButton(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10)
Cursor p10;
Window p9;
int p8;
int p7;
unsigned int p6;
int p5;
Window p4;
unsigned int p3;
unsigned int p2;
Display *p1;
{
  XGrabButton(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}

ML_XGrabKey(p1, p2, p3, p4, p5, p6, p7)
int p7;
int p6;
int p5;
Window p4;
unsigned int p3;
int p2;
Display *p1;
{
  XGrabKey(p1, p2, p3, p4, p5, p6, p7);
}

int ML_XGrabKeyboard(p1, p2, p3, p4, p5, p6)
Time p6;
int p5;
int p4;
int p3;
Window p2;
Display *p1;
{
  return XGrabKeyboard(p1, p2, p3, p4, p5, p6);
}

int ML_XGrabPointer(p1, p2, p3, p4, p5, p6, p7, p8, p9)
Time p9;
Cursor p8;
Window p7;
int p6;
int p5;
unsigned int p4;
int p3;
Window p2;
Display *p1;
{
  return XGrabPointer(p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

ML_XGrabServer(p1)
Display *p1;
{
  XGrabServer(p1);
}

int ML_XHeightMMOfScreen(p1)
Screen *p1;
{
  return XHeightMMOfScreen(p1);
}

int ML_XHeightOfScreen(p1)
Screen *p1;
{
  return XHeightOfScreen(p1);
}

ML_XIfEvent(p1, p2, p3, p4)
char *p4;
int (*p3)(Display *, XEvent *, char *);
XEvent *p2;
Display *p1;
{
  XIfEvent(p1, p2, p3, p4);
}

int ML_XImageByteOrder(p1)
Display *p1;
{
  return XImageByteOrder(p1);
}

ML_XInstallColormap(p1, p2)
Colormap p2;
Display *p1;
{
  XInstallColormap(p1, p2);
}

KeyCode ML_XKeysymToKeycode(p1, p2)
KeySym p2;
Display *p1;
{
  return XKeysymToKeycode(p1, p2);
}

ML_XKillClient(p1, p2)
XID p2;
Display *p1;
{
  XKillClient(p1, p2);
}

int ML_XLookupColor(p1, p2, p3, p4, p5)
XColor *p5;
XColor *p4;
const char *p3;
Colormap p2;
Display *p1;
{
  return XLookupColor(p1, p2, p3, p4, p5);
}

ML_XLowerWindow(p1, p2)
Window p2;
Display *p1;
{
  XLowerWindow(p1, p2);
}
#endif
ML_XMapRaised(p1, p2)
Window p2;
Display *p1;
{
  XMapRaised(p1, p2);
}

ML_XMapSubwindows(p1, p2)
Window p2;
Display *p1;
{
  XMapSubwindows(p1, p2);
}

ML_XMapWindow(p1, p2)
Window p2;
Display *p1;
{
  XMapWindow(p1, p2);
}
#if 0
ML_XMaskEvent(p1, p2, p3)
XEvent *p3;
long p2;
Display *p1;
{
  XMaskEvent(p1, p2, p3);
}

int ML_XMaxCmapsOfScreen(p1)
Screen *p1;
{
  return XMaxCmapsOfScreen(p1);
}

int ML_XMinCmapsOfScreen(p1)
Screen *p1;
{
  return XMinCmapsOfScreen(p1);
}
#endif
ML_XMoveResizeWindow(p1, p2, p3, p4, p5, p6)
unsigned int p6;
unsigned int p5;
int p4;
int p3;
Window p2;
Display *p1;
{
  XMoveResizeWindow(p1, p2, p3, p4, p5, p6);
}

ML_XMoveWindow(p1, p2, p3, p4)
int p4;
int p3;
Window p2;
Display *p1;
{
  XMoveWindow(p1, p2, p3, p4);
}

ML_XNextEvent(p1, p2)
XEvent *p2;
Display *p1;
{
  XNextEvent(p1, p2);
}
#if 0
ML_XNoOp(p1)
Display *p1;
{
  XNoOp(p1);
}

int ML_XParseColor(p1, p2, p3, p4)
XColor *p4;
const char *p3;
Colormap p2;
Display *p1;
{
  return XParseColor(p1, p2, p3, p4);
}

int ML_XParseGeometry(p1, p2, p3, p4, p5)
unsigned int *p5;
unsigned int *p4;
int *p3;
int *p2;
const char *p1;
{
  return XParseGeometry(p1, p2, p3, p4, p5);
}

ML_XPeekEvent(p1, p2)
XEvent *p2;
Display *p1;
{
  XPeekEvent(p1, p2);
}

ML_XPeekIfEvent(p1, p2, p3, p4)
char *p4;
int (*p3)(Display *, XEvent *, char *);
XEvent *p2;
Display *p1;
{
  XPeekIfEvent(p1, p2, p3, p4);
}
#endif
int ML_XPending(p1)
Display *p1;
{
  return XPending(p1);
}
#if 0
int ML_XPlanesOfScreen(p1)
Screen *p1;
{
  return XPlanesOfScreen(p1);
}

int ML_XProtocolRevision(p1)
Display *p1;
{
  return XProtocolRevision(p1);
}

int ML_XProtocolVersion(p1)
Display *p1;
{
  return XProtocolVersion(p1);
}

ML_XPutBackEvent(p1, p2)
XEvent *p2;
Display *p1;
{
  XPutBackEvent(p1, p2);
}
#endif
ML_XPutImage(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10)
unsigned int p10;
unsigned int p9;
int p8;
int p7;
int p6;
int p5;
XImage *p4;
GC p3;
Drawable p2;
Display *p1;
{
  XPutImage(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10);
}
#if 0
int ML_XQLength(p1)
Display *p1;
{
  return XQLength(p1);
}

int ML_XQueryBestCursor(p1, p2, p3, p4, p5, p6)
unsigned int *p6;
unsigned int *p5;
unsigned int p4;
unsigned int p3;
Drawable p2;
Display *p1;
{
  return XQueryBestCursor(p1, p2, p3, p4, p5, p6);
}

int ML_XQueryBestSize(p1, p2, p3, p4, p5, p6, p7)
unsigned int *p7;
unsigned int *p6;
unsigned int p5;
unsigned int p4;
Drawable p3;
int p2;
Display *p1;
{
  return XQueryBestSize(p1, p2, p3, p4, p5, p6, p7);
}

int ML_XQueryBestStipple(p1, p2, p3, p4, p5, p6)
unsigned int *p6;
unsigned int *p5;
unsigned int p4;
unsigned int p3;
Drawable p2;
Display *p1;
{
  return XQueryBestStipple(p1, p2, p3, p4, p5, p6);
}

int ML_XQueryBestTile(p1, p2, p3, p4, p5, p6)
unsigned int *p6;
unsigned int *p5;
unsigned int p4;
unsigned int p3;
Drawable p2;
Display *p1;
{
  return XQueryBestTile(p1, p2, p3, p4, p5, p6);
}

ML_XQueryColor(p1, p2, p3)
XColor *p3;
Colormap p2;
Display *p1;
{
  XQueryColor(p1, p2, p3);
}

ML_XQueryColors(p1, p2, p3, p4)
int p4;
XColor *p3;
Colormap p2;
Display *p1;
{
  XQueryColors(p1, p2, p3, p4);
}

int ML_XQueryExtension(p1, p2, p3, p4, p5)
int *p5;
int *p4;
int *p3;
const char *p2;
Display *p1;
{
  return XQueryExtension(p1, p2, p3, p4, p5);
}

ML_XQueryKeymap(p1, p2)
char p2[32];
Display *p1;
{
  XQueryKeymap(p1, p2);
}

int ML_XQueryPointer(p1, p2, p3, p4, p5, p6, p7, p8, p9)
unsigned int *p9;
int *p8;
int *p7;
int *p6;
int *p5;
Window *p4;
Window *p3;
Window p2;
Display *p1;
{
  return XQueryPointer(p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

ML_XQueryTextExtents(p1, p2, p3, p4, p5, p6, p7, p8)
XCharStruct *p8;
int *p7;
int *p6;
int *p5;
int p4;
const char *p3;
XID p2;
Display *p1;
{
  XQueryTextExtents(p1, p2, p3, p4, p5, p6, p7, p8);
}

ML_XQueryTextExtents16(p1, p2, p3, p4, p5, p6, p7, p8)
XCharStruct *p8;
int *p7;
int *p6;
int *p5;
int p4;
const XChar2b *p3;
XID p2;
Display *p1;
{
  XQueryTextExtents16(p1, p2, p3, p4, p5, p6, p7, p8);
}

int ML_XQueryTree(p1, p2, p3, p4, p5, p6)
unsigned int *p6;
Window **p5;
Window *p4;
Window *p3;
Window p2;
Display *p1;
{
  return XQueryTree(p1, p2, p3, p4, p5, p6);
}
#endif
ML_XRaiseWindow(p1, p2)
Window p2;
Display *p1;
{
  XRaiseWindow(p1, p2);
}
#if 0
int ML_XReadBitmapFile(p1, p2, p3, p4, p5, p6, p7, p8)
int *p8;
int *p7;
Pixmap *p6;
unsigned int *p5;
unsigned int *p4;
const char *p3;
Drawable p2;
Display *p1;
{
  return XReadBitmapFile(p1, p2, p3, p4, p5, p6, p7, p8);
}

ML_XRebindKeysym(p1, p2, p3, p4, p5, p6)
int p6;
const unsigned char *p5;
int p4;
KeySym *p3;
KeySym p2;
Display *p1;
{
  XRebindKeysym(p1, p2, p3, p4, p5, p6);
}

ML_XRecolorCursor(p1, p2, p3, p4)
XColor *p4;
XColor *p3;
Cursor p2;
Display *p1;
{
  XRecolorCursor(p1, p2, p3, p4);
}

ML_XRefreshKeyboardMapping(p1)
XMappingEvent *p1;
{
  XRefreshKeyboardMapping(p1);
}

ML_XRemoveFromSaveSet(p1, p2)
Window p2;
Display *p1;
{
  XRemoveFromSaveSet(p1, p2);
}

ML_XRemoveHost(p1, p2)
XHostAddress *p2;
Display *p1;
{
  XRemoveHost(p1, p2);
}

ML_XRemoveHosts(p1, p2, p3)
int p3;
XHostAddress *p2;
Display *p1;
{
  XRemoveHosts(p1, p2, p3);
}
#endif
ML_XReparentWindow(p1, p2, p3, p4, p5)
int p5;
int p4;
Window p3;
Window p2;
Display *p1;
{
  XReparentWindow(p1, p2, p3, p4, p5);
}
#if 0
ML_XResetScreenSaver(p1)
Display *p1;
{
  XResetScreenSaver(p1);
}
#endif
ML_XResizeWindow(p1, p2, p3, p4)
unsigned int p4;
unsigned int p3;
Window p2;
Display *p1;
{
  XResizeWindow(p1, p2, p3, p4);
}
#if 0
ML_XRestackWindows(p1, p2, p3)
int p3;
Window *p2;
Display *p1;
{
  XRestackWindows(p1, p2, p3);
}

ML_XRotateBuffers(p1, p2)
int p2;
Display *p1;
{
  XRotateBuffers(p1, p2);
}

ML_XRotateWindowProperties(p1, p2, p3, p4, p5)
int p5;
int p4;
Atom *p3;
Window p2;
Display *p1;
{
  XRotateWindowProperties(p1, p2, p3, p4, p5);
}

int ML_XScreenCount(p1)
Display *p1;
{
  return XScreenCount(p1);
}
#endif
ML_XSelectInput(p1, p2, p3)
long p3;
Window p2;
Display *p1;
{
  XSelectInput(p1, p2, p3);
}
#if 0
int ML_XSendEvent(p1, p2, p3, p4, p5)
XEvent *p5;
long p4;
int p3;
Window p2;
Display *p1;
{
  return XSendEvent(p1, p2, p3, p4, p5);
}

ML_XSetAccessControl(p1, p2)
int p2;
Display *p1;
{
  XSetAccessControl(p1, p2);
}

ML_XSetArcMode(p1, p2, p3)
int p3;
GC p2;
Display *p1;
{
  XSetArcMode(p1, p2, p3);
}
#endif
ML_XSetBackground(p1, p2, p3)
unsigned long p3;
GC p2;
Display *p1;
{
  XSetBackground(p1, p2, p3);
}
#if 0
ML_XSetClipMask(p1, p2, p3)
Pixmap p3;
GC p2;
Display *p1;
{
  XSetClipMask(p1, p2, p3);
}

ML_XSetClipOrigin(p1, p2, p3, p4)
int p4;
int p3;
GC p2;
Display *p1;
{
  XSetClipOrigin(p1, p2, p3, p4);
}

ML_XSetClipRectangles(p1, p2, p3, p4, p5, p6, p7)
int p7;
int p6;
XRectangle *p5;
int p4;
int p3;
GC p2;
Display *p1;
{
  XSetClipRectangles(p1, p2, p3, p4, p5, p6, p7);
}

ML_XSetCloseDownMode(p1, p2)
int p2;
Display *p1;
{
  XSetCloseDownMode(p1, p2);
}

ML_XSetCommand(p1, p2, p3, p4)
int p4;
char **p3;
Window p2;
Display *p1;
{
  XSetCommand(p1, p2, p3, p4);
}

ML_XSetDashes(p1, p2, p3, p4, p5)
int p5;
const char *p4;
int p3;
GC p2;
Display *p1;
{
  XSetDashes(p1, p2, p3, p4, p5);
}

ML_XSetFillRule(p1, p2, p3)
int p3;
GC p2;
Display *p1;
{
  XSetFillRule(p1, p2, p3);
}
#endif
ML_XSetFillStyle(p1, p2, p3)
int p3;
GC p2;
Display *p1;
{
  XSetFillStyle(p1, p2, p3);
}
#if 0
ML_XSetFont(p1, p2, p3)
Font p3;
GC p2;
Display *p1;
{
  XSetFont(p1, p2, p3);
}

ML_XSetFontPath(p1, p2, p3)
int p3;
char **p2;
Display *p1;
{
  XSetFontPath(p1, p2, p3);
}
#endif
ML_XSetForeground(p1, p2, p3)
unsigned long p3;
GC p2;
Display *p1;
{
  XSetForeground(p1, p2, p3);
}
#if 0
ML_XSetFunction(p1, p2, p3)
int p3;
GC p2;
Display *p1;
{
  XSetFunction(p1, p2, p3);
}

ML_XSetGraphicsExposures(p1, p2, p3)
int p3;
GC p2;
Display *p1;
{
  XSetGraphicsExposures(p1, p2, p3);
}
#endif
ML_XSetIconName(p1, p2, p3)
const char *p3;
Window p2;
Display *p1;
{
  XSetIconName(p1, p2, p3);
}
#if 0
ML_XSetInputFocus(p1, p2, p3, p4)
Time p4;
int p3;
Window p2;
Display *p1;
{
  XSetInputFocus(p1, p2, p3, p4);
}

ML_XSetLineAttributes(p1, p2, p3, p4, p5, p6)
int p6;
int p5;
int p4;
unsigned int p3;
GC p2;
Display *p1;
{
  XSetLineAttributes(p1, p2, p3, p4, p5, p6);
}

int ML_XSetModifierMapping(p1, p2)
XModifierKeymap *p2;
Display *p1;
{
  return XSetModifierMapping(p1, p2);
}

ML_XSetPlaneMask(p1, p2, p3)
unsigned long p3;
GC p2;
Display *p1;
{
  XSetPlaneMask(p1, p2, p3);
}

int ML_XSetPointerMapping(p1, p2, p3)
int p3;
const unsigned char *p2;
Display *p1;
{
  return XSetPointerMapping(p1, p2, p3);
}

ML_XSetScreenSaver(p1, p2, p3, p4, p5)
int p5;
int p4;
int p3;
int p2;
Display *p1;
{
  XSetScreenSaver(p1, p2, p3, p4, p5);
}
#endif
ML_XSetSelectionOwner(p1, p2, p3, p4)
Time p4;
Window p3;
Atom p2;
Display *p1;
{
  XSetSelectionOwner(p1, p2, p3, p4);
}
#if 0
ML_XSetState(p1, p2, p3, p4, p5, p6)
unsigned long p6;
int p5;
unsigned long p4;
unsigned long p3;
GC p2;
Display *p1;
{
  XSetState(p1, p2, p3, p4, p5, p6);
}
#endif
ML_XSetStipple(p1, p2, p3)
Pixmap p3;
GC p2;
Display *p1;
{
  XSetStipple(p1, p2, p3);
}
#if 0
ML_XSetSubwindowMode(p1, p2, p3)
int p3;
GC p2;
Display *p1;
{
  XSetSubwindowMode(p1, p2, p3);
}

ML_XSetTSOrigin(p1, p2, p3, p4)
int p4;
int p3;
GC p2;
Display *p1;
{
  XSetTSOrigin(p1, p2, p3, p4);
}

ML_XSetTile(p1, p2, p3)
Pixmap p3;
GC p2;
Display *p1;
{
  XSetTile(p1, p2, p3);
}

ML_XSetWindowBackground(p1, p2, p3)
unsigned long p3;
Window p2;
Display *p1;
{
  XSetWindowBackground(p1, p2, p3);
}
#endif
ML_XSetWindowBackgroundPixmap(p1, p2, p3)
Pixmap p3;
Window p2;
Display *p1;
{
  XSetWindowBackgroundPixmap(p1, p2, p3);
}
#if 0
ML_XSetWindowBorder(p1, p2, p3)
unsigned long p3;
Window p2;
Display *p1;
{
  XSetWindowBorder(p1, p2, p3);
}

ML_XSetWindowBorderPixmap(p1, p2, p3)
Pixmap p3;
Window p2;
Display *p1;
{
  XSetWindowBorderPixmap(p1, p2, p3);
}

ML_XSetWindowBorderWidth(p1, p2, p3)
unsigned int p3;
Window p2;
Display *p1;
{
  XSetWindowBorderWidth(p1, p2, p3);
}

ML_XSetWindowColormap(p1, p2, p3)
Colormap p3;
Window p2;
Display *p1;
{
  XSetWindowColormap(p1, p2, p3);
}

ML_XStoreBuffer(p1, p2, p3, p4)
int p4;
int p3;
const char *p2;
Display *p1;
{
  XStoreBuffer(p1, p2, p3, p4);
}
#endif
ML_XStoreBytes(p1, p2, p3)
int p3;
const char *p2;
Display *p1;
{
  XStoreBytes(p1, p2, p3);
}

ML_XStoreColor(p1, p2, p3)
XColor *p3;
Colormap p2;
Display *p1;
{
  XStoreColor(p1, p2, p3);
}
#if 0
ML_XStoreColors(p1, p2, p3, p4)
int p4;
XColor *p3;
Colormap p2;
Display *p1;
{
  XStoreColors(p1, p2, p3, p4);
}
#endif
ML_XStoreName(p1, p2, p3)
const char *p3;
Window p2;
Display *p1;
{
  XStoreName(p1, p2, p3);
}
#if 0
ML_XStoreNamedColor(p1, p2, p3, p4, p5)
int p5;
unsigned long p4;
const char *p3;
Colormap p2;
Display *p1;
{
  XStoreNamedColor(p1, p2, p3, p4, p5);
}

ML_XSync(p1, p2)
int p2;
Display *p1;
{
  XSync(p1, p2);
}

ML_XTextExtents(p1, p2, p3, p4, p5, p6, p7)
XCharStruct *p7;
int *p6;
int *p5;
int *p4;
int p3;
const char *p2;
XFontStruct *p1;
{
  XTextExtents(p1, p2, p3, p4, p5, p6, p7);
}

ML_XTextExtents16(p1, p2, p3, p4, p5, p6, p7)
XCharStruct *p7;
int *p6;
int *p5;
int *p4;
int p3;
const XChar2b *p2;
XFontStruct *p1;
{
  XTextExtents16(p1, p2, p3, p4, p5, p6, p7);
}
#endif
int ML_XTextWidth(p1, p2, p3)
int p3;
const char *p2;
XFontStruct *p1;
{
  return XTextWidth(p1, p2, p3);
}
#if 0
int ML_XTextWidth16(p1, p2, p3)
int p3;
const XChar2b *p2;
XFontStruct *p1;
{
  return XTextWidth16(p1, p2, p3);
}

int ML_XTranslateCoordinates(p1, p2, p3, p4, p5, p6, p7, p8)
Window *p8;
int *p7;
int *p6;
int p5;
int p4;
Window p3;
Window p2;
Display *p1;
{
  return XTranslateCoordinates(p1, p2, p3, p4, p5, p6, p7, p8);
}

ML_XUndefineCursor(p1, p2)
Window p2;
Display *p1;
{
  XUndefineCursor(p1, p2);
}

ML_XUngrabButton(p1, p2, p3, p4)
Window p4;
unsigned int p3;
unsigned int p2;
Display *p1;
{
  XUngrabButton(p1, p2, p3, p4);
}

ML_XUngrabKey(p1, p2, p3, p4)
Window p4;
unsigned int p3;
int p2;
Display *p1;
{
  XUngrabKey(p1, p2, p3, p4);
}

ML_XUngrabKeyboard(p1, p2)
Time p2;
Display *p1;
{
  XUngrabKeyboard(p1, p2);
}

ML_XUngrabPointer(p1, p2)
Time p2;
Display *p1;
{
  XUngrabPointer(p1, p2);
}

ML_XUngrabServer(p1)
Display *p1;
{
  XUngrabServer(p1);
}

ML_XUninstallColormap(p1, p2)
Colormap p2;
Display *p1;
{
  XUninstallColormap(p1, p2);
}

ML_XUnloadFont(p1, p2)
Font p2;
Display *p1;
{
  XUnloadFont(p1, p2);
}

ML_XUnmapSubwindows(p1, p2)
Window p2;
Display *p1;
{
  XUnmapSubwindows(p1, p2);
}
#endif
ML_XUnmapWindow(p1, p2)
Window p2;
Display *p1;
{
  XUnmapWindow(p1, p2);
}
#if 0
int ML_XVendorRelease(p1)
Display *p1;
{
  return XVendorRelease(p1);
}

ML_XWarpPointer(p1, p2, p3, p4, p5, p6, p7, p8, p9)
int p9;
int p8;
unsigned int p7;
unsigned int p6;
int p5;
int p4;
Window p3;
Window p2;
Display *p1;
{
  XWarpPointer(p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

int ML_XWidthMMOfScreen(p1)
Screen *p1;
{
  return XWidthMMOfScreen(p1);
}

int ML_XWidthOfScreen(p1)
Screen *p1;
{
  return XWidthOfScreen(p1);
}

ML_XWindowEvent(p1, p2, p3, p4)
XEvent *p4;
long p3;
Window p2;
Display *p1;
{
  XWindowEvent(p1, p2, p3, p4);
}

int ML_XWriteBitmapFile(p1, p2, p3, p4, p5, p6, p7)
int p7;
int p6;
unsigned int p5;
unsigned int p4;
Pixmap p3;
const char *p2;
Display *p1;
{
  return XWriteBitmapFile(p1, p2, p3, p4, p5, p6, p7);
}
#endif
XSizeHints *ML_alloc_XSizeHints(void)
{
	return(XSizeHints *)malloc(sizeof(XSizeHints));
}
#if 0
void ML_free_XSizeHints(arg)
XSizeHints *arg;
{
	free(arg);
}

int ML_XSizeHints_win_gravity(arg)
XSizeHints *arg;
{
	return((*(arg)).win_gravity);
}

ML_set_XSizeHints_win_gravity(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).win_gravity = val;
}


int ML_XSizeHints_base_height(arg)
XSizeHints *arg;
{
	return((*(arg)).base_height);
}

ML_set_XSizeHints_base_height(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).base_height = val;
}


int ML_XSizeHints_base_width(arg)
XSizeHints *arg;
{
	return((*(arg)).base_width);
}

ML_set_XSizeHints_base_width(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).base_width = val;
}


int ML_XSizeHints_max_aspect_y(arg)
XSizeHints *arg;
{
	return(((*(arg)).max_aspect).y);
}

ML_set_XSizeHints_max_aspect_y(val, arg)
XSizeHints *arg;
int val;
{
	((*(arg)).max_aspect).y = val;
}


int ML_XSizeHints_max_aspect_x(arg)
XSizeHints *arg;
{
	return(((*(arg)).max_aspect).x);
}

ML_set_XSizeHints_max_aspect_x(val, arg)
XSizeHints *arg;
int val;
{
	((*(arg)).max_aspect).x = val;
}


int ML_XSizeHints_min_aspect_y(arg)
XSizeHints *arg;
{
	return(((*(arg)).min_aspect).y);
}

ML_set_XSizeHints_min_aspect_y(val, arg)
XSizeHints *arg;
int val;
{
	((*(arg)).min_aspect).y = val;
}


int ML_XSizeHints_min_aspect_x(arg)
XSizeHints *arg;
{
	return(((*(arg)).min_aspect).x);
}

ML_set_XSizeHints_min_aspect_x(val, arg)
XSizeHints *arg;
int val;
{
	((*(arg)).min_aspect).x = val;
}


int ML_XSizeHints_height_inc(arg)
XSizeHints *arg;
{
	return((*(arg)).height_inc);
}

ML_set_XSizeHints_height_inc(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).height_inc = val;
}


int ML_XSizeHints_width_inc(arg)
XSizeHints *arg;
{
	return((*(arg)).width_inc);
}

ML_set_XSizeHints_width_inc(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).width_inc = val;
}


int ML_XSizeHints_max_height(arg)
XSizeHints *arg;
{
	return((*(arg)).max_height);
}

ML_set_XSizeHints_max_height(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).max_height = val;
}


int ML_XSizeHints_max_width(arg)
XSizeHints *arg;
{
	return((*(arg)).max_width);
}

ML_set_XSizeHints_max_width(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).max_width = val;
}


int ML_XSizeHints_min_height(arg)
XSizeHints *arg;
{
	return((*(arg)).min_height);
}

ML_set_XSizeHints_min_height(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).min_height = val;
}


int ML_XSizeHints_min_width(arg)
XSizeHints *arg;
{
	return((*(arg)).min_width);
}

ML_set_XSizeHints_min_width(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).min_width = val;
}


int ML_XSizeHints_height(arg)
XSizeHints *arg;
{
	return((*(arg)).height);
}

ML_set_XSizeHints_height(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).height = val;
}


int ML_XSizeHints_width(arg)
XSizeHints *arg;
{
	return((*(arg)).width);
}

ML_set_XSizeHints_width(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).width = val;
}


int ML_XSizeHints_y(arg)
XSizeHints *arg;
{
	return((*(arg)).y);
}
#endif
ML_set_XSizeHints_y(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).y = val;
}

#if 0
int ML_XSizeHints_x(arg)
XSizeHints *arg;
{
	return((*(arg)).x);
}
#endif
ML_set_XSizeHints_x(val, arg)
XSizeHints *arg;
int val;
{
	(*(arg)).x = val;
}

#if 0
long ML_XSizeHints_flags(arg)
XSizeHints *arg;
{
	return((*(arg)).flags);
}
#endif
ML_set_XSizeHints_flags(val, arg)
XSizeHints *arg;
long val;
{
	(*(arg)).flags = val;
}

XWMHints *ML_alloc_XWMHints(void)
{
	return(XWMHints *)malloc(sizeof(XWMHints));
}

#if 0
void ML_free_XWMHints(arg)
XWMHints *arg;
{
	free(arg);
}

XID ML_XWMHints_window_group(arg)
XWMHints *arg;
{
	return((*(arg)).window_group);
}

ML_set_XWMHints_window_group(val, arg)
XWMHints *arg;
XID val;
{
	(*(arg)).window_group = val;
}


Pixmap ML_XWMHints_icon_mask(arg)
XWMHints *arg;
{
	return((*(arg)).icon_mask);
}

ML_set_XWMHints_icon_mask(val, arg)
XWMHints *arg;
Pixmap val;
{
	(*(arg)).icon_mask = val;
}


int ML_XWMHints_icon_y(arg)
XWMHints *arg;
{
	return((*(arg)).icon_y);
}

ML_set_XWMHints_icon_y(val, arg)
XWMHints *arg;
int val;
{
	(*(arg)).icon_y = val;
}


int ML_XWMHints_icon_x(arg)
XWMHints *arg;
{
	return((*(arg)).icon_x);
}

ML_set_XWMHints_icon_x(val, arg)
XWMHints *arg;
int val;
{
	(*(arg)).icon_x = val;
}


Window ML_XWMHints_icon_window(arg)
XWMHints *arg;
{
	return((*(arg)).icon_window);
}

ML_set_XWMHints_icon_window(val, arg)
XWMHints *arg;
Window val;
{
	(*(arg)).icon_window = val;
}


Pixmap ML_XWMHints_icon_pixmap(arg)
XWMHints *arg;
{
	return((*(arg)).icon_pixmap);
}

ML_set_XWMHints_icon_pixmap(val, arg)
XWMHints *arg;
Pixmap val;
{
	(*(arg)).icon_pixmap = val;
}


int ML_XWMHints_initial_state(arg)
XWMHints *arg;
{
	return((*(arg)).initial_state);
}

ML_set_XWMHints_initial_state(val, arg)
XWMHints *arg;
int val;
{
	(*(arg)).initial_state = val;
}


int ML_XWMHints_input(arg)
XWMHints *arg;
{
	return((*(arg)).input);
}
#endif
ML_set_XWMHints_input(val, arg)
XWMHints *arg;
int val;
{
	(*(arg)).input = val;
}
#if 0


long ML_XWMHints_flags(arg)
XWMHints *arg;
{
	return((*(arg)).flags);
}
#endif
ML_set_XWMHints_flags(val, arg)
XWMHints *arg;
long val;
{
	(*(arg)).flags = val;
}
#if 0

XTextProperty *ML_alloc_XTextProperty(void)
{
	return(XTextProperty *)malloc(sizeof(XTextProperty));
}

void ML_free_XTextProperty(arg)
XTextProperty *arg;
{
	free(arg);
}

long unsigned ML_XTextProperty_nitems(arg)
XTextProperty *arg;
{
	return((*(arg)).nitems);
}

ML_set_XTextProperty_nitems(val, arg)
XTextProperty *arg;
long unsigned val;
{
	(*(arg)).nitems = val;
}


int ML_XTextProperty_format(arg)
XTextProperty *arg;
{
	return((*(arg)).format);
}

ML_set_XTextProperty_format(val, arg)
XTextProperty *arg;
int val;
{
	(*(arg)).format = val;
}


Atom ML_XTextProperty_encoding(arg)
XTextProperty *arg;
{
	return((*(arg)).encoding);
}

ML_set_XTextProperty_encoding(val, arg)
XTextProperty *arg;
Atom val;
{
	(*(arg)).encoding = val;
}


char unsigned ML_XTextProperty_value(arg)
XTextProperty *arg;
{
	return(*((*(arg)).value));
}

ML_set_XTextProperty_value(val, arg)
XTextProperty *arg;
char unsigned val;
{
	*((*(arg)).value) = val;
}


XIconSize *ML_alloc_XIconSize(void)
{
	return(XIconSize *)malloc(sizeof(XIconSize));
}

void ML_free_XIconSize(arg)
XIconSize *arg;
{
	free(arg);
}

int ML_XIconSize_height_inc(arg)
XIconSize *arg;
{
	return((*(arg)).height_inc);
}

ML_set_XIconSize_height_inc(val, arg)
XIconSize *arg;
int val;
{
	(*(arg)).height_inc = val;
}


int ML_XIconSize_width_inc(arg)
XIconSize *arg;
{
	return((*(arg)).width_inc);
}

ML_set_XIconSize_width_inc(val, arg)
XIconSize *arg;
int val;
{
	(*(arg)).width_inc = val;
}


int ML_XIconSize_max_height(arg)
XIconSize *arg;
{
	return((*(arg)).max_height);
}

ML_set_XIconSize_max_height(val, arg)
XIconSize *arg;
int val;
{
	(*(arg)).max_height = val;
}


int ML_XIconSize_max_width(arg)
XIconSize *arg;
{
	return((*(arg)).max_width);
}

ML_set_XIconSize_max_width(val, arg)
XIconSize *arg;
int val;
{
	(*(arg)).max_width = val;
}


int ML_XIconSize_min_height(arg)
XIconSize *arg;
{
	return((*(arg)).min_height);
}

ML_set_XIconSize_min_height(val, arg)
XIconSize *arg;
int val;
{
	(*(arg)).min_height = val;
}


int ML_XIconSize_min_width(arg)
XIconSize *arg;
{
	return((*(arg)).min_width);
}

ML_set_XIconSize_min_width(val, arg)
XIconSize *arg;
int val;
{
	(*(arg)).min_width = val;
}


XClassHint *ML_alloc_XClassHint(void)
{
	return(XClassHint *)malloc(sizeof(XClassHint));
}

void ML_free_XClassHint(arg)
XClassHint *arg;
{
	free(arg);
}

char *ML_XClassHint_res_class(arg)
XClassHint *arg;
{
	return((*(arg)).res_class);
}

ML_set_XClassHint_res_class(val, arg)
XClassHint *arg;
char *val;
{
	(*(arg)).res_class = val;
}


char *ML_XClassHint_res_name(arg)
XClassHint *arg;
{
	return((*(arg)).res_name);
}

ML_set_XClassHint_res_name(val, arg)
XClassHint *arg;
char *val;
{
	(*(arg)).res_name = val;
}


XComposeStatus *ML_alloc_XComposeStatus(void)
{
	return(XComposeStatus *)malloc(sizeof(XComposeStatus));
}

void ML_free_XComposeStatus(arg)
XComposeStatus *arg;
{
	free(arg);
}

int ML_XComposeStatus_chars_matched(arg)
XComposeStatus *arg;
{
	return((*(arg)).chars_matched);
}

ML_set_XComposeStatus_chars_matched(val, arg)
XComposeStatus *arg;
int val;
{
	(*(arg)).chars_matched = val;
}


char *ML_XComposeStatus_compose_ptr(arg)
XComposeStatus *arg;
{
	return((*(arg)).compose_ptr);
}

ML_set_XComposeStatus_compose_ptr(val, arg)
XComposeStatus *arg;
char *val;
{
	(*(arg)).compose_ptr = val;
}


struct _XRegion *ML_Region(arg)
Region arg;
{
	return(arg);
}

ML_set_Region(val, arg)
Region arg;
struct _XRegion *val;
{
	arg = val;
}


XVisualInfo *ML_alloc_XVisualInfo(void)
{
	return(XVisualInfo *)malloc(sizeof(XVisualInfo));
}

void ML_free_XVisualInfo(arg)
XVisualInfo *arg;
{
	free(arg);
}

int ML_XVisualInfo_bits_per_rgb(arg)
XVisualInfo *arg;
{
	return((*(arg)).bits_per_rgb);
}

ML_set_XVisualInfo_bits_per_rgb(val, arg)
XVisualInfo *arg;
int val;
{
	(*(arg)).bits_per_rgb = val;
}


int ML_XVisualInfo_colormap_size(arg)
XVisualInfo *arg;
{
	return((*(arg)).colormap_size);
}

ML_set_XVisualInfo_colormap_size(val, arg)
XVisualInfo *arg;
int val;
{
	(*(arg)).colormap_size = val;
}


long unsigned ML_XVisualInfo_blue_mask(arg)
XVisualInfo *arg;
{
	return((*(arg)).blue_mask);
}

ML_set_XVisualInfo_blue_mask(val, arg)
XVisualInfo *arg;
long unsigned val;
{
	(*(arg)).blue_mask = val;
}


long unsigned ML_XVisualInfo_green_mask(arg)
XVisualInfo *arg;
{
	return((*(arg)).green_mask);
}

ML_set_XVisualInfo_green_mask(val, arg)
XVisualInfo *arg;
long unsigned val;
{
	(*(arg)).green_mask = val;
}


long unsigned ML_XVisualInfo_red_mask(arg)
XVisualInfo *arg;
{
	return((*(arg)).red_mask);
}

ML_set_XVisualInfo_red_mask(val, arg)
XVisualInfo *arg;
long unsigned val;
{
	(*(arg)).red_mask = val;
}


int ML_XVisualInfo_class(arg)
XVisualInfo *arg;
{
	return((*(arg)).class);
}

ML_set_XVisualInfo_class(val, arg)
XVisualInfo *arg;
int val;
{
	(*(arg)).class = val;
}


int ML_XVisualInfo_depth(arg)
XVisualInfo *arg;
{
	return((*(arg)).depth);
}

ML_set_XVisualInfo_depth(val, arg)
XVisualInfo *arg;
int val;
{
	(*(arg)).depth = val;
}


int ML_XVisualInfo_screen(arg)
XVisualInfo *arg;
{
	return((*(arg)).screen);
}

ML_set_XVisualInfo_screen(val, arg)
XVisualInfo *arg;
int val;
{
	(*(arg)).screen = val;
}


VisualID ML_XVisualInfo_visualid(arg)
XVisualInfo *arg;
{
	return((*(arg)).visualid);
}

ML_set_XVisualInfo_visualid(val, arg)
XVisualInfo *arg;
VisualID val;
{
	(*(arg)).visualid = val;
}


Visual *ML_XVisualInfo_visual(arg)
XVisualInfo *arg;
{
	return((*(arg)).visual);
}

ML_set_XVisualInfo_visual(val, arg)
XVisualInfo *arg;
Visual *val;
{
	(*(arg)).visual = val;
}


XStandardColormap *ML_alloc_XStandardColormap(void)
{
	return(XStandardColormap *)malloc(sizeof(XStandardColormap));
}

void ML_free_XStandardColormap(arg)
XStandardColormap *arg;
{
	free(arg);
}

XID ML_XStandardColormap_killid(arg)
XStandardColormap *arg;
{
	return((*(arg)).killid);
}

ML_set_XStandardColormap_killid(val, arg)
XStandardColormap *arg;
XID val;
{
	(*(arg)).killid = val;
}


VisualID ML_XStandardColormap_visualid(arg)
XStandardColormap *arg;
{
	return((*(arg)).visualid);
}

ML_set_XStandardColormap_visualid(val, arg)
XStandardColormap *arg;
VisualID val;
{
	(*(arg)).visualid = val;
}


long unsigned ML_XStandardColormap_base_pixel(arg)
XStandardColormap *arg;
{
	return((*(arg)).base_pixel);
}

ML_set_XStandardColormap_base_pixel(val, arg)
XStandardColormap *arg;
long unsigned val;
{
	(*(arg)).base_pixel = val;
}


long unsigned ML_XStandardColormap_blue_mult(arg)
XStandardColormap *arg;
{
	return((*(arg)).blue_mult);
}

ML_set_XStandardColormap_blue_mult(val, arg)
XStandardColormap *arg;
long unsigned val;
{
	(*(arg)).blue_mult = val;
}


long unsigned ML_XStandardColormap_blue_max(arg)
XStandardColormap *arg;
{
	return((*(arg)).blue_max);
}

ML_set_XStandardColormap_blue_max(val, arg)
XStandardColormap *arg;
long unsigned val;
{
	(*(arg)).blue_max = val;
}


long unsigned ML_XStandardColormap_green_mult(arg)
XStandardColormap *arg;
{
	return((*(arg)).green_mult);
}

ML_set_XStandardColormap_green_mult(val, arg)
XStandardColormap *arg;
long unsigned val;
{
	(*(arg)).green_mult = val;
}


long unsigned ML_XStandardColormap_green_max(arg)
XStandardColormap *arg;
{
	return((*(arg)).green_max);
}

ML_set_XStandardColormap_green_max(val, arg)
XStandardColormap *arg;
long unsigned val;
{
	(*(arg)).green_max = val;
}


long unsigned ML_XStandardColormap_red_mult(arg)
XStandardColormap *arg;
{
	return((*(arg)).red_mult);
}

ML_set_XStandardColormap_red_mult(val, arg)
XStandardColormap *arg;
long unsigned val;
{
	(*(arg)).red_mult = val;
}


long unsigned ML_XStandardColormap_red_max(arg)
XStandardColormap *arg;
{
	return((*(arg)).red_max);
}

ML_set_XStandardColormap_red_max(val, arg)
XStandardColormap *arg;
long unsigned val;
{
	(*(arg)).red_max = val;
}


Colormap ML_XStandardColormap_colormap(arg)
XStandardColormap *arg;
{
	return((*(arg)).colormap);
}

ML_set_XStandardColormap_colormap(val, arg)
XStandardColormap *arg;
Colormap val;
{
	(*(arg)).colormap = val;
}


int ML_XSaveContext(p1, p2, p3, p4)
const char *p4;
XContext p3;
Window p2;
Display *p1;
{
  return XSaveContext(p1, p2, p3, p4);
}

int ML_XFindContext(p1, p2, p3, p4)
caddr_t *p4;
XContext p3;
Window p2;
Display *p1;
{
  return XFindContext(p1, p2, p3, p4);
}

int ML_XDeleteContext(p1, p2, p3)
XContext p3;
Window p2;
Display *p1;
{
  return XDeleteContext(p1, p2, p3);
}

XWMHints *ML_XGetWMHints(p1, p2)
Window p2;
Display *p1;
{
  return XGetWMHints(p1, p2);
}

Region ML_XCreateRegion()
{
  return XCreateRegion();
}

Region ML_XPolygonRegion(p1, p2, p3)
int p3;
int p2;
XPoint *p1;
{
  return XPolygonRegion(p1, p2, p3);
}

XVisualInfo *ML_XGetVisualInfo(p1, p2, p3, p4)
int *p4;
XVisualInfo *p3;
long p2;
Display *p1;
{
  return XGetVisualInfo(p1, p2, p3, p4);
}

XSizeHints *ML_XAllocSizeHints()
{
  return XAllocSizeHints();
}

XStandardColormap *ML_XAllocStandardColormap()
{
  return XAllocStandardColormap();
}

XWMHints *ML_XAllocWMHints()
{
  return XAllocWMHints();
}

XClassHint *ML_XAllocClassHint()
{
  return XAllocClassHint();
}

XIconSize *ML_XAllocIconSize()
{
  return XAllocIconSize();
}

int ML_XGetWMSizeHints(p1, p2, p3, p4, p5)
Atom p5;
long *p4;
XSizeHints *p3;
Window p2;
Display *p1;
{
  return XGetWMSizeHints(p1, p2, p3, p4, p5);
}

int ML_XGetWMNormalHints(p1, p2, p3, p4)
long *p4;
XSizeHints *p3;
Window p2;
Display *p1;
{
  return XGetWMNormalHints(p1, p2, p3, p4);
}

int ML_XGetRGBColormaps(p1, p2, p3, p4, p5)
Atom p5;
int *p4;
XStandardColormap **p3;
Window p2;
Display *p1;
{
  return XGetRGBColormaps(p1, p2, p3, p4, p5);
}

int ML_XGetTextProperty(p1, p2, p3, p4)
Atom p4;
XTextProperty *p3;
Window p2;
Display *p1;
{
  return XGetTextProperty(p1, p2, p3, p4);
}

int ML_XGetWMName(p1, p2, p3)
XTextProperty *p3;
Window p2;
Display *p1;
{
  return XGetWMName(p1, p2, p3);
}

int ML_XGetWMIconName(p1, p2, p3)
XTextProperty *p3;
Window p2;
Display *p1;
{
  return XGetWMIconName(p1, p2, p3);
}

int ML_XGetWMClientMachine(p1, p2, p3)
XTextProperty *p3;
Window p2;
Display *p1;
{
  return XGetWMClientMachine(p1, p2, p3);
}

void ML_XSetWMProperties(p1, p2, p3, p4, p5, p6, p7, p8, p9)
XClassHint *p9;
XWMHints *p8;
XSizeHints *p7;
int p6;
char **p5;
XTextProperty *p4;
XTextProperty *p3;
Window p2;
Display *p1;
{
  XSetWMProperties(p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

void ML_XSetWMSizeHints(p1, p2, p3, p4)
Atom p4;
XSizeHints *p3;
Window p2;
Display *p1;
{
  XSetWMSizeHints(p1, p2, p3, p4);
}

void ML_XSetWMNormalHints(p1, p2, p3)
XSizeHints *p3;
Window p2;
Display *p1;
{
  XSetWMNormalHints(p1, p2, p3);
}

void ML_XSetRGBColormaps(p1, p2, p3, p4, p5)
Atom p5;
int p4;
XStandardColormap *p3;
Window p2;
Display *p1;
{
  XSetRGBColormaps(p1, p2, p3, p4, p5);
}

void ML_XSetTextProperty(p1, p2, p3, p4)
Atom p4;
XTextProperty *p3;
Window p2;
Display *p1;
{
  XSetTextProperty(p1, p2, p3, p4);
}

void ML_XSetWMName(p1, p2, p3)
XTextProperty *p3;
Window p2;
Display *p1;
{
  XSetWMName(p1, p2, p3);
}

void ML_XSetWMIconName(p1, p2, p3)
XTextProperty *p3;
Window p2;
Display *p1;
{
  XSetWMIconName(p1, p2, p3);
}

void ML_XSetWMClientMachine(p1, p2, p3)
XTextProperty *p3;
Window p2;
Display *p1;
{
  XSetWMClientMachine(p1, p2, p3);
}

int ML_XStringListToTextProperty(p1, p2, p3)
XTextProperty *p3;
int p2;
char **p1;
{
  return XStringListToTextProperty(p1, p2, p3);
}

int ML_XTextPropertyToStringList(p1, p2, p3)
int *p3;
char ***p2;
XTextProperty *p1;
{
  return XTextPropertyToStringList(p1, p2, p3);
}

ML_XClipBox(p1, p2)
XRectangle *p2;
Region p1;
{
  XClipBox(p1, p2);
}

ML_XDestroyRegion(p1)
Region p1;
{
  XDestroyRegion(p1);
}

ML_XEmptyRegion(p1)
Region p1;
{
  XEmptyRegion(p1);
}

ML_XEqualRegion(p1, p2)
Region p2;
Region p1;
{
  XEqualRegion(p1, p2);
}

int ML_XGetClassHint(p1, p2, p3)
XClassHint *p3;
Window p2;
Display *p1;
{
  return XGetClassHint(p1, p2, p3);
}

int ML_XGetIconSizes(p1, p2, p3, p4)
int *p4;
XIconSize **p3;
Window p2;
Display *p1;
{
  return XGetIconSizes(p1, p2, p3, p4);
}

int ML_XGetNormalHints(p1, p2, p3)
XSizeHints *p3;
Window p2;
Display *p1;
{
  return XGetNormalHints(p1, p2, p3);
}

int ML_XGetSizeHints(p1, p2, p3, p4)
Atom p4;
XSizeHints *p3;
Window p2;
Display *p1;
{
  return XGetSizeHints(p1, p2, p3, p4);
}

int ML_XGetStandardColormap(p1, p2, p3, p4)
Atom p4;
XStandardColormap *p3;
Window p2;
Display *p1;
{
  return XGetStandardColormap(p1, p2, p3, p4);
}

int ML_XGetZoomHints(p1, p2, p3)
XSizeHints *p3;
Window p2;
Display *p1;
{
  return XGetZoomHints(p1, p2, p3);
}

ML_XIntersectRegion(p1, p2, p3)
Region p3;
Region p2;
Region p1;
{
  XIntersectRegion(p1, p2, p3);
}

int ML_XLookupString(p1, p2, p3, p4, p5)
XComposeStatus *p5;
KeySym *p4;
int p3;
char *p2;
XKeyEvent *p1;
{
  return XLookupString(p1, p2, p3, p4, p5);
}

int ML_XMatchVisualInfo(p1, p2, p3, p4, p5)
XVisualInfo *p5;
int p4;
int p3;
int p2;
Display *p1;
{
  return XMatchVisualInfo(p1, p2, p3, p4, p5);
}

ML_XOffsetRegion(p1, p2, p3)
int p3;
int p2;
Region p1;
{
  XOffsetRegion(p1, p2, p3);
}

int ML_XPointInRegion(p1, p2, p3)
int p3;
int p2;
Region p1;
{
  return XPointInRegion(p1, p2, p3);
}

int ML_XRectInRegion(p1, p2, p3, p4, p5)
unsigned int p5;
unsigned int p4;
int p3;
int p2;
Region p1;
{
  return XRectInRegion(p1, p2, p3, p4, p5);
}

ML_XSetClassHint(p1, p2, p3)
XClassHint *p3;
Window p2;
Display *p1;
{
  XSetClassHint(p1, p2, p3);
}

ML_XSetIconSizes(p1, p2, p3, p4)
int p4;
XIconSize *p3;
Window p2;
Display *p1;
{
  XSetIconSizes(p1, p2, p3, p4);
}
#endif
ML_XSetNormalHints(p1, p2, p3)
XSizeHints *p3;
Window p2;
Display *p1;
{
  XSetNormalHints(p1, p2, p3);
}
#if 0
ML_XSetSizeHints(p1, p2, p3, p4)
Atom p4;
XSizeHints *p3;
Window p2;
Display *p1;
{
  XSetSizeHints(p1, p2, p3, p4);
}

ML_XSetStandardProperties(p1, p2, p3, p4, p5, p6, p7, p8)
XSizeHints *p8;
int p7;
char **p6;
Pixmap p5;
const char *p4;
const char *p3;
Window p2;
Display *p1;
{
  XSetStandardProperties(p1, p2, p3, p4, p5, p6, p7, p8);
}
#endif
ML_XSetWMHints(p1, p2, p3)
XWMHints *p3;
Window p2;
Display *p1;
{
  XSetWMHints(p1, p2, p3);
}
#if 0
ML_XSetRegion(p1, p2, p3)
Region p3;
GC p2;
Display *p1;
{
  XSetRegion(p1, p2, p3);
}

void ML_XSetStandardColormap(p1, p2, p3, p4)
Atom p4;
XStandardColormap *p3;
Window p2;
Display *p1;
{
  XSetStandardColormap(p1, p2, p3, p4);
}

ML_XSetZoomHints(p1, p2, p3)
XSizeHints *p3;
Window p2;
Display *p1;
{
  XSetZoomHints(p1, p2, p3);
}

ML_XShrinkRegion(p1, p2, p3)
int p3;
int p2;
Region p1;
{
  XShrinkRegion(p1, p2, p3);
}

ML_XSubtractRegion(p1, p2, p3)
Region p3;
Region p2;
Region p1;
{
  XSubtractRegion(p1, p2, p3);
}

ML_XUnionRectWithRegion(p1, p2, p3)
Region p3;
Region p2;
XRectangle *p1;
{
  XUnionRectWithRegion(p1, p2, p3);
}

ML_XUnionRegion(p1, p2, p3)
Region p3;
Region p2;
Region p1;
{
  XUnionRegion(p1, p2, p3);
}

int ML_XWMGeometry(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11)
int *p11;
int *p10;
int *p9;
int *p8;
int *p7;
XSizeHints *p6;
unsigned int p5;
const char *p4;
const char *p3;
int p2;
Display *p1;
{
  return XWMGeometry(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
}

ML_XXorRegion(p1, p2, p3)
Region p3;
Region p2;
Region p1;
{
  XXorRegion(p1, p2, p3);
}


#endif
