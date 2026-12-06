(*
 * Xlib_stubs.ml
 * Generated at 11:09:06 on the date 14/08/90
 * for CAML V2.6.1.
 * 
 * This file was generated automatically by GenStubs facility, to
 * provide a CAML interface to the C library Xlib.
 *)

#standard arith false;;
#fast arith false;;

(*
type C_Double = C_Double of (address * address);;
type C_Float = C_Float of address;;
type C_Signed = C_Signed of address;;
type C_Unsigned = C_Unsigned of address;;
type C_Pointer = C_Pointer of address;;
type C_Array = C_Array of address;;
type C_Function = C_Function of address;;

*)
let def_C_fun (fname, ftype) =
	define_external_function(fname, ftype, ("_ML_" ^ fname))
;;

external_address_cache true;;

type IntRef;;
(*
type ShortRef;;
*)
type LongRef;;
(*

type u_char == C_Char;;
type u_short == C_Short;;
type u_int == C_Int;;
type u_long == C_Long;;
type ushort == C_Short;;
type uint == C_Int;;
type quad;;
def_C_fun("alloc_quad", <:Caml:Type<(C_Void) -> quad>>);;

def_C_fun("free_quad", <:Caml:Type<(quad) -> C_Void>>);;

def_C_fun("quad_val_el", <:Caml:Type<(quad * C_Int) -> C_Long>>);;

def_C_fun("set_quad_val_el", <:Caml:Type<(C_Long * quad * C_Int) -> C_Void>>);;

type daddr_t == C_Long;;
type caddr_t == C_Char;;
type ino_t == u_long;;
type swblk_t == C_Long;;
type size_t == C_Int;;
type time_t == C_Long;;
type dev_t == C_Short;;
type off_t == C_Int;;
type key_t == C_Long;;
*)
type fd_set;;

def_C_fun("alloc_fd_set", <:Caml:Type<(C_Void) -> fd_set>>);;
(*
def_C_fun("free_fd_set", <:Caml:Type<(fd_set) -> C_Void>>);;

def_C_fun("fd_set_fds_bits_el", <:Caml:Type<(fd_set * C_Int) -> C_Int>>);;

def_C_fun("set_fd_set_fds_bits_el", <:Caml:Type<(C_Int * fd_set * C_Int) -> C_Void>>);;
*)
type XID == C_Long;;
type Window == XID;;
type Drawable == XID;;
type Font == XID;;
type Pixmap == XID;;
(*
type Cursor == XID;;
*)
type Colormap == XID;;
type GContext == XID;;
type KeySym == XID;;
(*
type Mask == C_Long;;
*)
type Atom == C_Long;;
(*
type VisualID == C_Long;;
*)
type Time == C_Long;;
(*
type KeyCode == C_Char;;
type XExtData;;
def_C_fun("alloc_XExtData", <:Caml:Type<(C_Void) -> XExtData>>);;

def_C_fun("free_XExtData", <:Caml:Type<(XExtData) -> C_Void>>);;

def_C_fun("XExtData_private_data", <:Caml:Type<(XExtData) -> string>>);;

def_C_fun("set_XExtData_private_data", <:Caml:Type<(string * XExtData) -> C_Void>>);;

def_C_fun("XExtData_next", <:Caml:Type<(XExtData) -> C_Pointer>>);;

def_C_fun("set_XExtData_next", <:Caml:Type<(C_Pointer * XExtData) -> C_Void>>);;

def_C_fun("XExtData_number", <:Caml:Type<(XExtData) -> C_Int>>);;

def_C_fun("set_XExtData_number", <:Caml:Type<(C_Int * XExtData) -> C_Void>>);;

type XExtCodes;;
def_C_fun("alloc_XExtCodes", <:Caml:Type<(C_Void) -> XExtCodes>>);;

def_C_fun("free_XExtCodes", <:Caml:Type<(XExtCodes) -> C_Void>>);;

def_C_fun("XExtCodes_first_error", <:Caml:Type<(XExtCodes) -> C_Int>>);;

def_C_fun("set_XExtCodes_first_error", <:Caml:Type<(C_Int * XExtCodes) -> C_Void>>);;

def_C_fun("XExtCodes_first_event", <:Caml:Type<(XExtCodes) -> C_Int>>);;

def_C_fun("set_XExtCodes_first_event", <:Caml:Type<(C_Int * XExtCodes) -> C_Void>>);;

def_C_fun("XExtCodes_major_opcode", <:Caml:Type<(XExtCodes) -> C_Int>>);;

def_C_fun("set_XExtCodes_major_opcode", <:Caml:Type<(C_Int * XExtCodes) -> C_Void>>);;

def_C_fun("XExtCodes_extension", <:Caml:Type<(XExtCodes) -> C_Int>>);;

def_C_fun("set_XExtCodes_extension", <:Caml:Type<(C_Int * XExtCodes) -> C_Void>>);;

type _XExtension;;
def_C_fun("alloc__XExtension", <:Caml:Type<(C_Void) -> _XExtension>>);;

def_C_fun("free__XExtension", <:Caml:Type<(_XExtension) -> C_Void>>);;

def_C_fun("_XExtension_name", <:Caml:Type<(_XExtension) -> string>>);;

def_C_fun("set__XExtension_name", <:Caml:Type<(string * _XExtension) -> C_Void>>);;

def_C_fun("_XExtension_codes", <:Caml:Type<(_XExtension) -> XExtCodes>>);;

def_C_fun("set__XExtension_codes", <:Caml:Type<(XExtCodes * _XExtension) -> C_Void>>);;

def_C_fun("_XExtension_next", <:Caml:Type<(_XExtension) -> C_Pointer>>);;

def_C_fun("set__XExtension_next", <:Caml:Type<(C_Pointer * _XExtension) -> C_Void>>);;

type XPixmapFormatValues;;
def_C_fun("alloc_XPixmapFormatValues", <:Caml:Type<(C_Void) -> XPixmapFormatValues>>);;

def_C_fun("free_XPixmapFormatValues", <:Caml:Type<(XPixmapFormatValues) -> C_Void>>);;

def_C_fun("XPixmapFormatValues_scanline_pad", <:Caml:Type<(XPixmapFormatValues) -> C_Int>>);;

def_C_fun("set_XPixmapFormatValues_scanline_pad", <:Caml:Type<(C_Int * XPixmapFormatValues) -> C_Void>>);;

def_C_fun("XPixmapFormatValues_bits_per_pixel", <:Caml:Type<(XPixmapFormatValues) -> C_Int>>);;

def_C_fun("set_XPixmapFormatValues_bits_per_pixel", <:Caml:Type<(C_Int * XPixmapFormatValues) -> C_Void>>);;

def_C_fun("XPixmapFormatValues_depth", <:Caml:Type<(XPixmapFormatValues) -> C_Int>>);;

def_C_fun("set_XPixmapFormatValues_depth", <:Caml:Type<(C_Int * XPixmapFormatValues) -> C_Void>>);;
*)
type XGCValues;;

def_C_fun("alloc_XGCValues", <:Caml:Type<(C_Void) -> XGCValues>>);;
(*
def_C_fun("free_XGCValues", <:Caml:Type<(XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_dashes", <:Caml:Type<(XGCValues) -> C_Char>>);;

def_C_fun("set_XGCValues_dashes", <:Caml:Type<(C_Char * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_dash_offset", <:Caml:Type<(XGCValues) -> C_Int>>);;

def_C_fun("set_XGCValues_dash_offset", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_clip_mask", <:Caml:Type<(XGCValues) -> Pixmap>>);;

def_C_fun("set_XGCValues_clip_mask", <:Caml:Type<(Pixmap * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_clip_y_origin", <:Caml:Type<(XGCValues) -> C_Int>>);;

def_C_fun("set_XGCValues_clip_y_origin", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_clip_x_origin", <:Caml:Type<(XGCValues) -> C_Int>>);;

def_C_fun("set_XGCValues_clip_x_origin", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_graphics_exposures", <:Caml:Type<(XGCValues) -> C_Int>>);;

def_C_fun("set_XGCValues_graphics_exposures", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_subwindow_mode", <:Caml:Type<(XGCValues) -> C_Int>>);;
*)
def_C_fun("set_XGCValues_subwindow_mode", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;
(*
def_C_fun("XGCValues_font", <:Caml:Type<(XGCValues) -> Font>>);;
*)
def_C_fun("set_XGCValues_font", <:Caml:Type<(Font * XGCValues) -> C_Void>>);;
(*
def_C_fun("XGCValues_ts_y_origin", <:Caml:Type<(XGCValues) -> C_Int>>);;

def_C_fun("set_XGCValues_ts_y_origin", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_ts_x_origin", <:Caml:Type<(XGCValues) -> C_Int>>);;

def_C_fun("set_XGCValues_ts_x_origin", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_stipple", <:Caml:Type<(XGCValues) -> Pixmap>>);;

def_C_fun("set_XGCValues_stipple", <:Caml:Type<(Pixmap * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_tile", <:Caml:Type<(XGCValues) -> Pixmap>>);;

def_C_fun("set_XGCValues_tile", <:Caml:Type<(Pixmap * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_arc_mode", <:Caml:Type<(XGCValues) -> C_Int>>);;

def_C_fun("set_XGCValues_arc_mode", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_fill_rule", <:Caml:Type<(XGCValues) -> C_Int>>);;

def_C_fun("set_XGCValues_fill_rule", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_fill_style", <:Caml:Type<(XGCValues) -> C_Int>>);;

def_C_fun("set_XGCValues_fill_style", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_join_style", <:Caml:Type<(XGCValues) -> C_Int>>);;

def_C_fun("set_XGCValues_join_style", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_cap_style", <:Caml:Type<(XGCValues) -> C_Int>>);;
*)
def_C_fun("set_XGCValues_cap_style", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;
(*
def_C_fun("XGCValues_line_style", <:Caml:Type<(XGCValues) -> C_Int>>);;

def_C_fun("set_XGCValues_line_style", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_line_width", <:Caml:Type<(XGCValues) -> C_Int>>);;
*)
def_C_fun("set_XGCValues_line_width", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;
(*
def_C_fun("XGCValues_background", <:Caml:Type<(XGCValues) -> C_Long>>);;
*)
def_C_fun("set_XGCValues_background", <:Caml:Type<(C_Long * XGCValues) -> C_Void>>);;
(*
def_C_fun("XGCValues_foreground", <:Caml:Type<(XGCValues) -> C_Long>>);;
*)
def_C_fun("set_XGCValues_foreground", <:Caml:Type<(C_Long * XGCValues) -> C_Void>>);;
(*
def_C_fun("XGCValues_plane_mask", <:Caml:Type<(XGCValues) -> C_Long>>);;

def_C_fun("set_XGCValues_plane_mask", <:Caml:Type<(C_Long * XGCValues) -> C_Void>>);;

def_C_fun("XGCValues_function", <:Caml:Type<(XGCValues) -> C_Int>>);;
*)
def_C_fun("set_XGCValues_function", <:Caml:Type<(C_Int * XGCValues) -> C_Void>>);;

type GC;;
(*
def_C_fun("alloc_GC", <:Caml:Type<(C_Void) -> GC>>);;

def_C_fun("free_GC", <:Caml:Type<(GC) -> C_Void>>);;

def_C_fun("GC_values", <:Caml:Type<(GC) -> XGCValues>>);;

def_C_fun("set_GC_values", <:Caml:Type<(XGCValues * GC) -> C_Void>>);;

def_C_fun("GC_dirty", <:Caml:Type<(GC) -> C_Long>>);;

def_C_fun("set_GC_dirty", <:Caml:Type<(C_Long * GC) -> C_Void>>);;

def_C_fun("GC_dashes", <:Caml:Type<(GC) -> C_Int>>);;

def_C_fun("set_GC_dashes", <:Caml:Type<(C_Int * GC) -> C_Void>>);;

def_C_fun("GC_rects", <:Caml:Type<(GC) -> C_Int>>);;

def_C_fun("set_GC_rects", <:Caml:Type<(C_Int * GC) -> C_Void>>);;

def_C_fun("GC_gid", <:Caml:Type<(GC) -> GContext>>);;

def_C_fun("set_GC_gid", <:Caml:Type<(GContext * GC) -> C_Void>>);;

def_C_fun("GC_ext_data", <:Caml:Type<(GC) -> XExtData>>);;

def_C_fun("set_GC_ext_data", <:Caml:Type<(XExtData * GC) -> C_Void>>);;
*)
type Visual;;
(*
def_C_fun("alloc_Visual", <:Caml:Type<(C_Void) -> Visual>>);;

def_C_fun("free_Visual", <:Caml:Type<(Visual) -> C_Void>>);;

def_C_fun("Visual_map_entries", <:Caml:Type<(Visual) -> C_Int>>);;

def_C_fun("set_Visual_map_entries", <:Caml:Type<(C_Int * Visual) -> C_Void>>);;

def_C_fun("Visual_bits_per_rgb", <:Caml:Type<(Visual) -> C_Int>>);;

def_C_fun("set_Visual_bits_per_rgb", <:Caml:Type<(C_Int * Visual) -> C_Void>>);;

def_C_fun("Visual_blue_mask", <:Caml:Type<(Visual) -> C_Long>>);;

def_C_fun("set_Visual_blue_mask", <:Caml:Type<(C_Long * Visual) -> C_Void>>);;

def_C_fun("Visual_green_mask", <:Caml:Type<(Visual) -> C_Long>>);;

def_C_fun("set_Visual_green_mask", <:Caml:Type<(C_Long * Visual) -> C_Void>>);;

def_C_fun("Visual_red_mask", <:Caml:Type<(Visual) -> C_Long>>);;

def_C_fun("set_Visual_red_mask", <:Caml:Type<(C_Long * Visual) -> C_Void>>);;

def_C_fun("Visual_class", <:Caml:Type<(Visual) -> C_Int>>);;

def_C_fun("set_Visual_class", <:Caml:Type<(C_Int * Visual) -> C_Void>>);;

def_C_fun("Visual_visualid", <:Caml:Type<(Visual) -> VisualID>>);;

def_C_fun("set_Visual_visualid", <:Caml:Type<(VisualID * Visual) -> C_Void>>);;

def_C_fun("Visual_ext_data", <:Caml:Type<(Visual) -> XExtData>>);;

def_C_fun("set_Visual_ext_data", <:Caml:Type<(XExtData * Visual) -> C_Void>>);;

type Depth;;
def_C_fun("alloc_Depth", <:Caml:Type<(C_Void) -> Depth>>);;

def_C_fun("free_Depth", <:Caml:Type<(Depth) -> C_Void>>);;

def_C_fun("Depth_visuals_el", <:Caml:Type<(Depth * C_Int) -> Visual>>);;

def_C_fun("set_Depth_visuals_el", <:Caml:Type<(Visual * Depth * C_Int) -> C_Void>>);;

def_C_fun("Depth_nvisuals", <:Caml:Type<(Depth) -> C_Int>>);;

def_C_fun("set_Depth_nvisuals", <:Caml:Type<(C_Int * Depth) -> C_Void>>);;

def_C_fun("Depth_depth", <:Caml:Type<(Depth) -> C_Int>>);;

def_C_fun("set_Depth_depth", <:Caml:Type<(C_Int * Depth) -> C_Void>>);;

type Screen;;
def_C_fun("alloc_Screen", <:Caml:Type<(C_Void) -> Screen>>);;

def_C_fun("free_Screen", <:Caml:Type<(Screen) -> C_Void>>);;

def_C_fun("Screen_root_input_mask", <:Caml:Type<(Screen) -> C_Long>>);;

def_C_fun("set_Screen_root_input_mask", <:Caml:Type<(C_Long * Screen) -> C_Void>>);;

def_C_fun("Screen_save_unders", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("set_Screen_save_unders", <:Caml:Type<(C_Int * Screen) -> C_Void>>);;

def_C_fun("Screen_backing_store", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("set_Screen_backing_store", <:Caml:Type<(C_Int * Screen) -> C_Void>>);;

def_C_fun("Screen_min_maps", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("set_Screen_min_maps", <:Caml:Type<(C_Int * Screen) -> C_Void>>);;

def_C_fun("Screen_max_maps", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("set_Screen_max_maps", <:Caml:Type<(C_Int * Screen) -> C_Void>>);;

def_C_fun("Screen_black_pixel", <:Caml:Type<(Screen) -> C_Long>>);;

def_C_fun("set_Screen_black_pixel", <:Caml:Type<(C_Long * Screen) -> C_Void>>);;

def_C_fun("Screen_white_pixel", <:Caml:Type<(Screen) -> C_Long>>);;

def_C_fun("set_Screen_white_pixel", <:Caml:Type<(C_Long * Screen) -> C_Void>>);;

def_C_fun("Screen_cmap", <:Caml:Type<(Screen) -> Colormap>>);;

def_C_fun("set_Screen_cmap", <:Caml:Type<(Colormap * Screen) -> C_Void>>);;

def_C_fun("Screen_default_gc", <:Caml:Type<(Screen) -> GC>>);;

def_C_fun("set_Screen_default_gc", <:Caml:Type<(GC * Screen) -> C_Void>>);;

def_C_fun("Screen_root_visual", <:Caml:Type<(Screen) -> Visual>>);;

def_C_fun("set_Screen_root_visual", <:Caml:Type<(Visual * Screen) -> C_Void>>);;

def_C_fun("Screen_root_depth", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("set_Screen_root_depth", <:Caml:Type<(C_Int * Screen) -> C_Void>>);;

def_C_fun("Screen_depths_el", <:Caml:Type<(Screen * C_Int) -> Depth>>);;

def_C_fun("set_Screen_depths_el", <:Caml:Type<(Depth * Screen * C_Int) -> C_Void>>);;

def_C_fun("Screen_ndepths", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("set_Screen_ndepths", <:Caml:Type<(C_Int * Screen) -> C_Void>>);;

def_C_fun("Screen_mheight", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("set_Screen_mheight", <:Caml:Type<(C_Int * Screen) -> C_Void>>);;

def_C_fun("Screen_mwidth", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("set_Screen_mwidth", <:Caml:Type<(C_Int * Screen) -> C_Void>>);;

def_C_fun("Screen_height", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("set_Screen_height", <:Caml:Type<(C_Int * Screen) -> C_Void>>);;

def_C_fun("Screen_width", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("set_Screen_width", <:Caml:Type<(C_Int * Screen) -> C_Void>>);;

def_C_fun("Screen_root", <:Caml:Type<(Screen) -> Window>>);;

def_C_fun("set_Screen_root", <:Caml:Type<(Window * Screen) -> C_Void>>);;

def_C_fun("Screen_display", <:Caml:Type<(Screen) -> C_Pointer>>);;

def_C_fun("set_Screen_display", <:Caml:Type<(C_Pointer * Screen) -> C_Void>>);;

def_C_fun("Screen_ext_data", <:Caml:Type<(Screen) -> XExtData>>);;

def_C_fun("set_Screen_ext_data", <:Caml:Type<(XExtData * Screen) -> C_Void>>);;

type ScreenFormat;;
def_C_fun("alloc_ScreenFormat", <:Caml:Type<(C_Void) -> ScreenFormat>>);;

def_C_fun("free_ScreenFormat", <:Caml:Type<(ScreenFormat) -> C_Void>>);;

def_C_fun("ScreenFormat_scanline_pad", <:Caml:Type<(ScreenFormat) -> C_Int>>);;

def_C_fun("set_ScreenFormat_scanline_pad", <:Caml:Type<(C_Int * ScreenFormat) -> C_Void>>);;

def_C_fun("ScreenFormat_bits_per_pixel", <:Caml:Type<(ScreenFormat) -> C_Int>>);;

def_C_fun("set_ScreenFormat_bits_per_pixel", <:Caml:Type<(C_Int * ScreenFormat) -> C_Void>>);;

def_C_fun("ScreenFormat_depth", <:Caml:Type<(ScreenFormat) -> C_Int>>);;

def_C_fun("set_ScreenFormat_depth", <:Caml:Type<(C_Int * ScreenFormat) -> C_Void>>);;

def_C_fun("ScreenFormat_ext_data", <:Caml:Type<(ScreenFormat) -> XExtData>>);;

def_C_fun("set_ScreenFormat_ext_data", <:Caml:Type<(XExtData * ScreenFormat) -> C_Void>>);;
*)

type XSetWindowAttributes;;

def_C_fun("alloc_XSetWindowAttributes", <:Caml:Type<(C_Void) -> XSetWindowAttributes>>);;
(*
def_C_fun("free_XSetWindowAttributes", <:Caml:Type<(XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_cursor", <:Caml:Type<(XSetWindowAttributes) -> Cursor>>);;

def_C_fun("set_XSetWindowAttributes_cursor", <:Caml:Type<(Cursor * XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_colormap", <:Caml:Type<(XSetWindowAttributes) -> Colormap>>);;

def_C_fun("set_XSetWindowAttributes_colormap", <:Caml:Type<(Colormap * XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_override_redirect", <:Caml:Type<(XSetWindowAttributes) -> C_Int>>);;
*)
def_C_fun("set_XSetWindowAttributes_override_redirect", <:Caml:Type<(C_Int * XSetWindowAttributes) -> C_Void>>);;
(*
def_C_fun("XSetWindowAttributes_do_not_propagate_mask", <:Caml:Type<(XSetWindowAttributes) -> C_Long>>);;

def_C_fun("set_XSetWindowAttributes_do_not_propagate_mask", <:Caml:Type<(C_Long * XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_event_mask", <:Caml:Type<(XSetWindowAttributes) -> C_Long>>);;

def_C_fun("set_XSetWindowAttributes_event_mask", <:Caml:Type<(C_Long * XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_save_under", <:Caml:Type<(XSetWindowAttributes) -> C_Int>>);;
*)
def_C_fun("set_XSetWindowAttributes_save_under", <:Caml:Type<(C_Int * XSetWindowAttributes) -> C_Void>>);;
(*
def_C_fun("XSetWindowAttributes_backing_pixel", <:Caml:Type<(XSetWindowAttributes) -> C_Long>>);;

def_C_fun("set_XSetWindowAttributes_backing_pixel", <:Caml:Type<(C_Long * XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_backing_planes", <:Caml:Type<(XSetWindowAttributes) -> C_Long>>);;

def_C_fun("set_XSetWindowAttributes_backing_planes", <:Caml:Type<(C_Long * XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_backing_store", <:Caml:Type<(XSetWindowAttributes) -> C_Int>>);;
*)
def_C_fun("set_XSetWindowAttributes_backing_store", <:Caml:Type<(C_Int * XSetWindowAttributes) -> C_Void>>);;
(*
def_C_fun("XSetWindowAttributes_win_gravity", <:Caml:Type<(XSetWindowAttributes) -> C_Int>>);;

def_C_fun("set_XSetWindowAttributes_win_gravity", <:Caml:Type<(C_Int * XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_bit_gravity", <:Caml:Type<(XSetWindowAttributes) -> C_Int>>);;

def_C_fun("set_XSetWindowAttributes_bit_gravity", <:Caml:Type<(C_Int * XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_border_pixel", <:Caml:Type<(XSetWindowAttributes) -> C_Long>>);;

def_C_fun("set_XSetWindowAttributes_border_pixel", <:Caml:Type<(C_Long * XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_border_pixmap", <:Caml:Type<(XSetWindowAttributes) -> Pixmap>>);;

def_C_fun("set_XSetWindowAttributes_border_pixmap", <:Caml:Type<(Pixmap * XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_background_pixel", <:Caml:Type<(XSetWindowAttributes) -> C_Long>>);;

def_C_fun("set_XSetWindowAttributes_background_pixel", <:Caml:Type<(C_Long * XSetWindowAttributes) -> C_Void>>);;

def_C_fun("XSetWindowAttributes_background_pixmap", <:Caml:Type<(XSetWindowAttributes) -> Pixmap>>);;

def_C_fun("set_XSetWindowAttributes_background_pixmap", <:Caml:Type<(Pixmap * XSetWindowAttributes) -> C_Void>>);;

type XWindowAttributes;;

def_C_fun("alloc_XWindowAttributes", <:Caml:Type<(C_Void) -> XWindowAttributes>>);;

def_C_fun("free_XWindowAttributes", <:Caml:Type<(XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_screen", <:Caml:Type<(XWindowAttributes) -> Screen>>);;

def_C_fun("set_XWindowAttributes_screen", <:Caml:Type<(Screen * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_override_redirect", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_override_redirect", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_do_not_propagate_mask", <:Caml:Type<(XWindowAttributes) -> C_Long>>);;

def_C_fun("set_XWindowAttributes_do_not_propagate_mask", <:Caml:Type<(C_Long * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_your_event_mask", <:Caml:Type<(XWindowAttributes) -> C_Long>>);;

def_C_fun("set_XWindowAttributes_your_event_mask", <:Caml:Type<(C_Long * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_all_event_masks", <:Caml:Type<(XWindowAttributes) -> C_Long>>);;

def_C_fun("set_XWindowAttributes_all_event_masks", <:Caml:Type<(C_Long * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_map_state", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_map_state", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_map_installed", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_map_installed", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_colormap", <:Caml:Type<(XWindowAttributes) -> Colormap>>);;

def_C_fun("set_XWindowAttributes_colormap", <:Caml:Type<(Colormap * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_save_under", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_save_under", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_backing_pixel", <:Caml:Type<(XWindowAttributes) -> C_Long>>);;

def_C_fun("set_XWindowAttributes_backing_pixel", <:Caml:Type<(C_Long * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_backing_planes", <:Caml:Type<(XWindowAttributes) -> C_Long>>);;

def_C_fun("set_XWindowAttributes_backing_planes", <:Caml:Type<(C_Long * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_backing_store", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_backing_store", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_win_gravity", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_win_gravity", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_bit_gravity", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_bit_gravity", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_class", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_class", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_root", <:Caml:Type<(XWindowAttributes) -> Window>>);;

def_C_fun("set_XWindowAttributes_root", <:Caml:Type<(Window * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_visual", <:Caml:Type<(XWindowAttributes) -> Visual>>);;

def_C_fun("set_XWindowAttributes_visual", <:Caml:Type<(Visual * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_depth", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_depth", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_border_width", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_border_width", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_height", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_height", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_width", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_width", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_y", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_y", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

def_C_fun("XWindowAttributes_x", <:Caml:Type<(XWindowAttributes) -> C_Int>>);;

def_C_fun("set_XWindowAttributes_x", <:Caml:Type<(C_Int * XWindowAttributes) -> C_Void>>);;

type XHostAddress;;
def_C_fun("alloc_XHostAddress", <:Caml:Type<(C_Void) -> XHostAddress>>);;

def_C_fun("free_XHostAddress", <:Caml:Type<(XHostAddress) -> C_Void>>);;

def_C_fun("XHostAddress_address", <:Caml:Type<(XHostAddress) -> string>>);;

def_C_fun("set_XHostAddress_address", <:Caml:Type<(string * XHostAddress) -> C_Void>>);;

def_C_fun("XHostAddress_length", <:Caml:Type<(XHostAddress) -> C_Int>>);;

def_C_fun("set_XHostAddress_length", <:Caml:Type<(C_Int * XHostAddress) -> C_Void>>);;

def_C_fun("XHostAddress_family", <:Caml:Type<(XHostAddress) -> C_Int>>);;

def_C_fun("set_XHostAddress_family", <:Caml:Type<(C_Int * XHostAddress) -> C_Void>>);;
*)
type XImage;;
(*
def_C_fun("alloc_XImage", <:Caml:Type<(C_Void) -> XImage>>);;
*)
def_C_fun("free_XImage", <:Caml:Type<(XImage) -> C_Void>>);;
(*
def_C_fun("XImage_obdata", <:Caml:Type<(XImage) -> string>>);;

def_C_fun("set_XImage_obdata", <:Caml:Type<(string * XImage) -> C_Void>>);;

def_C_fun("XImage_blue_mask", <:Caml:Type<(XImage) -> C_Long>>);;

def_C_fun("set_XImage_blue_mask", <:Caml:Type<(C_Long * XImage) -> C_Void>>);;

def_C_fun("XImage_green_mask", <:Caml:Type<(XImage) -> C_Long>>);;

def_C_fun("set_XImage_green_mask", <:Caml:Type<(C_Long * XImage) -> C_Void>>);;

def_C_fun("XImage_red_mask", <:Caml:Type<(XImage) -> C_Long>>);;

def_C_fun("set_XImage_red_mask", <:Caml:Type<(C_Long * XImage) -> C_Void>>);;

def_C_fun("XImage_bits_per_pixel", <:Caml:Type<(XImage) -> C_Int>>);;

def_C_fun("set_XImage_bits_per_pixel", <:Caml:Type<(C_Int * XImage) -> C_Void>>);;

def_C_fun("XImage_bytes_per_line", <:Caml:Type<(XImage) -> C_Int>>);;

def_C_fun("set_XImage_bytes_per_line", <:Caml:Type<(C_Int * XImage) -> C_Void>>);;

def_C_fun("XImage_depth", <:Caml:Type<(XImage) -> C_Int>>);;

def_C_fun("set_XImage_depth", <:Caml:Type<(C_Int * XImage) -> C_Void>>);;

def_C_fun("XImage_bitmap_pad", <:Caml:Type<(XImage) -> C_Int>>);;

def_C_fun("set_XImage_bitmap_pad", <:Caml:Type<(C_Int * XImage) -> C_Void>>);;

def_C_fun("XImage_bitmap_bit_order", <:Caml:Type<(XImage) -> C_Int>>);;
*)
def_C_fun("set_XImage_bitmap_bit_order", <:Caml:Type<(C_Int * XImage) -> C_Void>>);;
(*
def_C_fun("XImage_bitmap_unit", <:Caml:Type<(XImage) -> C_Int>>);;

def_C_fun("set_XImage_bitmap_unit", <:Caml:Type<(C_Int * XImage) -> C_Void>>);;

def_C_fun("XImage_byte_order", <:Caml:Type<(XImage) -> C_Int>>);;
*)
def_C_fun("set_XImage_byte_order", <:Caml:Type<(C_Int * XImage) -> C_Void>>);;
(*
def_C_fun("XImage_data", <:Caml:Type<(XImage) -> string>>);;
*)
def_C_fun("set_XImage_data", <:Caml:Type<(string * XImage) -> C_Void>>);;
(*
def_C_fun("XImage_format", <:Caml:Type<(XImage) -> C_Int>>);;

def_C_fun("set_XImage_format", <:Caml:Type<(C_Int * XImage) -> C_Void>>);;

def_C_fun("XImage_xoffset", <:Caml:Type<(XImage) -> C_Int>>);;

def_C_fun("set_XImage_xoffset", <:Caml:Type<(C_Int * XImage) -> C_Void>>);;

def_C_fun("XImage_height", <:Caml:Type<(XImage) -> C_Int>>);;

def_C_fun("set_XImage_height", <:Caml:Type<(C_Int * XImage) -> C_Void>>);;

def_C_fun("XImage_width", <:Caml:Type<(XImage) -> C_Int>>);;

def_C_fun("set_XImage_width", <:Caml:Type<(C_Int * XImage) -> C_Void>>);;
*)
type XWindowChanges;;

def_C_fun("alloc_XWindowChanges", <:Caml:Type<(C_Void) -> XWindowChanges>>);;
(*
def_C_fun("free_XWindowChanges", <:Caml:Type<(XWindowChanges) -> C_Void>>);;

def_C_fun("XWindowChanges_stack_mode", <:Caml:Type<(XWindowChanges) -> C_Int>>);;
*)
def_C_fun("set_XWindowChanges_stack_mode", <:Caml:Type<(C_Int * XWindowChanges) -> C_Void>>);;
(*
def_C_fun("XWindowChanges_sibling", <:Caml:Type<(XWindowChanges) -> Window>>);;
*)
def_C_fun("set_XWindowChanges_sibling", <:Caml:Type<(Window * XWindowChanges) -> C_Void>>);;
(*
def_C_fun("XWindowChanges_border_width", <:Caml:Type<(XWindowChanges) -> C_Int>>);;

def_C_fun("set_XWindowChanges_border_width", <:Caml:Type<(C_Int * XWindowChanges) -> C_Void>>);;

def_C_fun("XWindowChanges_height", <:Caml:Type<(XWindowChanges) -> C_Int>>);;
*)
def_C_fun("set_XWindowChanges_height", <:Caml:Type<(C_Int * XWindowChanges) -> C_Void>>);;
(*
def_C_fun("XWindowChanges_width", <:Caml:Type<(XWindowChanges) -> C_Int>>);;
*)
def_C_fun("set_XWindowChanges_width", <:Caml:Type<(C_Int * XWindowChanges) -> C_Void>>);;
(*
def_C_fun("XWindowChanges_y", <:Caml:Type<(XWindowChanges) -> C_Int>>);;
*)
def_C_fun("set_XWindowChanges_y", <:Caml:Type<(C_Int * XWindowChanges) -> C_Void>>);;
(*
def_C_fun("XWindowChanges_x", <:Caml:Type<(XWindowChanges) -> C_Int>>);;
*)
def_C_fun("set_XWindowChanges_x", <:Caml:Type<(C_Int * XWindowChanges) -> C_Void>>);;

type XColor;;
def_C_fun("alloc_XColor", <:Caml:Type<(C_Void) -> XColor>>);;
(*

def_C_fun("free_XColor", <:Caml:Type<(XColor) -> C_Void>>);;

def_C_fun("XColor_pad", <:Caml:Type<(XColor) -> C_Char>>);;

def_C_fun("set_XColor_pad", <:Caml:Type<(C_Char * XColor) -> C_Void>>);;

def_C_fun("XColor_flags", <:Caml:Type<(XColor) -> C_Char>>);;
*)
def_C_fun("set_XColor_flags", <:Caml:Type<(C_Char * XColor) -> C_Void>>);;
(*
def_C_fun("XColor_blue", <:Caml:Type<(XColor) -> C_Short>>);;
*)
def_C_fun("set_XColor_blue", <:Caml:Type<(C_Short * XColor) -> C_Void>>);;
(*
def_C_fun("XColor_green", <:Caml:Type<(XColor) -> C_Short>>);;
*)
def_C_fun("set_XColor_green", <:Caml:Type<(C_Short * XColor) -> C_Void>>);;
(*
def_C_fun("XColor_red", <:Caml:Type<(XColor) -> C_Short>>);;
*)
def_C_fun("set_XColor_red", <:Caml:Type<(C_Short * XColor) -> C_Void>>);;
(*
def_C_fun("XColor_pixel", <:Caml:Type<(XColor) -> C_Long>>);;
*)
def_C_fun("set_XColor_pixel", <:Caml:Type<(C_Long * XColor) -> C_Void>>);;
(*
type XSegment;;
def_C_fun("alloc_XSegment", <:Caml:Type<(C_Void) -> XSegment>>);;

def_C_fun("free_XSegment", <:Caml:Type<(XSegment) -> C_Void>>);;

def_C_fun("XSegment_y2", <:Caml:Type<(XSegment) -> C_Short>>);;

def_C_fun("set_XSegment_y2", <:Caml:Type<(C_Short * XSegment) -> C_Void>>);;

def_C_fun("XSegment_x2", <:Caml:Type<(XSegment) -> C_Short>>);;

def_C_fun("set_XSegment_x2", <:Caml:Type<(C_Short * XSegment) -> C_Void>>);;

def_C_fun("XSegment_y1", <:Caml:Type<(XSegment) -> C_Short>>);;

def_C_fun("set_XSegment_y1", <:Caml:Type<(C_Short * XSegment) -> C_Void>>);;

def_C_fun("XSegment_x1", <:Caml:Type<(XSegment) -> C_Short>>);;

def_C_fun("set_XSegment_x1", <:Caml:Type<(C_Short * XSegment) -> C_Void>>);;
*)
type XPoint;;
(*
def_C_fun("alloc_XPoint", <:Caml:Type<(C_Void) -> XPoint>>);;
*)
def_C_fun("free_XPoint", <:Caml:Type<(XPoint) -> C_Void>>);;
(*
def_C_fun("XPoint_y", <:Caml:Type<(XPoint) -> C_Short>>);;

def_C_fun("set_XPoint_y", <:Caml:Type<(C_Short * XPoint) -> C_Void>>);;

def_C_fun("XPoint_x", <:Caml:Type<(XPoint) -> C_Short>>);;

def_C_fun("set_XPoint_x", <:Caml:Type<(C_Short * XPoint) -> C_Void>>);;

type XRectangle;;
def_C_fun("alloc_XRectangle", <:Caml:Type<(C_Void) -> XRectangle>>);;

def_C_fun("free_XRectangle", <:Caml:Type<(XRectangle) -> C_Void>>);;

def_C_fun("XRectangle_height", <:Caml:Type<(XRectangle) -> C_Short>>);;

def_C_fun("set_XRectangle_height", <:Caml:Type<(C_Short * XRectangle) -> C_Void>>);;

def_C_fun("XRectangle_width", <:Caml:Type<(XRectangle) -> C_Short>>);;

def_C_fun("set_XRectangle_width", <:Caml:Type<(C_Short * XRectangle) -> C_Void>>);;

def_C_fun("XRectangle_y", <:Caml:Type<(XRectangle) -> C_Short>>);;

def_C_fun("set_XRectangle_y", <:Caml:Type<(C_Short * XRectangle) -> C_Void>>);;

def_C_fun("XRectangle_x", <:Caml:Type<(XRectangle) -> C_Short>>);;

def_C_fun("set_XRectangle_x", <:Caml:Type<(C_Short * XRectangle) -> C_Void>>);;

type XArc;;
def_C_fun("alloc_XArc", <:Caml:Type<(C_Void) -> XArc>>);;

def_C_fun("free_XArc", <:Caml:Type<(XArc) -> C_Void>>);;

def_C_fun("XArc_angle2", <:Caml:Type<(XArc) -> C_Short>>);;

def_C_fun("set_XArc_angle2", <:Caml:Type<(C_Short * XArc) -> C_Void>>);;

def_C_fun("XArc_angle1", <:Caml:Type<(XArc) -> C_Short>>);;

def_C_fun("set_XArc_angle1", <:Caml:Type<(C_Short * XArc) -> C_Void>>);;

def_C_fun("XArc_height", <:Caml:Type<(XArc) -> C_Short>>);;

def_C_fun("set_XArc_height", <:Caml:Type<(C_Short * XArc) -> C_Void>>);;

def_C_fun("XArc_width", <:Caml:Type<(XArc) -> C_Short>>);;

def_C_fun("set_XArc_width", <:Caml:Type<(C_Short * XArc) -> C_Void>>);;

def_C_fun("XArc_y", <:Caml:Type<(XArc) -> C_Short>>);;

def_C_fun("set_XArc_y", <:Caml:Type<(C_Short * XArc) -> C_Void>>);;

def_C_fun("XArc_x", <:Caml:Type<(XArc) -> C_Short>>);;

def_C_fun("set_XArc_x", <:Caml:Type<(C_Short * XArc) -> C_Void>>);;

type XKeyboardControl;;
def_C_fun("alloc_XKeyboardControl", <:Caml:Type<(C_Void) -> XKeyboardControl>>);;

def_C_fun("free_XKeyboardControl", <:Caml:Type<(XKeyboardControl) -> C_Void>>);;

def_C_fun("XKeyboardControl_auto_repeat_mode", <:Caml:Type<(XKeyboardControl) -> C_Int>>);;

def_C_fun("set_XKeyboardControl_auto_repeat_mode", <:Caml:Type<(C_Int * XKeyboardControl) -> C_Void>>);;

def_C_fun("XKeyboardControl_key", <:Caml:Type<(XKeyboardControl) -> C_Int>>);;

def_C_fun("set_XKeyboardControl_key", <:Caml:Type<(C_Int * XKeyboardControl) -> C_Void>>);;

def_C_fun("XKeyboardControl_led_mode", <:Caml:Type<(XKeyboardControl) -> C_Int>>);;

def_C_fun("set_XKeyboardControl_led_mode", <:Caml:Type<(C_Int * XKeyboardControl) -> C_Void>>);;

def_C_fun("XKeyboardControl_led", <:Caml:Type<(XKeyboardControl) -> C_Int>>);;

def_C_fun("set_XKeyboardControl_led", <:Caml:Type<(C_Int * XKeyboardControl) -> C_Void>>);;

def_C_fun("XKeyboardControl_bell_duration", <:Caml:Type<(XKeyboardControl) -> C_Int>>);;

def_C_fun("set_XKeyboardControl_bell_duration", <:Caml:Type<(C_Int * XKeyboardControl) -> C_Void>>);;

def_C_fun("XKeyboardControl_bell_pitch", <:Caml:Type<(XKeyboardControl) -> C_Int>>);;

def_C_fun("set_XKeyboardControl_bell_pitch", <:Caml:Type<(C_Int * XKeyboardControl) -> C_Void>>);;

def_C_fun("XKeyboardControl_bell_percent", <:Caml:Type<(XKeyboardControl) -> C_Int>>);;

def_C_fun("set_XKeyboardControl_bell_percent", <:Caml:Type<(C_Int * XKeyboardControl) -> C_Void>>);;

def_C_fun("XKeyboardControl_key_click_percent", <:Caml:Type<(XKeyboardControl) -> C_Int>>);;

def_C_fun("set_XKeyboardControl_key_click_percent", <:Caml:Type<(C_Int * XKeyboardControl) -> C_Void>>);;

type XKeyboardState;;
def_C_fun("alloc_XKeyboardState", <:Caml:Type<(C_Void) -> XKeyboardState>>);;

def_C_fun("free_XKeyboardState", <:Caml:Type<(XKeyboardState) -> C_Void>>);;

def_C_fun("XKeyboardState_auto_repeats_el", <:Caml:Type<(XKeyboardState * C_Int) -> C_Char>>);;

def_C_fun("set_XKeyboardState_auto_repeats_el", <:Caml:Type<(C_Char * XKeyboardState * C_Int) -> C_Void>>);;

def_C_fun("XKeyboardState_global_auto_repeat", <:Caml:Type<(XKeyboardState) -> C_Int>>);;

def_C_fun("set_XKeyboardState_global_auto_repeat", <:Caml:Type<(C_Int * XKeyboardState) -> C_Void>>);;

def_C_fun("XKeyboardState_led_mask", <:Caml:Type<(XKeyboardState) -> C_Long>>);;

def_C_fun("set_XKeyboardState_led_mask", <:Caml:Type<(C_Long * XKeyboardState) -> C_Void>>);;

def_C_fun("XKeyboardState_bell_duration", <:Caml:Type<(XKeyboardState) -> C_Int>>);;

def_C_fun("set_XKeyboardState_bell_duration", <:Caml:Type<(C_Int * XKeyboardState) -> C_Void>>);;

def_C_fun("XKeyboardState_bell_pitch", <:Caml:Type<(XKeyboardState) -> C_Int>>);;

def_C_fun("set_XKeyboardState_bell_pitch", <:Caml:Type<(C_Int * XKeyboardState) -> C_Void>>);;

def_C_fun("XKeyboardState_bell_percent", <:Caml:Type<(XKeyboardState) -> C_Int>>);;

def_C_fun("set_XKeyboardState_bell_percent", <:Caml:Type<(C_Int * XKeyboardState) -> C_Void>>);;

def_C_fun("XKeyboardState_key_click_percent", <:Caml:Type<(XKeyboardState) -> C_Int>>);;

def_C_fun("set_XKeyboardState_key_click_percent", <:Caml:Type<(C_Int * XKeyboardState) -> C_Void>>);;

type XTimeCoord;;
def_C_fun("alloc_XTimeCoord", <:Caml:Type<(C_Void) -> XTimeCoord>>);;

def_C_fun("free_XTimeCoord", <:Caml:Type<(XTimeCoord) -> C_Void>>);;

def_C_fun("XTimeCoord_y", <:Caml:Type<(XTimeCoord) -> C_Short>>);;

def_C_fun("set_XTimeCoord_y", <:Caml:Type<(C_Short * XTimeCoord) -> C_Void>>);;

def_C_fun("XTimeCoord_x", <:Caml:Type<(XTimeCoord) -> C_Short>>);;

def_C_fun("set_XTimeCoord_x", <:Caml:Type<(C_Short * XTimeCoord) -> C_Void>>);;

def_C_fun("XTimeCoord_time", <:Caml:Type<(XTimeCoord) -> Time>>);;

def_C_fun("set_XTimeCoord_time", <:Caml:Type<(Time * XTimeCoord) -> C_Void>>);;

type XModifierKeymap;;
def_C_fun("alloc_XModifierKeymap", <:Caml:Type<(C_Void) -> XModifierKeymap>>);;

def_C_fun("free_XModifierKeymap", <:Caml:Type<(XModifierKeymap) -> C_Void>>);;

def_C_fun("XModifierKeymap_modifiermap", <:Caml:Type<(XModifierKeymap) -> KeyCode>>);;

def_C_fun("set_XModifierKeymap_modifiermap", <:Caml:Type<(KeyCode * XModifierKeymap) -> C_Void>>);;

def_C_fun("XModifierKeymap_max_keypermod", <:Caml:Type<(XModifierKeymap) -> C_Int>>);;

def_C_fun("set_XModifierKeymap_max_keypermod", <:Caml:Type<(C_Int * XModifierKeymap) -> C_Void>>);;

*)
type Display;;
(*
def_C_fun("alloc_Display", <:Caml:Type<(C_Void) -> Display>>);;

def_C_fun("free_Display", <:Caml:Type<(Display) -> C_Void>>);;

def_C_fun("Display_mode_switch", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_mode_switch", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_flags", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("set_Display_flags", <:Caml:Type<(C_Long * Display) -> C_Void>>);;

def_C_fun("Display_reconfigure_wm_window_succeeded", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_reconfigure_wm_window_succeeded", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_reconfigure_wm_window_sequence_number", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("set_Display_reconfigure_wm_window_sequence_number", <:Caml:Type<(C_Long * Display) -> C_Void>>);;

def_C_fun("Display_atoms", <:Caml:Type<(Display) -> C_Pointer>>);;

def_C_fun("set_Display_atoms", <:Caml:Type<(C_Pointer * Display) -> C_Void>>);;

def_C_fun("Display_cursor_font", <:Caml:Type<(Display) -> Font>>);;

def_C_fun("set_Display_cursor_font", <:Caml:Type<(Font * Display) -> C_Void>>);;

def_C_fun("Display_key_bindings", <:Caml:Type<(Display) -> C_Pointer>>);;

def_C_fun("set_Display_key_bindings", <:Caml:Type<(C_Pointer * Display) -> C_Void>>);;

def_C_fun("Display_lock_meaning", <:Caml:Type<(Display) -> KeySym>>);;

def_C_fun("set_Display_lock_meaning", <:Caml:Type<(KeySym * Display) -> C_Void>>);;

def_C_fun("Display_ext_procs", <:Caml:Type<(Display) -> _XExtension>>);;

def_C_fun("set_Display_ext_procs", <:Caml:Type<(_XExtension * Display) -> C_Void>>);;

def_C_fun("Display_ext_number", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_ext_number", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_scratch_length", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("set_Display_scratch_length", <:Caml:Type<(C_Long * Display) -> C_Void>>);;

def_C_fun("Display_scratch_buffer", <:Caml:Type<(Display) -> string>>);;

def_C_fun("set_Display_scratch_buffer", <:Caml:Type<(string * Display) -> C_Void>>);;

def_C_fun("Display_xdefaults", <:Caml:Type<(Display) -> string>>);;

def_C_fun("set_Display_xdefaults", <:Caml:Type<(string * Display) -> C_Void>>);;

def_C_fun("Display_keysyms_per_keycode", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_keysyms_per_keycode", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_modifiermap", <:Caml:Type<(Display) -> XModifierKeymap>>);;

def_C_fun("set_Display_modifiermap", <:Caml:Type<(XModifierKeymap * Display) -> C_Void>>);;

def_C_fun("Display_keysyms", <:Caml:Type<(Display) -> KeySym>>);;

def_C_fun("set_Display_keysyms", <:Caml:Type<(KeySym * Display) -> C_Void>>);;

def_C_fun("Display_max_keycode", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_max_keycode", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_min_keycode", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_min_keycode", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_current", <:Caml:Type<(Display) -> Window>>);;

def_C_fun("set_Display_current", <:Caml:Type<(Window * Display) -> C_Void>>);;

def_C_fun("Display_motion_buffer", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("set_Display_motion_buffer", <:Caml:Type<(C_Long * Display) -> C_Void>>);;

def_C_fun("Display_screens_el", <:Caml:Type<(Display * C_Int) -> Screen>>);;

def_C_fun("set_Display_screens_el", <:Caml:Type<(Screen * Display * C_Int) -> C_Void>>);;

def_C_fun("Display_nscreens", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_nscreens", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_default_screen", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_default_screen", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_display_name", <:Caml:Type<(Display) -> string>>);;

def_C_fun("set_Display_display_name", <:Caml:Type<(string * Display) -> C_Void>>);;

def_C_fun("Display_db", <:Caml:Type<(Display) -> C_Pointer>>);;

def_C_fun("set_Display_db", <:Caml:Type<(C_Pointer * Display) -> C_Void>>);;

def_C_fun("Display_max_request_size", <:Caml:Type<(Display) -> C_Unsigned>>);;

def_C_fun("set_Display_max_request_size", <:Caml:Type<(C_Unsigned * Display) -> C_Void>>);;

def_C_fun("Display_bufmax", <:Caml:Type<(Display) -> string>>);;

def_C_fun("set_Display_bufmax", <:Caml:Type<(string * Display) -> C_Void>>);;

def_C_fun("Display_bufptr", <:Caml:Type<(Display) -> string>>);;

def_C_fun("set_Display_bufptr", <:Caml:Type<(string * Display) -> C_Void>>);;

def_C_fun("Display_buffer", <:Caml:Type<(Display) -> string>>);;

def_C_fun("set_Display_buffer", <:Caml:Type<(string * Display) -> C_Void>>);;

def_C_fun("Display_last_req", <:Caml:Type<(Display) -> string>>);;

def_C_fun("set_Display_last_req", <:Caml:Type<(string * Display) -> C_Void>>);;

def_C_fun("Display_request", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("set_Display_request", <:Caml:Type<(C_Long * Display) -> C_Void>>);;

def_C_fun("Display_last_request_read", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("set_Display_last_request_read", <:Caml:Type<(C_Long * Display) -> C_Void>>);;

def_C_fun("Display_qlen", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_qlen", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_tail", <:Caml:Type<(Display) -> C_Pointer>>);;

def_C_fun("set_Display_tail", <:Caml:Type<(C_Pointer * Display) -> C_Void>>);;

def_C_fun("Display_head", <:Caml:Type<(Display) -> C_Pointer>>);;

def_C_fun("set_Display_head", <:Caml:Type<(C_Pointer * Display) -> C_Void>>);;

def_C_fun("Display_release", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_release", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_vnumber", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_vnumber", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_pixmap_format_el", <:Caml:Type<(Display * C_Int) -> ScreenFormat>>);;

def_C_fun("set_Display_pixmap_format_el", <:Caml:Type<(ScreenFormat * Display * C_Int) -> C_Void>>);;

def_C_fun("Display_nformats", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_nformats", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_bitmap_bit_order", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_bitmap_bit_order", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_bitmap_pad", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_bitmap_pad", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_bitmap_unit", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_bitmap_unit", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_byte_order", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_byte_order", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_resource_shift", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_resource_shift", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_resource_id", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("set_Display_resource_id", <:Caml:Type<(C_Long * Display) -> C_Void>>);;

def_C_fun("Display_resource_mask", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("set_Display_resource_mask", <:Caml:Type<(C_Long * Display) -> C_Void>>);;

def_C_fun("Display_resource_base", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("set_Display_resource_base", <:Caml:Type<(C_Long * Display) -> C_Void>>);;

def_C_fun("Display_vendor", <:Caml:Type<(Display) -> string>>);;

def_C_fun("set_Display_vendor", <:Caml:Type<(string * Display) -> C_Void>>);;

def_C_fun("Display_proto_minor_version", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_proto_minor_version", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_proto_major_version", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_proto_major_version", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_lock", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_lock", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_fd", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("set_Display_fd", <:Caml:Type<(C_Int * Display) -> C_Void>>);;

def_C_fun("Display_next", <:Caml:Type<(Display) -> C_Pointer>>);;

def_C_fun("set_Display_next", <:Caml:Type<(C_Pointer * Display) -> C_Void>>);;

def_C_fun("Display_ext_data", <:Caml:Type<(Display) -> XExtData>>);;

def_C_fun("set_Display_ext_data", <:Caml:Type<(XExtData * Display) -> C_Void>>);;
*)
type XKeyEvent;;
(*
def_C_fun("alloc_XKeyEvent", <:Caml:Type<(C_Void) -> XKeyEvent>>);;

def_C_fun("free_XKeyEvent", <:Caml:Type<(XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_same_screen", <:Caml:Type<(XKeyEvent) -> C_Int>>);;

def_C_fun("set_XKeyEvent_same_screen", <:Caml:Type<(C_Int * XKeyEvent) -> C_Void>>);;
*)
def_C_fun("XKeyEvent_keycode", <:Caml:Type<(XKeyEvent) -> C_Int>>);;
(*
def_C_fun("set_XKeyEvent_keycode", <:Caml:Type<(C_Int * XKeyEvent) -> C_Void>>);;
*)
def_C_fun("XKeyEvent_state", <:Caml:Type<(XKeyEvent) -> C_Int>>);;
(*
def_C_fun("set_XKeyEvent_state", <:Caml:Type<(C_Int * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_y_root", <:Caml:Type<(XKeyEvent) -> C_Int>>);;

def_C_fun("set_XKeyEvent_y_root", <:Caml:Type<(C_Int * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_x_root", <:Caml:Type<(XKeyEvent) -> C_Int>>);;

def_C_fun("set_XKeyEvent_x_root", <:Caml:Type<(C_Int * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_y", <:Caml:Type<(XKeyEvent) -> C_Int>>);;

def_C_fun("set_XKeyEvent_y", <:Caml:Type<(C_Int * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_x", <:Caml:Type<(XKeyEvent) -> C_Int>>);;

def_C_fun("set_XKeyEvent_x", <:Caml:Type<(C_Int * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_time", <:Caml:Type<(XKeyEvent) -> Time>>);;

def_C_fun("set_XKeyEvent_time", <:Caml:Type<(Time * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_subwindow", <:Caml:Type<(XKeyEvent) -> Window>>);;

def_C_fun("set_XKeyEvent_subwindow", <:Caml:Type<(Window * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_root", <:Caml:Type<(XKeyEvent) -> Window>>);;

def_C_fun("set_XKeyEvent_root", <:Caml:Type<(Window * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_window", <:Caml:Type<(XKeyEvent) -> Window>>);;

def_C_fun("set_XKeyEvent_window", <:Caml:Type<(Window * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_display", <:Caml:Type<(XKeyEvent) -> Display>>);;

def_C_fun("set_XKeyEvent_display", <:Caml:Type<(Display * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_send_event", <:Caml:Type<(XKeyEvent) -> C_Int>>);;

def_C_fun("set_XKeyEvent_send_event", <:Caml:Type<(C_Int * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_serial", <:Caml:Type<(XKeyEvent) -> C_Long>>);;

def_C_fun("set_XKeyEvent_serial", <:Caml:Type<(C_Long * XKeyEvent) -> C_Void>>);;

def_C_fun("XKeyEvent_type", <:Caml:Type<(XKeyEvent) -> C_Int>>);;

def_C_fun("set_XKeyEvent_type", <:Caml:Type<(C_Int * XKeyEvent) -> C_Void>>);;

type XKeyPressedEvent == XKeyEvent;;
type XKeyReleasedEvent == XKeyEvent;;
*)
type XButtonEvent;;
(*
def_C_fun("alloc_XButtonEvent", <:Caml:Type<(C_Void) -> XButtonEvent>>);;

def_C_fun("free_XButtonEvent", <:Caml:Type<(XButtonEvent) -> C_Void>>);;

def_C_fun("XButtonEvent_same_screen", <:Caml:Type<(XButtonEvent) -> C_Int>>);;

def_C_fun("set_XButtonEvent_same_screen", <:Caml:Type<(C_Int * XButtonEvent) -> C_Void>>);;
*)
def_C_fun("XButtonEvent_button", <:Caml:Type<(XButtonEvent) -> C_Int>>);;
(*
def_C_fun("set_XButtonEvent_button", <:Caml:Type<(C_Int * XButtonEvent) -> C_Void>>);;

def_C_fun("XButtonEvent_state", <:Caml:Type<(XButtonEvent) -> C_Int>>);;

def_C_fun("set_XButtonEvent_state", <:Caml:Type<(C_Int * XButtonEvent) -> C_Void>>);;
*)
def_C_fun("XButtonEvent_y_root", <:Caml:Type<(XButtonEvent) -> C_Int>>);;
(*
def_C_fun("set_XButtonEvent_y_root", <:Caml:Type<(C_Int * XButtonEvent) -> C_Void>>);;
*)
def_C_fun("XButtonEvent_x_root", <:Caml:Type<(XButtonEvent) -> C_Int>>);;
(*
def_C_fun("set_XButtonEvent_x_root", <:Caml:Type<(C_Int * XButtonEvent) -> C_Void>>);;
*)
def_C_fun("XButtonEvent_y", <:Caml:Type<(XButtonEvent) -> C_Int>>);;
(*
def_C_fun("set_XButtonEvent_y", <:Caml:Type<(C_Int * XButtonEvent) -> C_Void>>);;
*)
def_C_fun("XButtonEvent_x", <:Caml:Type<(XButtonEvent) -> C_Int>>);;
(*
def_C_fun("set_XButtonEvent_x", <:Caml:Type<(C_Int * XButtonEvent) -> C_Void>>);;

def_C_fun("XButtonEvent_time", <:Caml:Type<(XButtonEvent) -> Time>>);;

def_C_fun("set_XButtonEvent_time", <:Caml:Type<(Time * XButtonEvent) -> C_Void>>);;

def_C_fun("XButtonEvent_subwindow", <:Caml:Type<(XButtonEvent) -> Window>>);;

def_C_fun("set_XButtonEvent_subwindow", <:Caml:Type<(Window * XButtonEvent) -> C_Void>>);;

def_C_fun("XButtonEvent_root", <:Caml:Type<(XButtonEvent) -> Window>>);;

def_C_fun("set_XButtonEvent_root", <:Caml:Type<(Window * XButtonEvent) -> C_Void>>);;

def_C_fun("XButtonEvent_window", <:Caml:Type<(XButtonEvent) -> Window>>);;

def_C_fun("set_XButtonEvent_window", <:Caml:Type<(Window * XButtonEvent) -> C_Void>>);;

def_C_fun("XButtonEvent_display", <:Caml:Type<(XButtonEvent) -> Display>>);;

def_C_fun("set_XButtonEvent_display", <:Caml:Type<(Display * XButtonEvent) -> C_Void>>);;

def_C_fun("XButtonEvent_send_event", <:Caml:Type<(XButtonEvent) -> C_Int>>);;

def_C_fun("set_XButtonEvent_send_event", <:Caml:Type<(C_Int * XButtonEvent) -> C_Void>>);;

def_C_fun("XButtonEvent_serial", <:Caml:Type<(XButtonEvent) -> C_Long>>);;

def_C_fun("set_XButtonEvent_serial", <:Caml:Type<(C_Long * XButtonEvent) -> C_Void>>);;

def_C_fun("XButtonEvent_type", <:Caml:Type<(XButtonEvent) -> C_Int>>);;

def_C_fun("set_XButtonEvent_type", <:Caml:Type<(C_Int * XButtonEvent) -> C_Void>>);;

type XButtonPressedEvent == XButtonEvent;;
type XButtonReleasedEvent == XButtonEvent;;
*)
type XMotionEvent;;
(*
def_C_fun("alloc_XMotionEvent", <:Caml:Type<(C_Void) -> XMotionEvent>>);;

def_C_fun("free_XMotionEvent", <:Caml:Type<(XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_same_screen", <:Caml:Type<(XMotionEvent) -> C_Int>>);;

def_C_fun("set_XMotionEvent_same_screen", <:Caml:Type<(C_Int * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_is_hint", <:Caml:Type<(XMotionEvent) -> C_Char>>);;

def_C_fun("set_XMotionEvent_is_hint", <:Caml:Type<(C_Char * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_state", <:Caml:Type<(XMotionEvent) -> C_Int>>);;

def_C_fun("set_XMotionEvent_state", <:Caml:Type<(C_Int * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_y_root", <:Caml:Type<(XMotionEvent) -> C_Int>>);;

def_C_fun("set_XMotionEvent_y_root", <:Caml:Type<(C_Int * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_x_root", <:Caml:Type<(XMotionEvent) -> C_Int>>);;

def_C_fun("set_XMotionEvent_x_root", <:Caml:Type<(C_Int * XMotionEvent) -> C_Void>>);;
*)
def_C_fun("XMotionEvent_y", <:Caml:Type<(XMotionEvent) -> C_Int>>);;
(*
def_C_fun("set_XMotionEvent_y", <:Caml:Type<(C_Int * XMotionEvent) -> C_Void>>);;
*)
def_C_fun("XMotionEvent_x", <:Caml:Type<(XMotionEvent) -> C_Int>>);;
(*
def_C_fun("set_XMotionEvent_x", <:Caml:Type<(C_Int * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_time", <:Caml:Type<(XMotionEvent) -> Time>>);;

def_C_fun("set_XMotionEvent_time", <:Caml:Type<(Time * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_subwindow", <:Caml:Type<(XMotionEvent) -> Window>>);;

def_C_fun("set_XMotionEvent_subwindow", <:Caml:Type<(Window * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_root", <:Caml:Type<(XMotionEvent) -> Window>>);;

def_C_fun("set_XMotionEvent_root", <:Caml:Type<(Window * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_window", <:Caml:Type<(XMotionEvent) -> Window>>);;

def_C_fun("set_XMotionEvent_window", <:Caml:Type<(Window * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_display", <:Caml:Type<(XMotionEvent) -> Display>>);;

def_C_fun("set_XMotionEvent_display", <:Caml:Type<(Display * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_send_event", <:Caml:Type<(XMotionEvent) -> C_Int>>);;

def_C_fun("set_XMotionEvent_send_event", <:Caml:Type<(C_Int * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_serial", <:Caml:Type<(XMotionEvent) -> C_Long>>);;

def_C_fun("set_XMotionEvent_serial", <:Caml:Type<(C_Long * XMotionEvent) -> C_Void>>);;

def_C_fun("XMotionEvent_type", <:Caml:Type<(XMotionEvent) -> C_Int>>);;

def_C_fun("set_XMotionEvent_type", <:Caml:Type<(C_Int * XMotionEvent) -> C_Void>>);;

type XPointerMovedEvent == XMotionEvent;;
*)
type XCrossingEvent;;
(*
def_C_fun("alloc_XCrossingEvent", <:Caml:Type<(C_Void) -> XCrossingEvent>>);;

def_C_fun("free_XCrossingEvent", <:Caml:Type<(XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_state", <:Caml:Type<(XCrossingEvent) -> C_Int>>);;

def_C_fun("set_XCrossingEvent_state", <:Caml:Type<(C_Int * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_focus", <:Caml:Type<(XCrossingEvent) -> C_Int>>);;

def_C_fun("set_XCrossingEvent_focus", <:Caml:Type<(C_Int * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_same_screen", <:Caml:Type<(XCrossingEvent) -> C_Int>>);;

def_C_fun("set_XCrossingEvent_same_screen", <:Caml:Type<(C_Int * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_detail", <:Caml:Type<(XCrossingEvent) -> C_Int>>);;

def_C_fun("set_XCrossingEvent_detail", <:Caml:Type<(C_Int * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_mode", <:Caml:Type<(XCrossingEvent) -> C_Int>>);;

def_C_fun("set_XCrossingEvent_mode", <:Caml:Type<(C_Int * XCrossingEvent) -> C_Void>>);;
*)
def_C_fun("XCrossingEvent_y_root", <:Caml:Type<(XCrossingEvent) -> C_Int>>);;
(*
def_C_fun("set_XCrossingEvent_y_root", <:Caml:Type<(C_Int * XCrossingEvent) -> C_Void>>);;
*)
def_C_fun("XCrossingEvent_x_root", <:Caml:Type<(XCrossingEvent) -> C_Int>>);;
(*
def_C_fun("set_XCrossingEvent_x_root", <:Caml:Type<(C_Int * XCrossingEvent) -> C_Void>>);;
*)
def_C_fun("XCrossingEvent_y", <:Caml:Type<(XCrossingEvent) -> C_Int>>);;
(*
def_C_fun("set_XCrossingEvent_y", <:Caml:Type<(C_Int * XCrossingEvent) -> C_Void>>);;
*)
def_C_fun("XCrossingEvent_x", <:Caml:Type<(XCrossingEvent) -> C_Int>>);;
(*
def_C_fun("set_XCrossingEvent_x", <:Caml:Type<(C_Int * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_time", <:Caml:Type<(XCrossingEvent) -> Time>>);;

def_C_fun("set_XCrossingEvent_time", <:Caml:Type<(Time * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_subwindow", <:Caml:Type<(XCrossingEvent) -> Window>>);;

def_C_fun("set_XCrossingEvent_subwindow", <:Caml:Type<(Window * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_root", <:Caml:Type<(XCrossingEvent) -> Window>>);;

def_C_fun("set_XCrossingEvent_root", <:Caml:Type<(Window * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_window", <:Caml:Type<(XCrossingEvent) -> Window>>);;

def_C_fun("set_XCrossingEvent_window", <:Caml:Type<(Window * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_display", <:Caml:Type<(XCrossingEvent) -> Display>>);;

def_C_fun("set_XCrossingEvent_display", <:Caml:Type<(Display * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_send_event", <:Caml:Type<(XCrossingEvent) -> C_Int>>);;

def_C_fun("set_XCrossingEvent_send_event", <:Caml:Type<(C_Int * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_serial", <:Caml:Type<(XCrossingEvent) -> C_Long>>);;

def_C_fun("set_XCrossingEvent_serial", <:Caml:Type<(C_Long * XCrossingEvent) -> C_Void>>);;

def_C_fun("XCrossingEvent_type", <:Caml:Type<(XCrossingEvent) -> C_Int>>);;

def_C_fun("set_XCrossingEvent_type", <:Caml:Type<(C_Int * XCrossingEvent) -> C_Void>>);;

type XEnterWindowEvent == XCrossingEvent;;
type XLeaveWindowEvent == XCrossingEvent;;
type XFocusChangeEvent;;
def_C_fun("alloc_XFocusChangeEvent", <:Caml:Type<(C_Void) -> XFocusChangeEvent>>);;

def_C_fun("free_XFocusChangeEvent", <:Caml:Type<(XFocusChangeEvent) -> C_Void>>);;

def_C_fun("XFocusChangeEvent_detail", <:Caml:Type<(XFocusChangeEvent) -> C_Int>>);;

def_C_fun("set_XFocusChangeEvent_detail", <:Caml:Type<(C_Int * XFocusChangeEvent) -> C_Void>>);;

def_C_fun("XFocusChangeEvent_mode", <:Caml:Type<(XFocusChangeEvent) -> C_Int>>);;

def_C_fun("set_XFocusChangeEvent_mode", <:Caml:Type<(C_Int * XFocusChangeEvent) -> C_Void>>);;

def_C_fun("XFocusChangeEvent_window", <:Caml:Type<(XFocusChangeEvent) -> Window>>);;

def_C_fun("set_XFocusChangeEvent_window", <:Caml:Type<(Window * XFocusChangeEvent) -> C_Void>>);;

def_C_fun("XFocusChangeEvent_display", <:Caml:Type<(XFocusChangeEvent) -> Display>>);;

def_C_fun("set_XFocusChangeEvent_display", <:Caml:Type<(Display * XFocusChangeEvent) -> C_Void>>);;

def_C_fun("XFocusChangeEvent_send_event", <:Caml:Type<(XFocusChangeEvent) -> C_Int>>);;

def_C_fun("set_XFocusChangeEvent_send_event", <:Caml:Type<(C_Int * XFocusChangeEvent) -> C_Void>>);;

def_C_fun("XFocusChangeEvent_serial", <:Caml:Type<(XFocusChangeEvent) -> C_Long>>);;

def_C_fun("set_XFocusChangeEvent_serial", <:Caml:Type<(C_Long * XFocusChangeEvent) -> C_Void>>);;

def_C_fun("XFocusChangeEvent_type", <:Caml:Type<(XFocusChangeEvent) -> C_Int>>);;

def_C_fun("set_XFocusChangeEvent_type", <:Caml:Type<(C_Int * XFocusChangeEvent) -> C_Void>>);;

type XFocusInEvent == XFocusChangeEvent;;
type XFocusOutEvent == XFocusChangeEvent;;
type XKeymapEvent;;
def_C_fun("alloc_XKeymapEvent", <:Caml:Type<(C_Void) -> XKeymapEvent>>);;

def_C_fun("free_XKeymapEvent", <:Caml:Type<(XKeymapEvent) -> C_Void>>);;

def_C_fun("XKeymapEvent_key_vector_el", <:Caml:Type<(XKeymapEvent * C_Int) -> C_Char>>);;

def_C_fun("set_XKeymapEvent_key_vector_el", <:Caml:Type<(C_Char * XKeymapEvent * C_Int) -> C_Void>>);;

def_C_fun("XKeymapEvent_window", <:Caml:Type<(XKeymapEvent) -> Window>>);;

def_C_fun("set_XKeymapEvent_window", <:Caml:Type<(Window * XKeymapEvent) -> C_Void>>);;

def_C_fun("XKeymapEvent_display", <:Caml:Type<(XKeymapEvent) -> Display>>);;

def_C_fun("set_XKeymapEvent_display", <:Caml:Type<(Display * XKeymapEvent) -> C_Void>>);;

def_C_fun("XKeymapEvent_send_event", <:Caml:Type<(XKeymapEvent) -> C_Int>>);;

def_C_fun("set_XKeymapEvent_send_event", <:Caml:Type<(C_Int * XKeymapEvent) -> C_Void>>);;

def_C_fun("XKeymapEvent_serial", <:Caml:Type<(XKeymapEvent) -> C_Long>>);;

def_C_fun("set_XKeymapEvent_serial", <:Caml:Type<(C_Long * XKeymapEvent) -> C_Void>>);;

def_C_fun("XKeymapEvent_type", <:Caml:Type<(XKeymapEvent) -> C_Int>>);;

def_C_fun("set_XKeymapEvent_type", <:Caml:Type<(C_Int * XKeymapEvent) -> C_Void>>);;
*)
type XExposeEvent;;
(*
def_C_fun("alloc_XExposeEvent", <:Caml:Type<(C_Void) -> XExposeEvent>>);;

def_C_fun("free_XExposeEvent", <:Caml:Type<(XExposeEvent) -> C_Void>>);;

def_C_fun("XExposeEvent_count", <:Caml:Type<(XExposeEvent) -> C_Int>>);;

def_C_fun("set_XExposeEvent_count", <:Caml:Type<(C_Int * XExposeEvent) -> C_Void>>);;
*)
def_C_fun("XExposeEvent_height", <:Caml:Type<(XExposeEvent) -> C_Int>>);;
(*
def_C_fun("set_XExposeEvent_height", <:Caml:Type<(C_Int * XExposeEvent) -> C_Void>>);;
*)
def_C_fun("XExposeEvent_width", <:Caml:Type<(XExposeEvent) -> C_Int>>);;
(*
def_C_fun("set_XExposeEvent_width", <:Caml:Type<(C_Int * XExposeEvent) -> C_Void>>);;
*)
def_C_fun("XExposeEvent_y", <:Caml:Type<(XExposeEvent) -> C_Int>>);;
(*
def_C_fun("set_XExposeEvent_y", <:Caml:Type<(C_Int * XExposeEvent) -> C_Void>>);;
*)
def_C_fun("XExposeEvent_x", <:Caml:Type<(XExposeEvent) -> C_Int>>);;
(*
def_C_fun("set_XExposeEvent_x", <:Caml:Type<(C_Int * XExposeEvent) -> C_Void>>);;

def_C_fun("XExposeEvent_window", <:Caml:Type<(XExposeEvent) -> Window>>);;

def_C_fun("set_XExposeEvent_window", <:Caml:Type<(Window * XExposeEvent) -> C_Void>>);;

def_C_fun("XExposeEvent_display", <:Caml:Type<(XExposeEvent) -> Display>>);;

def_C_fun("set_XExposeEvent_display", <:Caml:Type<(Display * XExposeEvent) -> C_Void>>);;

def_C_fun("XExposeEvent_send_event", <:Caml:Type<(XExposeEvent) -> C_Int>>);;

def_C_fun("set_XExposeEvent_send_event", <:Caml:Type<(C_Int * XExposeEvent) -> C_Void>>);;

def_C_fun("XExposeEvent_serial", <:Caml:Type<(XExposeEvent) -> C_Long>>);;

def_C_fun("set_XExposeEvent_serial", <:Caml:Type<(C_Long * XExposeEvent) -> C_Void>>);;

def_C_fun("XExposeEvent_type", <:Caml:Type<(XExposeEvent) -> C_Int>>);;

def_C_fun("set_XExposeEvent_type", <:Caml:Type<(C_Int * XExposeEvent) -> C_Void>>);;
*)
type XGraphicsExposeEvent;;
(*
def_C_fun("alloc_XGraphicsExposeEvent", <:Caml:Type<(C_Void) -> XGraphicsExposeEvent>>);;

def_C_fun("free_XGraphicsExposeEvent", <:Caml:Type<(XGraphicsExposeEvent) -> C_Void>>);;

def_C_fun("XGraphicsExposeEvent_minor_code", <:Caml:Type<(XGraphicsExposeEvent) -> C_Int>>);;

def_C_fun("set_XGraphicsExposeEvent_minor_code", <:Caml:Type<(C_Int * XGraphicsExposeEvent) -> C_Void>>);;

def_C_fun("XGraphicsExposeEvent_major_code", <:Caml:Type<(XGraphicsExposeEvent) -> C_Int>>);;

def_C_fun("set_XGraphicsExposeEvent_major_code", <:Caml:Type<(C_Int * XGraphicsExposeEvent) -> C_Void>>);;
*)
def_C_fun("XGraphicsExposeEvent_count", <:Caml:Type<(XGraphicsExposeEvent) -> C_Int>>);;
(*
def_C_fun("set_XGraphicsExposeEvent_count", <:Caml:Type<(C_Int * XGraphicsExposeEvent) -> C_Void>>);;
*)
def_C_fun("XGraphicsExposeEvent_height", <:Caml:Type<(XGraphicsExposeEvent) -> C_Int>>);;
(*
def_C_fun("set_XGraphicsExposeEvent_height", <:Caml:Type<(C_Int * XGraphicsExposeEvent) -> C_Void>>);;
*)
def_C_fun("XGraphicsExposeEvent_width", <:Caml:Type<(XGraphicsExposeEvent) -> C_Int>>);;
(*
def_C_fun("set_XGraphicsExposeEvent_width", <:Caml:Type<(C_Int * XGraphicsExposeEvent) -> C_Void>>);;
*)
def_C_fun("XGraphicsExposeEvent_y", <:Caml:Type<(XGraphicsExposeEvent) -> C_Int>>);;
(*
def_C_fun("set_XGraphicsExposeEvent_y", <:Caml:Type<(C_Int * XGraphicsExposeEvent) -> C_Void>>);;
*)
def_C_fun("XGraphicsExposeEvent_x", <:Caml:Type<(XGraphicsExposeEvent) -> C_Int>>);;
(*
def_C_fun("set_XGraphicsExposeEvent_x", <:Caml:Type<(C_Int * XGraphicsExposeEvent) -> C_Void>>);;

def_C_fun("XGraphicsExposeEvent_drawable", <:Caml:Type<(XGraphicsExposeEvent) -> Drawable>>);;

def_C_fun("set_XGraphicsExposeEvent_drawable", <:Caml:Type<(Drawable * XGraphicsExposeEvent) -> C_Void>>);;

def_C_fun("XGraphicsExposeEvent_display", <:Caml:Type<(XGraphicsExposeEvent) -> Display>>);;

def_C_fun("set_XGraphicsExposeEvent_display", <:Caml:Type<(Display * XGraphicsExposeEvent) -> C_Void>>);;

def_C_fun("XGraphicsExposeEvent_send_event", <:Caml:Type<(XGraphicsExposeEvent) -> C_Int>>);;

def_C_fun("set_XGraphicsExposeEvent_send_event", <:Caml:Type<(C_Int * XGraphicsExposeEvent) -> C_Void>>);;

def_C_fun("XGraphicsExposeEvent_serial", <:Caml:Type<(XGraphicsExposeEvent) -> C_Long>>);;

def_C_fun("set_XGraphicsExposeEvent_serial", <:Caml:Type<(C_Long * XGraphicsExposeEvent) -> C_Void>>);;

def_C_fun("XGraphicsExposeEvent_type", <:Caml:Type<(XGraphicsExposeEvent) -> C_Int>>);;

def_C_fun("set_XGraphicsExposeEvent_type", <:Caml:Type<(C_Int * XGraphicsExposeEvent) -> C_Void>>);;

type XNoExposeEvent;;
def_C_fun("alloc_XNoExposeEvent", <:Caml:Type<(C_Void) -> XNoExposeEvent>>);;

def_C_fun("free_XNoExposeEvent", <:Caml:Type<(XNoExposeEvent) -> C_Void>>);;

def_C_fun("XNoExposeEvent_minor_code", <:Caml:Type<(XNoExposeEvent) -> C_Int>>);;

def_C_fun("set_XNoExposeEvent_minor_code", <:Caml:Type<(C_Int * XNoExposeEvent) -> C_Void>>);;

def_C_fun("XNoExposeEvent_major_code", <:Caml:Type<(XNoExposeEvent) -> C_Int>>);;

def_C_fun("set_XNoExposeEvent_major_code", <:Caml:Type<(C_Int * XNoExposeEvent) -> C_Void>>);;

def_C_fun("XNoExposeEvent_drawable", <:Caml:Type<(XNoExposeEvent) -> Drawable>>);;

def_C_fun("set_XNoExposeEvent_drawable", <:Caml:Type<(Drawable * XNoExposeEvent) -> C_Void>>);;

def_C_fun("XNoExposeEvent_display", <:Caml:Type<(XNoExposeEvent) -> Display>>);;

def_C_fun("set_XNoExposeEvent_display", <:Caml:Type<(Display * XNoExposeEvent) -> C_Void>>);;

def_C_fun("XNoExposeEvent_send_event", <:Caml:Type<(XNoExposeEvent) -> C_Int>>);;

def_C_fun("set_XNoExposeEvent_send_event", <:Caml:Type<(C_Int * XNoExposeEvent) -> C_Void>>);;

def_C_fun("XNoExposeEvent_serial", <:Caml:Type<(XNoExposeEvent) -> C_Long>>);;

def_C_fun("set_XNoExposeEvent_serial", <:Caml:Type<(C_Long * XNoExposeEvent) -> C_Void>>);;

def_C_fun("XNoExposeEvent_type", <:Caml:Type<(XNoExposeEvent) -> C_Int>>);;

def_C_fun("set_XNoExposeEvent_type", <:Caml:Type<(C_Int * XNoExposeEvent) -> C_Void>>);;

type XVisibilityEvent;;
def_C_fun("alloc_XVisibilityEvent", <:Caml:Type<(C_Void) -> XVisibilityEvent>>);;

def_C_fun("free_XVisibilityEvent", <:Caml:Type<(XVisibilityEvent) -> C_Void>>);;

def_C_fun("XVisibilityEvent_state", <:Caml:Type<(XVisibilityEvent) -> C_Int>>);;

def_C_fun("set_XVisibilityEvent_state", <:Caml:Type<(C_Int * XVisibilityEvent) -> C_Void>>);;

def_C_fun("XVisibilityEvent_window", <:Caml:Type<(XVisibilityEvent) -> Window>>);;

def_C_fun("set_XVisibilityEvent_window", <:Caml:Type<(Window * XVisibilityEvent) -> C_Void>>);;

def_C_fun("XVisibilityEvent_display", <:Caml:Type<(XVisibilityEvent) -> Display>>);;

def_C_fun("set_XVisibilityEvent_display", <:Caml:Type<(Display * XVisibilityEvent) -> C_Void>>);;

def_C_fun("XVisibilityEvent_send_event", <:Caml:Type<(XVisibilityEvent) -> C_Int>>);;

def_C_fun("set_XVisibilityEvent_send_event", <:Caml:Type<(C_Int * XVisibilityEvent) -> C_Void>>);;

def_C_fun("XVisibilityEvent_serial", <:Caml:Type<(XVisibilityEvent) -> C_Long>>);;

def_C_fun("set_XVisibilityEvent_serial", <:Caml:Type<(C_Long * XVisibilityEvent) -> C_Void>>);;

def_C_fun("XVisibilityEvent_type", <:Caml:Type<(XVisibilityEvent) -> C_Int>>);;

def_C_fun("set_XVisibilityEvent_type", <:Caml:Type<(C_Int * XVisibilityEvent) -> C_Void>>);;

type XCreateWindowEvent;;
def_C_fun("alloc_XCreateWindowEvent", <:Caml:Type<(C_Void) -> XCreateWindowEvent>>);;

def_C_fun("free_XCreateWindowEvent", <:Caml:Type<(XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_override_redirect", <:Caml:Type<(XCreateWindowEvent) -> C_Int>>);;

def_C_fun("set_XCreateWindowEvent_override_redirect", <:Caml:Type<(C_Int * XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_border_width", <:Caml:Type<(XCreateWindowEvent) -> C_Int>>);;

def_C_fun("set_XCreateWindowEvent_border_width", <:Caml:Type<(C_Int * XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_height", <:Caml:Type<(XCreateWindowEvent) -> C_Int>>);;

def_C_fun("set_XCreateWindowEvent_height", <:Caml:Type<(C_Int * XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_width", <:Caml:Type<(XCreateWindowEvent) -> C_Int>>);;

def_C_fun("set_XCreateWindowEvent_width", <:Caml:Type<(C_Int * XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_y", <:Caml:Type<(XCreateWindowEvent) -> C_Int>>);;

def_C_fun("set_XCreateWindowEvent_y", <:Caml:Type<(C_Int * XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_x", <:Caml:Type<(XCreateWindowEvent) -> C_Int>>);;

def_C_fun("set_XCreateWindowEvent_x", <:Caml:Type<(C_Int * XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_window", <:Caml:Type<(XCreateWindowEvent) -> Window>>);;

def_C_fun("set_XCreateWindowEvent_window", <:Caml:Type<(Window * XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_parent", <:Caml:Type<(XCreateWindowEvent) -> Window>>);;

def_C_fun("set_XCreateWindowEvent_parent", <:Caml:Type<(Window * XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_display", <:Caml:Type<(XCreateWindowEvent) -> Display>>);;

def_C_fun("set_XCreateWindowEvent_display", <:Caml:Type<(Display * XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_send_event", <:Caml:Type<(XCreateWindowEvent) -> C_Int>>);;

def_C_fun("set_XCreateWindowEvent_send_event", <:Caml:Type<(C_Int * XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_serial", <:Caml:Type<(XCreateWindowEvent) -> C_Long>>);;

def_C_fun("set_XCreateWindowEvent_serial", <:Caml:Type<(C_Long * XCreateWindowEvent) -> C_Void>>);;

def_C_fun("XCreateWindowEvent_type", <:Caml:Type<(XCreateWindowEvent) -> C_Int>>);;

def_C_fun("set_XCreateWindowEvent_type", <:Caml:Type<(C_Int * XCreateWindowEvent) -> C_Void>>);;

type XDestroyWindowEvent;;
def_C_fun("alloc_XDestroyWindowEvent", <:Caml:Type<(C_Void) -> XDestroyWindowEvent>>);;

def_C_fun("free_XDestroyWindowEvent", <:Caml:Type<(XDestroyWindowEvent) -> C_Void>>);;

def_C_fun("XDestroyWindowEvent_window", <:Caml:Type<(XDestroyWindowEvent) -> Window>>);;

def_C_fun("set_XDestroyWindowEvent_window", <:Caml:Type<(Window * XDestroyWindowEvent) -> C_Void>>);;

def_C_fun("XDestroyWindowEvent_event", <:Caml:Type<(XDestroyWindowEvent) -> Window>>);;

def_C_fun("set_XDestroyWindowEvent_event", <:Caml:Type<(Window * XDestroyWindowEvent) -> C_Void>>);;

def_C_fun("XDestroyWindowEvent_display", <:Caml:Type<(XDestroyWindowEvent) -> Display>>);;

def_C_fun("set_XDestroyWindowEvent_display", <:Caml:Type<(Display * XDestroyWindowEvent) -> C_Void>>);;

def_C_fun("XDestroyWindowEvent_send_event", <:Caml:Type<(XDestroyWindowEvent) -> C_Int>>);;

def_C_fun("set_XDestroyWindowEvent_send_event", <:Caml:Type<(C_Int * XDestroyWindowEvent) -> C_Void>>);;

def_C_fun("XDestroyWindowEvent_serial", <:Caml:Type<(XDestroyWindowEvent) -> C_Long>>);;

def_C_fun("set_XDestroyWindowEvent_serial", <:Caml:Type<(C_Long * XDestroyWindowEvent) -> C_Void>>);;

def_C_fun("XDestroyWindowEvent_type", <:Caml:Type<(XDestroyWindowEvent) -> C_Int>>);;

def_C_fun("set_XDestroyWindowEvent_type", <:Caml:Type<(C_Int * XDestroyWindowEvent) -> C_Void>>);;

type XUnmapEvent;;
def_C_fun("alloc_XUnmapEvent", <:Caml:Type<(C_Void) -> XUnmapEvent>>);;

def_C_fun("free_XUnmapEvent", <:Caml:Type<(XUnmapEvent) -> C_Void>>);;

def_C_fun("XUnmapEvent_from_configure", <:Caml:Type<(XUnmapEvent) -> C_Int>>);;

def_C_fun("set_XUnmapEvent_from_configure", <:Caml:Type<(C_Int * XUnmapEvent) -> C_Void>>);;

def_C_fun("XUnmapEvent_window", <:Caml:Type<(XUnmapEvent) -> Window>>);;

def_C_fun("set_XUnmapEvent_window", <:Caml:Type<(Window * XUnmapEvent) -> C_Void>>);;

def_C_fun("XUnmapEvent_event", <:Caml:Type<(XUnmapEvent) -> Window>>);;

def_C_fun("set_XUnmapEvent_event", <:Caml:Type<(Window * XUnmapEvent) -> C_Void>>);;

def_C_fun("XUnmapEvent_display", <:Caml:Type<(XUnmapEvent) -> Display>>);;

def_C_fun("set_XUnmapEvent_display", <:Caml:Type<(Display * XUnmapEvent) -> C_Void>>);;

def_C_fun("XUnmapEvent_send_event", <:Caml:Type<(XUnmapEvent) -> C_Int>>);;

def_C_fun("set_XUnmapEvent_send_event", <:Caml:Type<(C_Int * XUnmapEvent) -> C_Void>>);;

def_C_fun("XUnmapEvent_serial", <:Caml:Type<(XUnmapEvent) -> C_Long>>);;

def_C_fun("set_XUnmapEvent_serial", <:Caml:Type<(C_Long * XUnmapEvent) -> C_Void>>);;

def_C_fun("XUnmapEvent_type", <:Caml:Type<(XUnmapEvent) -> C_Int>>);;

def_C_fun("set_XUnmapEvent_type", <:Caml:Type<(C_Int * XUnmapEvent) -> C_Void>>);;

type XMapEvent;;
def_C_fun("alloc_XMapEvent", <:Caml:Type<(C_Void) -> XMapEvent>>);;

def_C_fun("free_XMapEvent", <:Caml:Type<(XMapEvent) -> C_Void>>);;

def_C_fun("XMapEvent_override_redirect", <:Caml:Type<(XMapEvent) -> C_Int>>);;

def_C_fun("set_XMapEvent_override_redirect", <:Caml:Type<(C_Int * XMapEvent) -> C_Void>>);;

def_C_fun("XMapEvent_window", <:Caml:Type<(XMapEvent) -> Window>>);;

def_C_fun("set_XMapEvent_window", <:Caml:Type<(Window * XMapEvent) -> C_Void>>);;

def_C_fun("XMapEvent_event", <:Caml:Type<(XMapEvent) -> Window>>);;

def_C_fun("set_XMapEvent_event", <:Caml:Type<(Window * XMapEvent) -> C_Void>>);;

def_C_fun("XMapEvent_display", <:Caml:Type<(XMapEvent) -> Display>>);;

def_C_fun("set_XMapEvent_display", <:Caml:Type<(Display * XMapEvent) -> C_Void>>);;

def_C_fun("XMapEvent_send_event", <:Caml:Type<(XMapEvent) -> C_Int>>);;

def_C_fun("set_XMapEvent_send_event", <:Caml:Type<(C_Int * XMapEvent) -> C_Void>>);;

def_C_fun("XMapEvent_serial", <:Caml:Type<(XMapEvent) -> C_Long>>);;

def_C_fun("set_XMapEvent_serial", <:Caml:Type<(C_Long * XMapEvent) -> C_Void>>);;

def_C_fun("XMapEvent_type", <:Caml:Type<(XMapEvent) -> C_Int>>);;

def_C_fun("set_XMapEvent_type", <:Caml:Type<(C_Int * XMapEvent) -> C_Void>>);;

type XMapRequestEvent;;
def_C_fun("alloc_XMapRequestEvent", <:Caml:Type<(C_Void) -> XMapRequestEvent>>);;

def_C_fun("free_XMapRequestEvent", <:Caml:Type<(XMapRequestEvent) -> C_Void>>);;

def_C_fun("XMapRequestEvent_window", <:Caml:Type<(XMapRequestEvent) -> Window>>);;

def_C_fun("set_XMapRequestEvent_window", <:Caml:Type<(Window * XMapRequestEvent) -> C_Void>>);;

def_C_fun("XMapRequestEvent_parent", <:Caml:Type<(XMapRequestEvent) -> Window>>);;

def_C_fun("set_XMapRequestEvent_parent", <:Caml:Type<(Window * XMapRequestEvent) -> C_Void>>);;

def_C_fun("XMapRequestEvent_display", <:Caml:Type<(XMapRequestEvent) -> Display>>);;

def_C_fun("set_XMapRequestEvent_display", <:Caml:Type<(Display * XMapRequestEvent) -> C_Void>>);;

def_C_fun("XMapRequestEvent_send_event", <:Caml:Type<(XMapRequestEvent) -> C_Int>>);;

def_C_fun("set_XMapRequestEvent_send_event", <:Caml:Type<(C_Int * XMapRequestEvent) -> C_Void>>);;

def_C_fun("XMapRequestEvent_serial", <:Caml:Type<(XMapRequestEvent) -> C_Long>>);;

def_C_fun("set_XMapRequestEvent_serial", <:Caml:Type<(C_Long * XMapRequestEvent) -> C_Void>>);;

def_C_fun("XMapRequestEvent_type", <:Caml:Type<(XMapRequestEvent) -> C_Int>>);;

def_C_fun("set_XMapRequestEvent_type", <:Caml:Type<(C_Int * XMapRequestEvent) -> C_Void>>);;

type XReparentEvent;;
def_C_fun("alloc_XReparentEvent", <:Caml:Type<(C_Void) -> XReparentEvent>>);;

def_C_fun("free_XReparentEvent", <:Caml:Type<(XReparentEvent) -> C_Void>>);;

def_C_fun("XReparentEvent_override_redirect", <:Caml:Type<(XReparentEvent) -> C_Int>>);;

def_C_fun("set_XReparentEvent_override_redirect", <:Caml:Type<(C_Int * XReparentEvent) -> C_Void>>);;

def_C_fun("XReparentEvent_y", <:Caml:Type<(XReparentEvent) -> C_Int>>);;

def_C_fun("set_XReparentEvent_y", <:Caml:Type<(C_Int * XReparentEvent) -> C_Void>>);;

def_C_fun("XReparentEvent_x", <:Caml:Type<(XReparentEvent) -> C_Int>>);;

def_C_fun("set_XReparentEvent_x", <:Caml:Type<(C_Int * XReparentEvent) -> C_Void>>);;

def_C_fun("XReparentEvent_parent", <:Caml:Type<(XReparentEvent) -> Window>>);;

def_C_fun("set_XReparentEvent_parent", <:Caml:Type<(Window * XReparentEvent) -> C_Void>>);;

def_C_fun("XReparentEvent_window", <:Caml:Type<(XReparentEvent) -> Window>>);;

def_C_fun("set_XReparentEvent_window", <:Caml:Type<(Window * XReparentEvent) -> C_Void>>);;

def_C_fun("XReparentEvent_event", <:Caml:Type<(XReparentEvent) -> Window>>);;

def_C_fun("set_XReparentEvent_event", <:Caml:Type<(Window * XReparentEvent) -> C_Void>>);;

def_C_fun("XReparentEvent_display", <:Caml:Type<(XReparentEvent) -> Display>>);;

def_C_fun("set_XReparentEvent_display", <:Caml:Type<(Display * XReparentEvent) -> C_Void>>);;

def_C_fun("XReparentEvent_send_event", <:Caml:Type<(XReparentEvent) -> C_Int>>);;

def_C_fun("set_XReparentEvent_send_event", <:Caml:Type<(C_Int * XReparentEvent) -> C_Void>>);;

def_C_fun("XReparentEvent_serial", <:Caml:Type<(XReparentEvent) -> C_Long>>);;

def_C_fun("set_XReparentEvent_serial", <:Caml:Type<(C_Long * XReparentEvent) -> C_Void>>);;

def_C_fun("XReparentEvent_type", <:Caml:Type<(XReparentEvent) -> C_Int>>);;

def_C_fun("set_XReparentEvent_type", <:Caml:Type<(C_Int * XReparentEvent) -> C_Void>>);;
*)
type XConfigureEvent;;
(*
def_C_fun("alloc_XConfigureEvent", <:Caml:Type<(C_Void) -> XConfigureEvent>>);;

def_C_fun("free_XConfigureEvent", <:Caml:Type<(XConfigureEvent) -> C_Void>>);;

def_C_fun("XConfigureEvent_override_redirect", <:Caml:Type<(XConfigureEvent) -> C_Int>>);;

def_C_fun("set_XConfigureEvent_override_redirect", <:Caml:Type<(C_Int * XConfigureEvent) -> C_Void>>);;

def_C_fun("XConfigureEvent_above", <:Caml:Type<(XConfigureEvent) -> Window>>);;

def_C_fun("set_XConfigureEvent_above", <:Caml:Type<(Window * XConfigureEvent) -> C_Void>>);;

def_C_fun("XConfigureEvent_border_width", <:Caml:Type<(XConfigureEvent) -> C_Int>>);;

def_C_fun("set_XConfigureEvent_border_width", <:Caml:Type<(C_Int * XConfigureEvent) -> C_Void>>);;
*)
def_C_fun("XConfigureEvent_height", <:Caml:Type<(XConfigureEvent) -> C_Int>>);;
(*
def_C_fun("set_XConfigureEvent_height", <:Caml:Type<(C_Int * XConfigureEvent) -> C_Void>>);;
*)
def_C_fun("XConfigureEvent_width", <:Caml:Type<(XConfigureEvent) -> C_Int>>);;
(*
def_C_fun("set_XConfigureEvent_width", <:Caml:Type<(C_Int * XConfigureEvent) -> C_Void>>);;
*)
def_C_fun("XConfigureEvent_y", <:Caml:Type<(XConfigureEvent) -> C_Int>>);;
(*
def_C_fun("set_XConfigureEvent_y", <:Caml:Type<(C_Int * XConfigureEvent) -> C_Void>>);;
*)
def_C_fun("XConfigureEvent_x", <:Caml:Type<(XConfigureEvent) -> C_Int>>);;
(*
def_C_fun("set_XConfigureEvent_x", <:Caml:Type<(C_Int * XConfigureEvent) -> C_Void>>);;

def_C_fun("XConfigureEvent_window", <:Caml:Type<(XConfigureEvent) -> Window>>);;

def_C_fun("set_XConfigureEvent_window", <:Caml:Type<(Window * XConfigureEvent) -> C_Void>>);;

def_C_fun("XConfigureEvent_event", <:Caml:Type<(XConfigureEvent) -> Window>>);;

def_C_fun("set_XConfigureEvent_event", <:Caml:Type<(Window * XConfigureEvent) -> C_Void>>);;

def_C_fun("XConfigureEvent_display", <:Caml:Type<(XConfigureEvent) -> Display>>);;

def_C_fun("set_XConfigureEvent_display", <:Caml:Type<(Display * XConfigureEvent) -> C_Void>>);;

def_C_fun("XConfigureEvent_send_event", <:Caml:Type<(XConfigureEvent) -> C_Int>>);;

def_C_fun("set_XConfigureEvent_send_event", <:Caml:Type<(C_Int * XConfigureEvent) -> C_Void>>);;

def_C_fun("XConfigureEvent_serial", <:Caml:Type<(XConfigureEvent) -> C_Long>>);;

def_C_fun("set_XConfigureEvent_serial", <:Caml:Type<(C_Long * XConfigureEvent) -> C_Void>>);;

def_C_fun("XConfigureEvent_type", <:Caml:Type<(XConfigureEvent) -> C_Int>>);;

def_C_fun("set_XConfigureEvent_type", <:Caml:Type<(C_Int * XConfigureEvent) -> C_Void>>);;

type XGravityEvent;;
def_C_fun("alloc_XGravityEvent", <:Caml:Type<(C_Void) -> XGravityEvent>>);;

def_C_fun("free_XGravityEvent", <:Caml:Type<(XGravityEvent) -> C_Void>>);;

def_C_fun("XGravityEvent_y", <:Caml:Type<(XGravityEvent) -> C_Int>>);;

def_C_fun("set_XGravityEvent_y", <:Caml:Type<(C_Int * XGravityEvent) -> C_Void>>);;

def_C_fun("XGravityEvent_x", <:Caml:Type<(XGravityEvent) -> C_Int>>);;

def_C_fun("set_XGravityEvent_x", <:Caml:Type<(C_Int * XGravityEvent) -> C_Void>>);;

def_C_fun("XGravityEvent_window", <:Caml:Type<(XGravityEvent) -> Window>>);;

def_C_fun("set_XGravityEvent_window", <:Caml:Type<(Window * XGravityEvent) -> C_Void>>);;

def_C_fun("XGravityEvent_event", <:Caml:Type<(XGravityEvent) -> Window>>);;

def_C_fun("set_XGravityEvent_event", <:Caml:Type<(Window * XGravityEvent) -> C_Void>>);;

def_C_fun("XGravityEvent_display", <:Caml:Type<(XGravityEvent) -> Display>>);;

def_C_fun("set_XGravityEvent_display", <:Caml:Type<(Display * XGravityEvent) -> C_Void>>);;

def_C_fun("XGravityEvent_send_event", <:Caml:Type<(XGravityEvent) -> C_Int>>);;

def_C_fun("set_XGravityEvent_send_event", <:Caml:Type<(C_Int * XGravityEvent) -> C_Void>>);;

def_C_fun("XGravityEvent_serial", <:Caml:Type<(XGravityEvent) -> C_Long>>);;

def_C_fun("set_XGravityEvent_serial", <:Caml:Type<(C_Long * XGravityEvent) -> C_Void>>);;

def_C_fun("XGravityEvent_type", <:Caml:Type<(XGravityEvent) -> C_Int>>);;

def_C_fun("set_XGravityEvent_type", <:Caml:Type<(C_Int * XGravityEvent) -> C_Void>>);;

type XResizeRequestEvent;;
def_C_fun("alloc_XResizeRequestEvent", <:Caml:Type<(C_Void) -> XResizeRequestEvent>>);;

def_C_fun("free_XResizeRequestEvent", <:Caml:Type<(XResizeRequestEvent) -> C_Void>>);;

def_C_fun("XResizeRequestEvent_height", <:Caml:Type<(XResizeRequestEvent) -> C_Int>>);;

def_C_fun("set_XResizeRequestEvent_height", <:Caml:Type<(C_Int * XResizeRequestEvent) -> C_Void>>);;

def_C_fun("XResizeRequestEvent_width", <:Caml:Type<(XResizeRequestEvent) -> C_Int>>);;

def_C_fun("set_XResizeRequestEvent_width", <:Caml:Type<(C_Int * XResizeRequestEvent) -> C_Void>>);;

def_C_fun("XResizeRequestEvent_window", <:Caml:Type<(XResizeRequestEvent) -> Window>>);;

def_C_fun("set_XResizeRequestEvent_window", <:Caml:Type<(Window * XResizeRequestEvent) -> C_Void>>);;

def_C_fun("XResizeRequestEvent_display", <:Caml:Type<(XResizeRequestEvent) -> Display>>);;

def_C_fun("set_XResizeRequestEvent_display", <:Caml:Type<(Display * XResizeRequestEvent) -> C_Void>>);;

def_C_fun("XResizeRequestEvent_send_event", <:Caml:Type<(XResizeRequestEvent) -> C_Int>>);;

def_C_fun("set_XResizeRequestEvent_send_event", <:Caml:Type<(C_Int * XResizeRequestEvent) -> C_Void>>);;

def_C_fun("XResizeRequestEvent_serial", <:Caml:Type<(XResizeRequestEvent) -> C_Long>>);;

def_C_fun("set_XResizeRequestEvent_serial", <:Caml:Type<(C_Long * XResizeRequestEvent) -> C_Void>>);;

def_C_fun("XResizeRequestEvent_type", <:Caml:Type<(XResizeRequestEvent) -> C_Int>>);;

def_C_fun("set_XResizeRequestEvent_type", <:Caml:Type<(C_Int * XResizeRequestEvent) -> C_Void>>);;

type XConfigureRequestEvent;;
def_C_fun("alloc_XConfigureRequestEvent", <:Caml:Type<(C_Void) -> XConfigureRequestEvent>>);;

def_C_fun("free_XConfigureRequestEvent", <:Caml:Type<(XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_value_mask", <:Caml:Type<(XConfigureRequestEvent) -> C_Long>>);;

def_C_fun("set_XConfigureRequestEvent_value_mask", <:Caml:Type<(C_Long * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_detail", <:Caml:Type<(XConfigureRequestEvent) -> C_Int>>);;

def_C_fun("set_XConfigureRequestEvent_detail", <:Caml:Type<(C_Int * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_above", <:Caml:Type<(XConfigureRequestEvent) -> Window>>);;

def_C_fun("set_XConfigureRequestEvent_above", <:Caml:Type<(Window * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_border_width", <:Caml:Type<(XConfigureRequestEvent) -> C_Int>>);;

def_C_fun("set_XConfigureRequestEvent_border_width", <:Caml:Type<(C_Int * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_height", <:Caml:Type<(XConfigureRequestEvent) -> C_Int>>);;

def_C_fun("set_XConfigureRequestEvent_height", <:Caml:Type<(C_Int * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_width", <:Caml:Type<(XConfigureRequestEvent) -> C_Int>>);;

def_C_fun("set_XConfigureRequestEvent_width", <:Caml:Type<(C_Int * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_y", <:Caml:Type<(XConfigureRequestEvent) -> C_Int>>);;

def_C_fun("set_XConfigureRequestEvent_y", <:Caml:Type<(C_Int * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_x", <:Caml:Type<(XConfigureRequestEvent) -> C_Int>>);;

def_C_fun("set_XConfigureRequestEvent_x", <:Caml:Type<(C_Int * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_window", <:Caml:Type<(XConfigureRequestEvent) -> Window>>);;

def_C_fun("set_XConfigureRequestEvent_window", <:Caml:Type<(Window * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_parent", <:Caml:Type<(XConfigureRequestEvent) -> Window>>);;

def_C_fun("set_XConfigureRequestEvent_parent", <:Caml:Type<(Window * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_display", <:Caml:Type<(XConfigureRequestEvent) -> Display>>);;

def_C_fun("set_XConfigureRequestEvent_display", <:Caml:Type<(Display * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_send_event", <:Caml:Type<(XConfigureRequestEvent) -> C_Int>>);;

def_C_fun("set_XConfigureRequestEvent_send_event", <:Caml:Type<(C_Int * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_serial", <:Caml:Type<(XConfigureRequestEvent) -> C_Long>>);;

def_C_fun("set_XConfigureRequestEvent_serial", <:Caml:Type<(C_Long * XConfigureRequestEvent) -> C_Void>>);;

def_C_fun("XConfigureRequestEvent_type", <:Caml:Type<(XConfigureRequestEvent) -> C_Int>>);;

def_C_fun("set_XConfigureRequestEvent_type", <:Caml:Type<(C_Int * XConfigureRequestEvent) -> C_Void>>);;

type XCirculateEvent;;
def_C_fun("alloc_XCirculateEvent", <:Caml:Type<(C_Void) -> XCirculateEvent>>);;

def_C_fun("free_XCirculateEvent", <:Caml:Type<(XCirculateEvent) -> C_Void>>);;

def_C_fun("XCirculateEvent_place", <:Caml:Type<(XCirculateEvent) -> C_Int>>);;

def_C_fun("set_XCirculateEvent_place", <:Caml:Type<(C_Int * XCirculateEvent) -> C_Void>>);;

def_C_fun("XCirculateEvent_window", <:Caml:Type<(XCirculateEvent) -> Window>>);;

def_C_fun("set_XCirculateEvent_window", <:Caml:Type<(Window * XCirculateEvent) -> C_Void>>);;

def_C_fun("XCirculateEvent_event", <:Caml:Type<(XCirculateEvent) -> Window>>);;

def_C_fun("set_XCirculateEvent_event", <:Caml:Type<(Window * XCirculateEvent) -> C_Void>>);;

def_C_fun("XCirculateEvent_display", <:Caml:Type<(XCirculateEvent) -> Display>>);;

def_C_fun("set_XCirculateEvent_display", <:Caml:Type<(Display * XCirculateEvent) -> C_Void>>);;

def_C_fun("XCirculateEvent_send_event", <:Caml:Type<(XCirculateEvent) -> C_Int>>);;

def_C_fun("set_XCirculateEvent_send_event", <:Caml:Type<(C_Int * XCirculateEvent) -> C_Void>>);;

def_C_fun("XCirculateEvent_serial", <:Caml:Type<(XCirculateEvent) -> C_Long>>);;

def_C_fun("set_XCirculateEvent_serial", <:Caml:Type<(C_Long * XCirculateEvent) -> C_Void>>);;

def_C_fun("XCirculateEvent_type", <:Caml:Type<(XCirculateEvent) -> C_Int>>);;

def_C_fun("set_XCirculateEvent_type", <:Caml:Type<(C_Int * XCirculateEvent) -> C_Void>>);;

type XCirculateRequestEvent;;
def_C_fun("alloc_XCirculateRequestEvent", <:Caml:Type<(C_Void) -> XCirculateRequestEvent>>);;

def_C_fun("free_XCirculateRequestEvent", <:Caml:Type<(XCirculateRequestEvent) -> C_Void>>);;

def_C_fun("XCirculateRequestEvent_place", <:Caml:Type<(XCirculateRequestEvent) -> C_Int>>);;

def_C_fun("set_XCirculateRequestEvent_place", <:Caml:Type<(C_Int * XCirculateRequestEvent) -> C_Void>>);;

def_C_fun("XCirculateRequestEvent_window", <:Caml:Type<(XCirculateRequestEvent) -> Window>>);;

def_C_fun("set_XCirculateRequestEvent_window", <:Caml:Type<(Window * XCirculateRequestEvent) -> C_Void>>);;

def_C_fun("XCirculateRequestEvent_parent", <:Caml:Type<(XCirculateRequestEvent) -> Window>>);;

def_C_fun("set_XCirculateRequestEvent_parent", <:Caml:Type<(Window * XCirculateRequestEvent) -> C_Void>>);;

def_C_fun("XCirculateRequestEvent_display", <:Caml:Type<(XCirculateRequestEvent) -> Display>>);;

def_C_fun("set_XCirculateRequestEvent_display", <:Caml:Type<(Display * XCirculateRequestEvent) -> C_Void>>);;

def_C_fun("XCirculateRequestEvent_send_event", <:Caml:Type<(XCirculateRequestEvent) -> C_Int>>);;

def_C_fun("set_XCirculateRequestEvent_send_event", <:Caml:Type<(C_Int * XCirculateRequestEvent) -> C_Void>>);;

def_C_fun("XCirculateRequestEvent_serial", <:Caml:Type<(XCirculateRequestEvent) -> C_Long>>);;

def_C_fun("set_XCirculateRequestEvent_serial", <:Caml:Type<(C_Long * XCirculateRequestEvent) -> C_Void>>);;

def_C_fun("XCirculateRequestEvent_type", <:Caml:Type<(XCirculateRequestEvent) -> C_Int>>);;

def_C_fun("set_XCirculateRequestEvent_type", <:Caml:Type<(C_Int * XCirculateRequestEvent) -> C_Void>>);;

type XPropertyEvent;;
def_C_fun("alloc_XPropertyEvent", <:Caml:Type<(C_Void) -> XPropertyEvent>>);;

def_C_fun("free_XPropertyEvent", <:Caml:Type<(XPropertyEvent) -> C_Void>>);;

def_C_fun("XPropertyEvent_state", <:Caml:Type<(XPropertyEvent) -> C_Int>>);;

def_C_fun("set_XPropertyEvent_state", <:Caml:Type<(C_Int * XPropertyEvent) -> C_Void>>);;

def_C_fun("XPropertyEvent_time", <:Caml:Type<(XPropertyEvent) -> Time>>);;

def_C_fun("set_XPropertyEvent_time", <:Caml:Type<(Time * XPropertyEvent) -> C_Void>>);;

def_C_fun("XPropertyEvent_atom", <:Caml:Type<(XPropertyEvent) -> Atom>>);;

def_C_fun("set_XPropertyEvent_atom", <:Caml:Type<(Atom * XPropertyEvent) -> C_Void>>);;

def_C_fun("XPropertyEvent_window", <:Caml:Type<(XPropertyEvent) -> Window>>);;

def_C_fun("set_XPropertyEvent_window", <:Caml:Type<(Window * XPropertyEvent) -> C_Void>>);;

def_C_fun("XPropertyEvent_display", <:Caml:Type<(XPropertyEvent) -> Display>>);;

def_C_fun("set_XPropertyEvent_display", <:Caml:Type<(Display * XPropertyEvent) -> C_Void>>);;

def_C_fun("XPropertyEvent_send_event", <:Caml:Type<(XPropertyEvent) -> C_Int>>);;

def_C_fun("set_XPropertyEvent_send_event", <:Caml:Type<(C_Int * XPropertyEvent) -> C_Void>>);;

def_C_fun("XPropertyEvent_serial", <:Caml:Type<(XPropertyEvent) -> C_Long>>);;

def_C_fun("set_XPropertyEvent_serial", <:Caml:Type<(C_Long * XPropertyEvent) -> C_Void>>);;

def_C_fun("XPropertyEvent_type", <:Caml:Type<(XPropertyEvent) -> C_Int>>);;

def_C_fun("set_XPropertyEvent_type", <:Caml:Type<(C_Int * XPropertyEvent) -> C_Void>>);;

type XSelectionClearEvent;;
def_C_fun("alloc_XSelectionClearEvent", <:Caml:Type<(C_Void) -> XSelectionClearEvent>>);;

def_C_fun("free_XSelectionClearEvent", <:Caml:Type<(XSelectionClearEvent) -> C_Void>>);;

def_C_fun("XSelectionClearEvent_time", <:Caml:Type<(XSelectionClearEvent) -> Time>>);;

def_C_fun("set_XSelectionClearEvent_time", <:Caml:Type<(Time * XSelectionClearEvent) -> C_Void>>);;

def_C_fun("XSelectionClearEvent_selection", <:Caml:Type<(XSelectionClearEvent) -> Atom>>);;

def_C_fun("set_XSelectionClearEvent_selection", <:Caml:Type<(Atom * XSelectionClearEvent) -> C_Void>>);;

def_C_fun("XSelectionClearEvent_window", <:Caml:Type<(XSelectionClearEvent) -> Window>>);;

def_C_fun("set_XSelectionClearEvent_window", <:Caml:Type<(Window * XSelectionClearEvent) -> C_Void>>);;

def_C_fun("XSelectionClearEvent_display", <:Caml:Type<(XSelectionClearEvent) -> Display>>);;

def_C_fun("set_XSelectionClearEvent_display", <:Caml:Type<(Display * XSelectionClearEvent) -> C_Void>>);;

def_C_fun("XSelectionClearEvent_send_event", <:Caml:Type<(XSelectionClearEvent) -> C_Int>>);;

def_C_fun("set_XSelectionClearEvent_send_event", <:Caml:Type<(C_Int * XSelectionClearEvent) -> C_Void>>);;

def_C_fun("XSelectionClearEvent_serial", <:Caml:Type<(XSelectionClearEvent) -> C_Long>>);;

def_C_fun("set_XSelectionClearEvent_serial", <:Caml:Type<(C_Long * XSelectionClearEvent) -> C_Void>>);;

def_C_fun("XSelectionClearEvent_type", <:Caml:Type<(XSelectionClearEvent) -> C_Int>>);;

def_C_fun("set_XSelectionClearEvent_type", <:Caml:Type<(C_Int * XSelectionClearEvent) -> C_Void>>);;

type XSelectionRequestEvent;;
def_C_fun("alloc_XSelectionRequestEvent", <:Caml:Type<(C_Void) -> XSelectionRequestEvent>>);;

def_C_fun("free_XSelectionRequestEvent", <:Caml:Type<(XSelectionRequestEvent) -> C_Void>>);;

def_C_fun("XSelectionRequestEvent_time", <:Caml:Type<(XSelectionRequestEvent) -> Time>>);;

def_C_fun("set_XSelectionRequestEvent_time", <:Caml:Type<(Time * XSelectionRequestEvent) -> C_Void>>);;

def_C_fun("XSelectionRequestEvent_property", <:Caml:Type<(XSelectionRequestEvent) -> Atom>>);;

def_C_fun("set_XSelectionRequestEvent_property", <:Caml:Type<(Atom * XSelectionRequestEvent) -> C_Void>>);;

def_C_fun("XSelectionRequestEvent_target", <:Caml:Type<(XSelectionRequestEvent) -> Atom>>);;

def_C_fun("set_XSelectionRequestEvent_target", <:Caml:Type<(Atom * XSelectionRequestEvent) -> C_Void>>);;

def_C_fun("XSelectionRequestEvent_selection", <:Caml:Type<(XSelectionRequestEvent) -> Atom>>);;

def_C_fun("set_XSelectionRequestEvent_selection", <:Caml:Type<(Atom * XSelectionRequestEvent) -> C_Void>>);;

def_C_fun("XSelectionRequestEvent_requestor", <:Caml:Type<(XSelectionRequestEvent) -> Window>>);;

def_C_fun("set_XSelectionRequestEvent_requestor", <:Caml:Type<(Window * XSelectionRequestEvent) -> C_Void>>);;

def_C_fun("XSelectionRequestEvent_owner", <:Caml:Type<(XSelectionRequestEvent) -> Window>>);;

def_C_fun("set_XSelectionRequestEvent_owner", <:Caml:Type<(Window * XSelectionRequestEvent) -> C_Void>>);;

def_C_fun("XSelectionRequestEvent_display", <:Caml:Type<(XSelectionRequestEvent) -> Display>>);;

def_C_fun("set_XSelectionRequestEvent_display", <:Caml:Type<(Display * XSelectionRequestEvent) -> C_Void>>);;

def_C_fun("XSelectionRequestEvent_send_event", <:Caml:Type<(XSelectionRequestEvent) -> C_Int>>);;

def_C_fun("set_XSelectionRequestEvent_send_event", <:Caml:Type<(C_Int * XSelectionRequestEvent) -> C_Void>>);;

def_C_fun("XSelectionRequestEvent_serial", <:Caml:Type<(XSelectionRequestEvent) -> C_Long>>);;

def_C_fun("set_XSelectionRequestEvent_serial", <:Caml:Type<(C_Long * XSelectionRequestEvent) -> C_Void>>);;

def_C_fun("XSelectionRequestEvent_type", <:Caml:Type<(XSelectionRequestEvent) -> C_Int>>);;

def_C_fun("set_XSelectionRequestEvent_type", <:Caml:Type<(C_Int * XSelectionRequestEvent) -> C_Void>>);;

type XSelectionEvent;;
def_C_fun("alloc_XSelectionEvent", <:Caml:Type<(C_Void) -> XSelectionEvent>>);;

def_C_fun("free_XSelectionEvent", <:Caml:Type<(XSelectionEvent) -> C_Void>>);;

def_C_fun("XSelectionEvent_time", <:Caml:Type<(XSelectionEvent) -> Time>>);;

def_C_fun("set_XSelectionEvent_time", <:Caml:Type<(Time * XSelectionEvent) -> C_Void>>);;

def_C_fun("XSelectionEvent_property", <:Caml:Type<(XSelectionEvent) -> Atom>>);;

def_C_fun("set_XSelectionEvent_property", <:Caml:Type<(Atom * XSelectionEvent) -> C_Void>>);;

def_C_fun("XSelectionEvent_target", <:Caml:Type<(XSelectionEvent) -> Atom>>);;

def_C_fun("set_XSelectionEvent_target", <:Caml:Type<(Atom * XSelectionEvent) -> C_Void>>);;

def_C_fun("XSelectionEvent_selection", <:Caml:Type<(XSelectionEvent) -> Atom>>);;

def_C_fun("set_XSelectionEvent_selection", <:Caml:Type<(Atom * XSelectionEvent) -> C_Void>>);;

def_C_fun("XSelectionEvent_requestor", <:Caml:Type<(XSelectionEvent) -> Window>>);;

def_C_fun("set_XSelectionEvent_requestor", <:Caml:Type<(Window * XSelectionEvent) -> C_Void>>);;

def_C_fun("XSelectionEvent_display", <:Caml:Type<(XSelectionEvent) -> Display>>);;

def_C_fun("set_XSelectionEvent_display", <:Caml:Type<(Display * XSelectionEvent) -> C_Void>>);;

def_C_fun("XSelectionEvent_send_event", <:Caml:Type<(XSelectionEvent) -> C_Int>>);;

def_C_fun("set_XSelectionEvent_send_event", <:Caml:Type<(C_Int * XSelectionEvent) -> C_Void>>);;

def_C_fun("XSelectionEvent_serial", <:Caml:Type<(XSelectionEvent) -> C_Long>>);;

def_C_fun("set_XSelectionEvent_serial", <:Caml:Type<(C_Long * XSelectionEvent) -> C_Void>>);;

def_C_fun("XSelectionEvent_type", <:Caml:Type<(XSelectionEvent) -> C_Int>>);;

def_C_fun("set_XSelectionEvent_type", <:Caml:Type<(C_Int * XSelectionEvent) -> C_Void>>);;

type XColormapEvent;;
def_C_fun("alloc_XColormapEvent", <:Caml:Type<(C_Void) -> XColormapEvent>>);;

def_C_fun("free_XColormapEvent", <:Caml:Type<(XColormapEvent) -> C_Void>>);;

def_C_fun("XColormapEvent_state", <:Caml:Type<(XColormapEvent) -> C_Int>>);;

def_C_fun("set_XColormapEvent_state", <:Caml:Type<(C_Int * XColormapEvent) -> C_Void>>);;

def_C_fun("XColormapEvent_new", <:Caml:Type<(XColormapEvent) -> C_Int>>);;

def_C_fun("set_XColormapEvent_new", <:Caml:Type<(C_Int * XColormapEvent) -> C_Void>>);;

def_C_fun("XColormapEvent_colormap", <:Caml:Type<(XColormapEvent) -> Colormap>>);;

def_C_fun("set_XColormapEvent_colormap", <:Caml:Type<(Colormap * XColormapEvent) -> C_Void>>);;

def_C_fun("XColormapEvent_window", <:Caml:Type<(XColormapEvent) -> Window>>);;

def_C_fun("set_XColormapEvent_window", <:Caml:Type<(Window * XColormapEvent) -> C_Void>>);;

def_C_fun("XColormapEvent_display", <:Caml:Type<(XColormapEvent) -> Display>>);;

def_C_fun("set_XColormapEvent_display", <:Caml:Type<(Display * XColormapEvent) -> C_Void>>);;

def_C_fun("XColormapEvent_send_event", <:Caml:Type<(XColormapEvent) -> C_Int>>);;

def_C_fun("set_XColormapEvent_send_event", <:Caml:Type<(C_Int * XColormapEvent) -> C_Void>>);;

def_C_fun("XColormapEvent_serial", <:Caml:Type<(XColormapEvent) -> C_Long>>);;

def_C_fun("set_XColormapEvent_serial", <:Caml:Type<(C_Long * XColormapEvent) -> C_Void>>);;

def_C_fun("XColormapEvent_type", <:Caml:Type<(XColormapEvent) -> C_Int>>);;

def_C_fun("set_XColormapEvent_type", <:Caml:Type<(C_Int * XColormapEvent) -> C_Void>>);;

type XClientMessageEvent;;
def_C_fun("alloc_XClientMessageEvent", <:Caml:Type<(C_Void) -> XClientMessageEvent>>);;

def_C_fun("free_XClientMessageEvent", <:Caml:Type<(XClientMessageEvent) -> C_Void>>);;

def_C_fun("XClientMessageEvent_data_l_el", <:Caml:Type<(XClientMessageEvent * C_Int) -> C_Long>>);;

def_C_fun("set_XClientMessageEvent_data_l_el", <:Caml:Type<(C_Long * XClientMessageEvent * C_Int) -> C_Void>>);;

def_C_fun("XClientMessageEvent_data_s_el", <:Caml:Type<(XClientMessageEvent * C_Int) -> C_Short>>);;

def_C_fun("set_XClientMessageEvent_data_s_el", <:Caml:Type<(C_Short * XClientMessageEvent * C_Int) -> C_Void>>);;

def_C_fun("XClientMessageEvent_data_b_el", <:Caml:Type<(XClientMessageEvent * C_Int) -> C_Char>>);;

def_C_fun("set_XClientMessageEvent_data_b_el", <:Caml:Type<(C_Char * XClientMessageEvent * C_Int) -> C_Void>>);;

def_C_fun("XClientMessageEvent_format", <:Caml:Type<(XClientMessageEvent) -> C_Int>>);;

def_C_fun("set_XClientMessageEvent_format", <:Caml:Type<(C_Int * XClientMessageEvent) -> C_Void>>);;

def_C_fun("XClientMessageEvent_message_type", <:Caml:Type<(XClientMessageEvent) -> Atom>>);;

def_C_fun("set_XClientMessageEvent_message_type", <:Caml:Type<(Atom * XClientMessageEvent) -> C_Void>>);;

def_C_fun("XClientMessageEvent_window", <:Caml:Type<(XClientMessageEvent) -> Window>>);;

def_C_fun("set_XClientMessageEvent_window", <:Caml:Type<(Window * XClientMessageEvent) -> C_Void>>);;

def_C_fun("XClientMessageEvent_display", <:Caml:Type<(XClientMessageEvent) -> Display>>);;

def_C_fun("set_XClientMessageEvent_display", <:Caml:Type<(Display * XClientMessageEvent) -> C_Void>>);;

def_C_fun("XClientMessageEvent_send_event", <:Caml:Type<(XClientMessageEvent) -> C_Int>>);;

def_C_fun("set_XClientMessageEvent_send_event", <:Caml:Type<(C_Int * XClientMessageEvent) -> C_Void>>);;

def_C_fun("XClientMessageEvent_serial", <:Caml:Type<(XClientMessageEvent) -> C_Long>>);;

def_C_fun("set_XClientMessageEvent_serial", <:Caml:Type<(C_Long * XClientMessageEvent) -> C_Void>>);;

def_C_fun("XClientMessageEvent_type", <:Caml:Type<(XClientMessageEvent) -> C_Int>>);;

def_C_fun("set_XClientMessageEvent_type", <:Caml:Type<(C_Int * XClientMessageEvent) -> C_Void>>);;

type XMappingEvent;;
def_C_fun("alloc_XMappingEvent", <:Caml:Type<(C_Void) -> XMappingEvent>>);;

def_C_fun("free_XMappingEvent", <:Caml:Type<(XMappingEvent) -> C_Void>>);;

def_C_fun("XMappingEvent_count", <:Caml:Type<(XMappingEvent) -> C_Int>>);;

def_C_fun("set_XMappingEvent_count", <:Caml:Type<(C_Int * XMappingEvent) -> C_Void>>);;

def_C_fun("XMappingEvent_first_keycode", <:Caml:Type<(XMappingEvent) -> C_Int>>);;

def_C_fun("set_XMappingEvent_first_keycode", <:Caml:Type<(C_Int * XMappingEvent) -> C_Void>>);;

def_C_fun("XMappingEvent_request", <:Caml:Type<(XMappingEvent) -> C_Int>>);;

def_C_fun("set_XMappingEvent_request", <:Caml:Type<(C_Int * XMappingEvent) -> C_Void>>);;

def_C_fun("XMappingEvent_window", <:Caml:Type<(XMappingEvent) -> Window>>);;

def_C_fun("set_XMappingEvent_window", <:Caml:Type<(Window * XMappingEvent) -> C_Void>>);;

def_C_fun("XMappingEvent_display", <:Caml:Type<(XMappingEvent) -> Display>>);;

def_C_fun("set_XMappingEvent_display", <:Caml:Type<(Display * XMappingEvent) -> C_Void>>);;

def_C_fun("XMappingEvent_send_event", <:Caml:Type<(XMappingEvent) -> C_Int>>);;

def_C_fun("set_XMappingEvent_send_event", <:Caml:Type<(C_Int * XMappingEvent) -> C_Void>>);;

def_C_fun("XMappingEvent_serial", <:Caml:Type<(XMappingEvent) -> C_Long>>);;

def_C_fun("set_XMappingEvent_serial", <:Caml:Type<(C_Long * XMappingEvent) -> C_Void>>);;

def_C_fun("XMappingEvent_type", <:Caml:Type<(XMappingEvent) -> C_Int>>);;

def_C_fun("set_XMappingEvent_type", <:Caml:Type<(C_Int * XMappingEvent) -> C_Void>>);;

type XErrorEvent;;
def_C_fun("alloc_XErrorEvent", <:Caml:Type<(C_Void) -> XErrorEvent>>);;

def_C_fun("free_XErrorEvent", <:Caml:Type<(XErrorEvent) -> C_Void>>);;

def_C_fun("XErrorEvent_minor_code", <:Caml:Type<(XErrorEvent) -> C_Char>>);;

def_C_fun("set_XErrorEvent_minor_code", <:Caml:Type<(C_Char * XErrorEvent) -> C_Void>>);;

def_C_fun("XErrorEvent_request_code", <:Caml:Type<(XErrorEvent) -> C_Char>>);;

def_C_fun("set_XErrorEvent_request_code", <:Caml:Type<(C_Char * XErrorEvent) -> C_Void>>);;

def_C_fun("XErrorEvent_error_code", <:Caml:Type<(XErrorEvent) -> C_Char>>);;

def_C_fun("set_XErrorEvent_error_code", <:Caml:Type<(C_Char * XErrorEvent) -> C_Void>>);;

def_C_fun("XErrorEvent_serial", <:Caml:Type<(XErrorEvent) -> C_Long>>);;

def_C_fun("set_XErrorEvent_serial", <:Caml:Type<(C_Long * XErrorEvent) -> C_Void>>);;

def_C_fun("XErrorEvent_resourceid", <:Caml:Type<(XErrorEvent) -> XID>>);;

def_C_fun("set_XErrorEvent_resourceid", <:Caml:Type<(XID * XErrorEvent) -> C_Void>>);;

def_C_fun("XErrorEvent_display", <:Caml:Type<(XErrorEvent) -> Display>>);;

def_C_fun("set_XErrorEvent_display", <:Caml:Type<(Display * XErrorEvent) -> C_Void>>);;

def_C_fun("XErrorEvent_type", <:Caml:Type<(XErrorEvent) -> C_Int>>);;

def_C_fun("set_XErrorEvent_type", <:Caml:Type<(C_Int * XErrorEvent) -> C_Void>>);;
*)
type XAnyEvent;;
(*
def_C_fun("alloc_XAnyEvent", <:Caml:Type<(C_Void) -> XAnyEvent>>);;

def_C_fun("free_XAnyEvent", <:Caml:Type<(XAnyEvent) -> C_Void>>);;
*)
def_C_fun("XAnyEvent_window", <:Caml:Type<(XAnyEvent) -> Window>>);;
(*
def_C_fun("set_XAnyEvent_window", <:Caml:Type<(Window * XAnyEvent) -> C_Void>>);;

def_C_fun("XAnyEvent_display", <:Caml:Type<(XAnyEvent) -> Display>>);;

def_C_fun("set_XAnyEvent_display", <:Caml:Type<(Display * XAnyEvent) -> C_Void>>);;

def_C_fun("XAnyEvent_send_event", <:Caml:Type<(XAnyEvent) -> C_Int>>);;

def_C_fun("set_XAnyEvent_send_event", <:Caml:Type<(C_Int * XAnyEvent) -> C_Void>>);;

def_C_fun("XAnyEvent_serial", <:Caml:Type<(XAnyEvent) -> C_Long>>);;

def_C_fun("set_XAnyEvent_serial", <:Caml:Type<(C_Long * XAnyEvent) -> C_Void>>);;

def_C_fun("XAnyEvent_type", <:Caml:Type<(XAnyEvent) -> C_Int>>);;

def_C_fun("set_XAnyEvent_type", <:Caml:Type<(C_Int * XAnyEvent) -> C_Void>>);;
*)
type XEvent;;

def_C_fun("alloc_XEvent", <:Caml:Type<(C_Void) -> XEvent>>);;
(*
def_C_fun("free_XEvent", <:Caml:Type<(XEvent) -> C_Void>>);;

def_C_fun("XEvent_pad_el", <:Caml:Type<(XEvent * C_Int) -> C_Long>>);;

def_C_fun("set_XEvent_pad_el", <:Caml:Type<(C_Long * XEvent * C_Int) -> C_Void>>);;

def_C_fun("XEvent_xkeymap", <:Caml:Type<(XEvent) -> XKeymapEvent>>);;

def_C_fun("set_XEvent_xkeymap", <:Caml:Type<(XKeymapEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xerror", <:Caml:Type<(XEvent) -> XErrorEvent>>);;

def_C_fun("set_XEvent_xerror", <:Caml:Type<(XErrorEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xmapping", <:Caml:Type<(XEvent) -> XMappingEvent>>);;

def_C_fun("set_XEvent_xmapping", <:Caml:Type<(XMappingEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xclient", <:Caml:Type<(XEvent) -> XClientMessageEvent>>);;

def_C_fun("set_XEvent_xclient", <:Caml:Type<(XClientMessageEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xcolormap", <:Caml:Type<(XEvent) -> XColormapEvent>>);;

def_C_fun("set_XEvent_xcolormap", <:Caml:Type<(XColormapEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xselection", <:Caml:Type<(XEvent) -> XSelectionEvent>>);;

def_C_fun("set_XEvent_xselection", <:Caml:Type<(XSelectionEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xselectionrequest", <:Caml:Type<(XEvent) -> XSelectionRequestEvent>>);;

def_C_fun("set_XEvent_xselectionrequest", <:Caml:Type<(XSelectionRequestEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xselectionclear", <:Caml:Type<(XEvent) -> XSelectionClearEvent>>);;

def_C_fun("set_XEvent_xselectionclear", <:Caml:Type<(XSelectionClearEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xproperty", <:Caml:Type<(XEvent) -> XPropertyEvent>>);;

def_C_fun("set_XEvent_xproperty", <:Caml:Type<(XPropertyEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xcirculaterequest", <:Caml:Type<(XEvent) -> XCirculateRequestEvent>>);;

def_C_fun("set_XEvent_xcirculaterequest", <:Caml:Type<(XCirculateRequestEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xcirculate", <:Caml:Type<(XEvent) -> XCirculateEvent>>);;

def_C_fun("set_XEvent_xcirculate", <:Caml:Type<(XCirculateEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xconfigurerequest", <:Caml:Type<(XEvent) -> XConfigureRequestEvent>>);;

def_C_fun("set_XEvent_xconfigurerequest", <:Caml:Type<(XConfigureRequestEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xresizerequest", <:Caml:Type<(XEvent) -> XResizeRequestEvent>>);;

def_C_fun("set_XEvent_xresizerequest", <:Caml:Type<(XResizeRequestEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xgravity", <:Caml:Type<(XEvent) -> XGravityEvent>>);;

def_C_fun("set_XEvent_xgravity", <:Caml:Type<(XGravityEvent * XEvent) -> C_Void>>);;
*)
def_C_fun("XEvent_xconfigure", <:Caml:Type<(XEvent) -> XConfigureEvent>>);;
(*
def_C_fun("set_XEvent_xconfigure", <:Caml:Type<(XConfigureEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xreparent", <:Caml:Type<(XEvent) -> XReparentEvent>>);;

def_C_fun("set_XEvent_xreparent", <:Caml:Type<(XReparentEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xmaprequest", <:Caml:Type<(XEvent) -> XMapRequestEvent>>);;

def_C_fun("set_XEvent_xmaprequest", <:Caml:Type<(XMapRequestEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xmap", <:Caml:Type<(XEvent) -> XMapEvent>>);;

def_C_fun("set_XEvent_xmap", <:Caml:Type<(XMapEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xunmap", <:Caml:Type<(XEvent) -> XUnmapEvent>>);;

def_C_fun("set_XEvent_xunmap", <:Caml:Type<(XUnmapEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xdestroywindow", <:Caml:Type<(XEvent) -> XDestroyWindowEvent>>);;

def_C_fun("set_XEvent_xdestroywindow", <:Caml:Type<(XDestroyWindowEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xcreatewindow", <:Caml:Type<(XEvent) -> XCreateWindowEvent>>);;

def_C_fun("set_XEvent_xcreatewindow", <:Caml:Type<(XCreateWindowEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xvisibility", <:Caml:Type<(XEvent) -> XVisibilityEvent>>);;

def_C_fun("set_XEvent_xvisibility", <:Caml:Type<(XVisibilityEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xnoexpose", <:Caml:Type<(XEvent) -> XNoExposeEvent>>);;

def_C_fun("set_XEvent_xnoexpose", <:Caml:Type<(XNoExposeEvent * XEvent) -> C_Void>>);;
*)
def_C_fun("XEvent_xgraphicsexpose", <:Caml:Type<(XEvent) -> XGraphicsExposeEvent>>);;
(*
def_C_fun("set_XEvent_xgraphicsexpose", <:Caml:Type<(XGraphicsExposeEvent * XEvent) -> C_Void>>);;
*)
def_C_fun("XEvent_xexpose", <:Caml:Type<(XEvent) -> XExposeEvent>>);;
(*
def_C_fun("set_XEvent_xexpose", <:Caml:Type<(XExposeEvent * XEvent) -> C_Void>>);;

def_C_fun("XEvent_xfocus", <:Caml:Type<(XEvent) -> XFocusChangeEvent>>);;

def_C_fun("set_XEvent_xfocus", <:Caml:Type<(XFocusChangeEvent * XEvent) -> C_Void>>);;
*)
def_C_fun("XEvent_xcrossing", <:Caml:Type<(XEvent) -> XCrossingEvent>>);;
(*
def_C_fun("set_XEvent_xcrossing", <:Caml:Type<(XCrossingEvent * XEvent) -> C_Void>>);;
*)
def_C_fun("XEvent_xmotion", <:Caml:Type<(XEvent) -> XMotionEvent>>);;
(*
def_C_fun("set_XEvent_xmotion", <:Caml:Type<(XMotionEvent * XEvent) -> C_Void>>);;
*)
def_C_fun("XEvent_xbutton", <:Caml:Type<(XEvent) -> XButtonEvent>>);;
(*
def_C_fun("set_XEvent_xbutton", <:Caml:Type<(XButtonEvent * XEvent) -> C_Void>>);;
*)
def_C_fun("XEvent_xkey", <:Caml:Type<(XEvent) -> XKeyEvent>>);;
(*
def_C_fun("set_XEvent_xkey", <:Caml:Type<(XKeyEvent * XEvent) -> C_Void>>);;
*)
def_C_fun("XEvent_xany", <:Caml:Type<(XEvent) -> XAnyEvent>>);;
(*
def_C_fun("set_XEvent_xany", <:Caml:Type<(XAnyEvent * XEvent) -> C_Void>>);;
*)
def_C_fun("XEvent_type", <:Caml:Type<(XEvent) -> C_Int>>);;
(*
def_C_fun("set_XEvent_type", <:Caml:Type<(C_Int * XEvent) -> C_Void>>);;

type _XQEvent;;
def_C_fun("alloc__XQEvent", <:Caml:Type<(C_Void) -> _XQEvent>>);;

def_C_fun("free__XQEvent", <:Caml:Type<(_XQEvent) -> C_Void>>);;

def_C_fun("_XQEvent_event", <:Caml:Type<(_XQEvent) -> XEvent>>);;

def_C_fun("set__XQEvent_event", <:Caml:Type<(XEvent * _XQEvent) -> C_Void>>);;

def_C_fun("_XQEvent_next", <:Caml:Type<(_XQEvent) -> C_Pointer>>);;

def_C_fun("set__XQEvent_next", <:Caml:Type<(C_Pointer * _XQEvent) -> C_Void>>);;

type XCharStruct;;
def_C_fun("alloc_XCharStruct", <:Caml:Type<(C_Void) -> XCharStruct>>);;

def_C_fun("free_XCharStruct", <:Caml:Type<(XCharStruct) -> C_Void>>);;

def_C_fun("XCharStruct_attributes", <:Caml:Type<(XCharStruct) -> C_Short>>);;

def_C_fun("set_XCharStruct_attributes", <:Caml:Type<(C_Short * XCharStruct) -> C_Void>>);;

def_C_fun("XCharStruct_descent", <:Caml:Type<(XCharStruct) -> C_Short>>);;

def_C_fun("set_XCharStruct_descent", <:Caml:Type<(C_Short * XCharStruct) -> C_Void>>);;

def_C_fun("XCharStruct_ascent", <:Caml:Type<(XCharStruct) -> C_Short>>);;

def_C_fun("set_XCharStruct_ascent", <:Caml:Type<(C_Short * XCharStruct) -> C_Void>>);;

def_C_fun("XCharStruct_width", <:Caml:Type<(XCharStruct) -> C_Short>>);;

def_C_fun("set_XCharStruct_width", <:Caml:Type<(C_Short * XCharStruct) -> C_Void>>);;

def_C_fun("XCharStruct_rbearing", <:Caml:Type<(XCharStruct) -> C_Short>>);;

def_C_fun("set_XCharStruct_rbearing", <:Caml:Type<(C_Short * XCharStruct) -> C_Void>>);;

def_C_fun("XCharStruct_lbearing", <:Caml:Type<(XCharStruct) -> C_Short>>);;

def_C_fun("set_XCharStruct_lbearing", <:Caml:Type<(C_Short * XCharStruct) -> C_Void>>);;

type XFontProp;;
def_C_fun("alloc_XFontProp", <:Caml:Type<(C_Void) -> XFontProp>>);;

def_C_fun("free_XFontProp", <:Caml:Type<(XFontProp) -> C_Void>>);;

def_C_fun("XFontProp_card32", <:Caml:Type<(XFontProp) -> C_Long>>);;

def_C_fun("set_XFontProp_card32", <:Caml:Type<(C_Long * XFontProp) -> C_Void>>);;

def_C_fun("XFontProp_name", <:Caml:Type<(XFontProp) -> Atom>>);;

def_C_fun("set_XFontProp_name", <:Caml:Type<(Atom * XFontProp) -> C_Void>>);;
*)
type XFontStruct;;
(*
def_C_fun("alloc_XFontStruct", <:Caml:Type<(C_Void) -> XFontStruct>>);;

def_C_fun("free_XFontStruct", <:Caml:Type<(XFontStruct) -> C_Void>>);;
*)
def_C_fun("XFontStruct_descent", <:Caml:Type<(XFontStruct) -> C_Int>>);;
(*
def_C_fun("set_XFontStruct_descent", <:Caml:Type<(C_Int * XFontStruct) -> C_Void>>);;
*)
def_C_fun("XFontStruct_ascent", <:Caml:Type<(XFontStruct) -> C_Int>>);;
(*
def_C_fun("set_XFontStruct_ascent", <:Caml:Type<(C_Int * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_per_char", <:Caml:Type<(XFontStruct) -> XCharStruct>>);;

def_C_fun("set_XFontStruct_per_char", <:Caml:Type<(XCharStruct * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_max_bounds", <:Caml:Type<(XFontStruct) -> XCharStruct>>);;

def_C_fun("set_XFontStruct_max_bounds", <:Caml:Type<(XCharStruct * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_min_bounds", <:Caml:Type<(XFontStruct) -> XCharStruct>>);;

def_C_fun("set_XFontStruct_min_bounds", <:Caml:Type<(XCharStruct * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_properties_el", <:Caml:Type<(XFontStruct * C_Int) -> XFontProp>>);;

def_C_fun("set_XFontStruct_properties_el", <:Caml:Type<(XFontProp * XFontStruct * C_Int) -> C_Void>>);;

def_C_fun("XFontStruct_n_properties", <:Caml:Type<(XFontStruct) -> C_Int>>);;

def_C_fun("set_XFontStruct_n_properties", <:Caml:Type<(C_Int * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_default_char", <:Caml:Type<(XFontStruct) -> C_Unsigned>>);;

def_C_fun("set_XFontStruct_default_char", <:Caml:Type<(C_Unsigned * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_all_chars_exist", <:Caml:Type<(XFontStruct) -> C_Int>>);;

def_C_fun("set_XFontStruct_all_chars_exist", <:Caml:Type<(C_Int * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_max_byte1", <:Caml:Type<(XFontStruct) -> C_Unsigned>>);;

def_C_fun("set_XFontStruct_max_byte1", <:Caml:Type<(C_Unsigned * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_min_byte1", <:Caml:Type<(XFontStruct) -> C_Unsigned>>);;

def_C_fun("set_XFontStruct_min_byte1", <:Caml:Type<(C_Unsigned * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_max_char_or_byte2", <:Caml:Type<(XFontStruct) -> C_Unsigned>>);;

def_C_fun("set_XFontStruct_max_char_or_byte2", <:Caml:Type<(C_Unsigned * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_min_char_or_byte2", <:Caml:Type<(XFontStruct) -> C_Unsigned>>);;

def_C_fun("set_XFontStruct_min_char_or_byte2", <:Caml:Type<(C_Unsigned * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_direction", <:Caml:Type<(XFontStruct) -> C_Unsigned>>);;

def_C_fun("set_XFontStruct_direction", <:Caml:Type<(C_Unsigned * XFontStruct) -> C_Void>>);;
*)
def_C_fun("XFontStruct_fid", <:Caml:Type<(XFontStruct) -> Font>>);;
(*
def_C_fun("set_XFontStruct_fid", <:Caml:Type<(Font * XFontStruct) -> C_Void>>);;

def_C_fun("XFontStruct_ext_data", <:Caml:Type<(XFontStruct) -> XExtData>>);;

def_C_fun("set_XFontStruct_ext_data", <:Caml:Type<(XExtData * XFontStruct) -> C_Void>>);;

type XTextItem;;
def_C_fun("alloc_XTextItem", <:Caml:Type<(C_Void) -> XTextItem>>);;

def_C_fun("free_XTextItem", <:Caml:Type<(XTextItem) -> C_Void>>);;

def_C_fun("XTextItem_font", <:Caml:Type<(XTextItem) -> Font>>);;

def_C_fun("set_XTextItem_font", <:Caml:Type<(Font * XTextItem) -> C_Void>>);;

def_C_fun("XTextItem_delta", <:Caml:Type<(XTextItem) -> C_Int>>);;

def_C_fun("set_XTextItem_delta", <:Caml:Type<(C_Int * XTextItem) -> C_Void>>);;

def_C_fun("XTextItem_nchars", <:Caml:Type<(XTextItem) -> C_Int>>);;

def_C_fun("set_XTextItem_nchars", <:Caml:Type<(C_Int * XTextItem) -> C_Void>>);;

def_C_fun("XTextItem_chars", <:Caml:Type<(XTextItem) -> string>>);;

def_C_fun("set_XTextItem_chars", <:Caml:Type<(string * XTextItem) -> C_Void>>);;

type XChar2b;;
def_C_fun("alloc_XChar2b", <:Caml:Type<(C_Void) -> XChar2b>>);;

def_C_fun("free_XChar2b", <:Caml:Type<(XChar2b) -> C_Void>>);;

def_C_fun("XChar2b_byte2", <:Caml:Type<(XChar2b) -> C_Char>>);;

def_C_fun("set_XChar2b_byte2", <:Caml:Type<(C_Char * XChar2b) -> C_Void>>);;

def_C_fun("XChar2b_byte1", <:Caml:Type<(XChar2b) -> C_Char>>);;

def_C_fun("set_XChar2b_byte1", <:Caml:Type<(C_Char * XChar2b) -> C_Void>>);;

type XTextItem16;;
def_C_fun("alloc_XTextItem16", <:Caml:Type<(C_Void) -> XTextItem16>>);;

def_C_fun("free_XTextItem16", <:Caml:Type<(XTextItem16) -> C_Void>>);;

def_C_fun("XTextItem16_font", <:Caml:Type<(XTextItem16) -> Font>>);;

def_C_fun("set_XTextItem16_font", <:Caml:Type<(Font * XTextItem16) -> C_Void>>);;

def_C_fun("XTextItem16_delta", <:Caml:Type<(XTextItem16) -> C_Int>>);;

def_C_fun("set_XTextItem16_delta", <:Caml:Type<(C_Int * XTextItem16) -> C_Void>>);;

def_C_fun("XTextItem16_nchars", <:Caml:Type<(XTextItem16) -> C_Int>>);;

def_C_fun("set_XTextItem16_nchars", <:Caml:Type<(C_Int * XTextItem16) -> C_Void>>);;

def_C_fun("XTextItem16_chars", <:Caml:Type<(XTextItem16) -> XChar2b>>);;

def_C_fun("set_XTextItem16_chars", <:Caml:Type<(XChar2b * XTextItem16) -> C_Void>>);;

type XEDataObject;;
def_C_fun("alloc_XEDataObject", <:Caml:Type<(C_Void) -> XEDataObject>>);;

def_C_fun("free_XEDataObject", <:Caml:Type<(XEDataObject) -> C_Void>>);;

def_C_fun("XEDataObject_font", <:Caml:Type<(XEDataObject) -> XFontStruct>>);;

def_C_fun("set_XEDataObject_font", <:Caml:Type<(XFontStruct * XEDataObject) -> C_Void>>);;

def_C_fun("XEDataObject_pixmap_format", <:Caml:Type<(XEDataObject) -> ScreenFormat>>);;

def_C_fun("set_XEDataObject_pixmap_format", <:Caml:Type<(ScreenFormat * XEDataObject) -> C_Void>>);;

def_C_fun("XEDataObject_screen", <:Caml:Type<(XEDataObject) -> Screen>>);;

def_C_fun("set_XEDataObject_screen", <:Caml:Type<(Screen * XEDataObject) -> C_Void>>);;

def_C_fun("XEDataObject_visual", <:Caml:Type<(XEDataObject) -> Visual>>);;

def_C_fun("set_XEDataObject_visual", <:Caml:Type<(Visual * XEDataObject) -> C_Void>>);;

def_C_fun("XEDataObject_gc", <:Caml:Type<(XEDataObject) -> GC>>);;

def_C_fun("set_XEDataObject_gc", <:Caml:Type<(GC * XEDataObject) -> C_Void>>);;

def_C_fun("XEDataObject_display", <:Caml:Type<(XEDataObject) -> Display>>);;

def_C_fun("set_XEDataObject_display", <:Caml:Type<(Display * XEDataObject) -> C_Void>>);;
*)
def_C_fun("XLoadQueryFont", <:Caml:Type<(Display * string) -> XFontStruct>>);;
(*
def_C_fun("XQueryFont", <:Caml:Type<(Display * XID) -> XFontStruct>>);;

def_C_fun("XGetMotionEvents", <:Caml:Type<(Display * Window * Time * Time * IntRef) -> XTimeCoord>>);;

def_C_fun("XDeleteModifiermapEntry", <:Caml:Type<(XModifierKeymap * C_Int * C_Int) -> XModifierKeymap>>);;

def_C_fun("XGetModifierMapping", <:Caml:Type<(Display) -> XModifierKeymap>>);;

def_C_fun("XInsertModifiermapEntry", <:Caml:Type<(XModifierKeymap * C_Int * C_Int) -> XModifierKeymap>>);;

def_C_fun("XNewModifiermap", <:Caml:Type<(C_Int) -> XModifierKeymap>>);;
*)
def_C_fun("XCreateImage", <:Caml:Type<(Display * Visual * C_Int * C_Int * C_Int * string * C_Int * C_Int * C_Int * C_Int) -> XImage>>);;
(*
def_C_fun("XGetImage", <:Caml:Type<(Display * Drawable * C_Int * C_Int * C_Int * C_Int * C_Long * C_Int) -> XImage>>);;

def_C_fun("XGetSubImage", <:Caml:Type<(Display * Drawable * C_Int * C_Int * C_Int * C_Int * C_Long * C_Int * XImage * C_Int * C_Int) -> XImage>>);;
*)
def_C_fun("XOpenDisplay", <:Caml:Type<(string) -> Display>>);;
(*
def_C_fun("XrmInitialize", <:Caml:Type<(C_Void) -> C_Void>>);;
*)
def_C_fun("XFetchBytes", <:Caml:Type<(Display * IntRef) -> string>>);;
(*
def_C_fun("XFetchBuffer", <:Caml:Type<(Display * IntRef * C_Int) -> string>>);;

def_C_fun("XGetAtomName", <:Caml:Type<(Display * Atom) -> string>>);;

def_C_fun("XGetDefault", <:Caml:Type<(Display * string * string) -> string>>);;
*)
def_C_fun("XDisplayName", <:Caml:Type<(string) -> string>>);;
(*
def_C_fun("XKeysymToString", <:Caml:Type<(KeySym) -> string>>);;

def_C_fun("XInternAtom", <:Caml:Type<(Display * string * C_Int) -> Atom>>);;

def_C_fun("XCopyColormapAndFree", <:Caml:Type<(Display * Colormap) -> Colormap>>);;

def_C_fun("XCreateColormap", <:Caml:Type<(Display * Window * Visual * C_Int) -> Colormap>>);;

def_C_fun("XCreatePixmapCursor", <:Caml:Type<(Display * Pixmap * Pixmap * XColor * XColor * C_Int * C_Int) -> Cursor>>);;

def_C_fun("XCreateGlyphCursor", <:Caml:Type<(Display * Font * Font * C_Int * C_Int * XColor * XColor) -> Cursor>>);;

def_C_fun("XCreateFontCursor", <:Caml:Type<(Display * C_Int) -> Cursor>>);;

def_C_fun("XLoadFont", <:Caml:Type<(Display * string) -> Font>>);;
*)
def_C_fun("XCreateGC", <:Caml:Type<(Display * Drawable * C_Long * XGCValues) -> GC>>);;

def_C_fun("XGContextFromGC", <:Caml:Type<(GC) -> GContext>>);;

def_C_fun("XCreatePixmap", <:Caml:Type<(Display * Drawable * C_Int * C_Int * C_Int) -> Pixmap>>);;

def_C_fun("XCreateBitmapFromData", <:Caml:Type<(Display * Drawable * string * C_Int * C_Int) -> Pixmap>>);;

def_C_fun("XCreatePixmapFromBitmapData", <:Caml:Type<(Display * Drawable * string * C_Int * C_Int * C_Long * C_Long * C_Int) -> Pixmap>>);;

def_C_fun("XCreateSimpleWindow", <:Caml:Type<(Display * Window * C_Int * C_Int * C_Int * C_Int * C_Int * C_Long * C_Long) -> Window>>);;
(*
def_C_fun("XGetSelectionOwner", <:Caml:Type<(Display * Atom) -> Window>>);;

def_C_fun("XCreateWindow", <:Caml:Type<(Display * Window * C_Int * C_Int * C_Int * C_Int * C_Int * C_Int * C_Int * Visual * C_Long * XSetWindowAttributes) -> Window>>);;

def_C_fun("XListInstalledColormaps", <:Caml:Type<(Display * Window * IntRef) -> Colormap>>);;

def_C_fun("XListFonts", <:Caml:Type<(Display * string * C_Int * IntRef) -> C_Char>>);;

def_C_fun("XListFontsWithInfo", <:Caml:Type<(Display * string * C_Int * IntRef * XFontStruct) -> C_Char>>);;

def_C_fun("XGetFontPath", <:Caml:Type<(Display * IntRef) -> C_Char>>);;

def_C_fun("XListExtensions", <:Caml:Type<(Display * IntRef) -> C_Char>>);;

def_C_fun("XListProperties", <:Caml:Type<(Display * Window * IntRef) -> Atom>>);;

def_C_fun("XListHosts", <:Caml:Type<(Display * IntRef * IntRef) -> XHostAddress>>);;
*)
def_C_fun("XKeycodeToKeysym", <:Caml:Type<(Display * C_Int * C_Int) -> KeySym>>);;
(*
def_C_fun("XLookupKeysym", <:Caml:Type<(XKeyEvent * C_Int) -> KeySym>>);;

def_C_fun("XGetKeyboardMapping", <:Caml:Type<(Display * C_Int * C_Int * IntRef) -> KeySym>>);;

def_C_fun("XStringToKeysym", <:Caml:Type<(string) -> KeySym>>);;

def_C_fun("XMaxRequestSize", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("XResourceManagerString", <:Caml:Type<(Display) -> string>>);;

def_C_fun("XDisplayMotionBufferSize", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("XVisualIDFromVisual", <:Caml:Type<(Visual) -> VisualID>>);;

def_C_fun("XInitExtension", <:Caml:Type<(Display * string) -> XExtCodes>>);;

def_C_fun("XAddExtension", <:Caml:Type<(Display) -> XExtCodes>>);;

def_C_fun("XFindOnExtensionList", <:Caml:Type<(XExtData * C_Int) -> XExtData>>);;

def_C_fun("XEHeadOfExtensionList", <:Caml:Type<(XEDataObject) -> XExtData>>);;

def_C_fun("XRootWindow", <:Caml:Type<(Display * C_Int) -> Window>>);;
*)
def_C_fun("XDefaultRootWindow", <:Caml:Type<(Display) -> Window>>);;
(*
def_C_fun("XRootWindowOfScreen", <:Caml:Type<(Screen) -> Window>>);;
*)
def_C_fun("XDefaultVisual", <:Caml:Type<(Display * C_Int) -> Visual>>);;
(*
def_C_fun("XDefaultVisualOfScreen", <:Caml:Type<(Screen) -> Visual>>);;
*)
def_C_fun("XDefaultGC", <:Caml:Type<(Display * C_Int) -> GC>>);;
(*
def_C_fun("XDefaultGCOfScreen", <:Caml:Type<(Screen) -> GC>>);;
*)
def_C_fun("XBlackPixel", <:Caml:Type<(Display * C_Int) -> C_Long>>);;

def_C_fun("XWhitePixel", <:Caml:Type<(Display * C_Int) -> C_Long>>);;
(*
def_C_fun("XAllPlanes", <:Caml:Type<(C_Void) -> C_Long>>);;

def_C_fun("XBlackPixelOfScreen", <:Caml:Type<(Screen) -> C_Long>>);;

def_C_fun("XWhitePixelOfScreen", <:Caml:Type<(Screen) -> C_Long>>);;

def_C_fun("XNextRequest", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("XLastKnownRequestProcessed", <:Caml:Type<(Display) -> C_Long>>);;

def_C_fun("XServerVendor", <:Caml:Type<(Display) -> string>>);;

def_C_fun("XDisplayString", <:Caml:Type<(Display) -> string>>);;
*)
def_C_fun("XDefaultColormap", <:Caml:Type<(Display * C_Int) -> Colormap>>);;
(*
def_C_fun("XDefaultColormapOfScreen", <:Caml:Type<(Screen) -> Colormap>>);;

def_C_fun("XDisplayOfScreen", <:Caml:Type<(Screen) -> Display>>);;

def_C_fun("XScreenOfDisplay", <:Caml:Type<(Display * C_Int) -> Screen>>);;

def_C_fun("XDefaultScreenOfDisplay", <:Caml:Type<(Display) -> Screen>>);;

def_C_fun("XEventMaskOfScreen", <:Caml:Type<(Screen) -> C_Long>>);;

def_C_fun("XScreenNumberOfScreen", <:Caml:Type<(Screen) -> C_Int>>);;

type XErrorHandler;;
def_C_fun("XSetErrorHandler", <:Caml:Type<(XErrorHandler) -> XErrorHandler>>);;

type XIOErrorHandler;;
def_C_fun("XSetIOErrorHandler", <:Caml:Type<(XIOErrorHandler) -> XIOErrorHandler>>);;

def_C_fun("XListPixmapFormats", <:Caml:Type<(Display * IntRef) -> XPixmapFormatValues>>);;

def_C_fun("XListDepths", <:Caml:Type<(Display * C_Int * IntRef) -> IntRef>>);;

def_C_fun("XReconfigureWMWindow", <:Caml:Type<(Display * Window * C_Int * C_Int * XWindowChanges) -> C_Int>>);;

def_C_fun("XGetWMProtocols", <:Caml:Type<(Display * Window * Atom * IntRef) -> C_Int>>);;

def_C_fun("XSetWMProtocols", <:Caml:Type<(Display * Window * Atom * C_Int) -> C_Int>>);;

def_C_fun("XIconifyWindow", <:Caml:Type<(Display * Window * C_Int) -> C_Int>>);;

def_C_fun("XWithdrawWindow", <:Caml:Type<(Display * Window * C_Int) -> C_Int>>);;

def_C_fun("XGetCommand", <:Caml:Type<(Display * Window * C_Char * IntRef) -> C_Int>>);;

def_C_fun("XGetWMColormapWindows", <:Caml:Type<(Display * Window * Window * IntRef) -> C_Int>>);;

def_C_fun("XSetWMColormapWindows", <:Caml:Type<(Display * Window * Window * C_Int) -> C_Int>>);;

def_C_fun("XFreeStringList", <:Caml:Type<(C_Char) -> C_Void>>);;
*)
def_C_fun("XSetTransientForHint", <:Caml:Type<(Display * Window * Window) -> C_Void>>);;
(*
def_C_fun("XActivateScreenSaver", <:Caml:Type<(Display) -> C_Void>>);;

def_C_fun("XAddHost", <:Caml:Type<(Display * XHostAddress) -> C_Void>>);;

def_C_fun("XAddHosts", <:Caml:Type<(Display * XHostAddress * C_Int) -> C_Void>>);;

def_C_fun("XAddToExtensionList", <:Caml:Type<(C_Pointer * XExtData) -> C_Void>>);;

def_C_fun("XAddToSaveSet", <:Caml:Type<(Display * Window) -> C_Void>>);;

def_C_fun("XAllocColor", <:Caml:Type<(Display * Colormap * XColor) -> C_Int>>);;
*)
def_C_fun("XAllocColorCells", <:Caml:Type<(Display * Colormap * C_Int * LongRef * C_Int * LongRef * C_Int) -> C_Int>>);;
(*
def_C_fun("XAllocColorPlanes", <:Caml:Type<(Display * Colormap * C_Int * LongRef * C_Int * C_Int * C_Int * C_Int * LongRef * LongRef * LongRef) -> C_Int>>);;

def_C_fun("XAllocNamedColor", <:Caml:Type<(Display * Colormap * string * XColor * XColor) -> C_Int>>);;

def_C_fun("XAllowEvents", <:Caml:Type<(Display * C_Int * Time) -> C_Void>>);;

def_C_fun("XAutoRepeatOff", <:Caml:Type<(Display) -> C_Void>>);;

def_C_fun("XAutoRepeatOn", <:Caml:Type<(Display) -> C_Void>>);;

def_C_fun("XBell", <:Caml:Type<(Display * C_Int) -> C_Void>>);;

def_C_fun("XBitmapBitOrder", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("XBitmapPad", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("XBitmapUnit", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("XCellsOfScreen", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("XChangeActivePointerGrab", <:Caml:Type<(Display * C_Int * Cursor * Time) -> C_Void>>);;

def_C_fun("XChangeGC", <:Caml:Type<(Display * GC * C_Long * XGCValues) -> C_Void>>);;

def_C_fun("XChangeKeyboardControl", <:Caml:Type<(Display * C_Long * XKeyboardControl) -> C_Void>>);;

def_C_fun("XChangeKeyboardMapping", <:Caml:Type<(Display * C_Int * C_Int * KeySym * C_Int) -> C_Void>>);;

def_C_fun("XChangePointerControl", <:Caml:Type<(Display * C_Int * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XChangeProperty", <:Caml:Type<(Display * Window * Atom * Atom * C_Int * C_Int * string * C_Int) -> C_Void>>);;

def_C_fun("XChangeSaveSet", <:Caml:Type<(Display * Window * C_Int) -> C_Void>>);;
*)
def_C_fun("XChangeWindowAttributes", <:Caml:Type<(Display * Window * C_Long * XSetWindowAttributes) -> C_Void>>);;
(*
def_C_fun("XCheckIfEvent", <:Caml:Type<(Display * XEvent * C_Function * string) -> C_Int>>);;
*)
def_C_fun("XCheckMaskEvent", <:Caml:Type<(Display * C_Long * XEvent) -> C_Int>>);;
(*
def_C_fun("XCheckTypedEvent", <:Caml:Type<(Display * C_Int * XEvent) -> C_Int>>);;

def_C_fun("XCheckTypedWindowEvent", <:Caml:Type<(Display * Window * C_Int * XEvent) -> C_Int>>);;

def_C_fun("XCheckWindowEvent", <:Caml:Type<(Display * Window * C_Long * XEvent) -> C_Int>>);;

def_C_fun("XCirculateSubwindows", <:Caml:Type<(Display * Window * C_Int) -> C_Void>>);;

def_C_fun("XCirculateSubwindowsDown", <:Caml:Type<(Display * Window) -> C_Void>>);;

def_C_fun("XCirculateSubwindowsUp", <:Caml:Type<(Display * Window) -> C_Void>>);;
*)
def_C_fun("XClearArea", <:Caml:Type<(Display * Window * C_Int * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XClearWindow", <:Caml:Type<(Display * Window) -> C_Void>>);;

def_C_fun("XCloseDisplay", <:Caml:Type<(Display) -> C_Void>>);;

def_C_fun("XConfigureWindow", <:Caml:Type<(Display * Window * C_Int * XWindowChanges) -> C_Void>>);;

def_C_fun("XConnectionNumber", <:Caml:Type<(Display) -> C_Int>>);;
(*
def_C_fun("XConvertSelection", <:Caml:Type<(Display * Atom * Atom * Atom * Window * Time) -> C_Void>>);;
*)
def_C_fun("XCopyArea", <:Caml:Type<(Display * Drawable * Drawable * GC * C_Int * C_Int * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;
(*
def_C_fun("XCopyGC", <:Caml:Type<(Display * GC * C_Long * GC) -> C_Void>>);;

def_C_fun("XCopyPlane", <:Caml:Type<(Display * Drawable * Drawable * GC * C_Int * C_Int * C_Int * C_Int * C_Int * C_Int * C_Long) -> C_Void>>);;
*)
def_C_fun("XDefaultDepth", <:Caml:Type<(Display * C_Int) -> C_Int>>);;
(*
def_C_fun("XDefaultDepthOfScreen", <:Caml:Type<(Screen) -> C_Int>>);;
*)
def_C_fun("XDefaultScreen", <:Caml:Type<(Display) -> C_Int>>);;
(*
def_C_fun("XDefineCursor", <:Caml:Type<(Display * Window * Cursor) -> C_Void>>);;

def_C_fun("XDeleteProperty", <:Caml:Type<(Display * Window * Atom) -> C_Void>>);;
*)
def_C_fun("XDestroyWindow", <:Caml:Type<(Display * Window) -> C_Void>>);;

def_C_fun("XDestroySubwindows", <:Caml:Type<(Display * Window) -> C_Void>>);;
(*
def_C_fun("XDoesBackingStore", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("XDoesSaveUnders", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("XDisableAccessControl", <:Caml:Type<(Display) -> C_Void>>);;

def_C_fun("XDisplayCells", <:Caml:Type<(Display * C_Int) -> C_Int>>);;
*)
def_C_fun("XDisplayHeight", <:Caml:Type<(Display * C_Int) -> C_Int>>);;
(*
def_C_fun("XDisplayHeightMM", <:Caml:Type<(Display * C_Int) -> C_Int>>);;

def_C_fun("XDisplayKeycodes", <:Caml:Type<(Display * IntRef * IntRef) -> C_Void>>);;

def_C_fun("XDisplayPlanes", <:Caml:Type<(Display * C_Int) -> C_Int>>);;
*)
def_C_fun("XDisplayWidth", <:Caml:Type<(Display * C_Int) -> C_Int>>);;
(*
def_C_fun("XDisplayWidthMM", <:Caml:Type<(Display * C_Int) -> C_Int>>);;

def_C_fun("XDrawArc", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XDrawArcs", <:Caml:Type<(Display * Drawable * GC * XArc * C_Int) -> C_Void>>);;
*)
def_C_fun("XDrawImageString", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int * string * C_Int) -> C_Void>>);;
(*
def_C_fun("XDrawImageString16", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int * XChar2b * C_Int) -> C_Void>>);;
*)
def_C_fun("XDrawLine", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XDrawLines", <:Caml:Type<(Display * Drawable * GC * XPoint * C_Int * C_Int) -> C_Void>>);;
(*
def_C_fun("XDrawPoint", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XDrawPoints", <:Caml:Type<(Display * Drawable * GC * XPoint * C_Int * C_Int) -> C_Void>>);;
*)
def_C_fun("XDrawRectangle", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;
(*
def_C_fun("XDrawRectangles", <:Caml:Type<(Display * Drawable * GC * XRectangle * C_Int) -> C_Void>>);;

def_C_fun("XDrawSegments", <:Caml:Type<(Display * Drawable * GC * XSegment * C_Int) -> C_Void>>);;
*)
def_C_fun("XDrawString", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int * string * C_Int) -> C_Void>>);;
(*
def_C_fun("XDrawString16", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int * XChar2b * C_Int) -> C_Void>>);;

def_C_fun("XDrawText", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int * XTextItem * C_Int) -> C_Void>>);;

def_C_fun("XDrawText16", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int * XTextItem16 * C_Int) -> C_Void>>);;

def_C_fun("XEnableAccessControl", <:Caml:Type<(Display) -> C_Void>>);;

def_C_fun("XEventsQueued", <:Caml:Type<(Display * C_Int) -> C_Int>>);;

def_C_fun("XFetchName", <:Caml:Type<(Display * Window * C_Char) -> C_Int>>);;

def_C_fun("XFillArc", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XFillArcs", <:Caml:Type<(Display * Drawable * GC * XArc * C_Int) -> C_Void>>);;
*)
def_C_fun("XFillPolygon", <:Caml:Type<(Display * Drawable * GC * XPoint * C_Int * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XFillRectangle", <:Caml:Type<(Display * Drawable * GC * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;
(*
def_C_fun("XFillRectangles", <:Caml:Type<(Display * Drawable * GC * XRectangle * C_Int) -> C_Void>>);;

def_C_fun("XFlush", <:Caml:Type<(Display) -> C_Void>>);;

def_C_fun("XForceScreenSaver", <:Caml:Type<(Display * C_Int) -> C_Void>>);;
*)
def_C_fun("XFree", <:Caml:Type<(string) -> C_Void>>);;
(*
def_C_fun("XFreeColormap", <:Caml:Type<(Display * Colormap) -> C_Void>>);;

def_C_fun("XFreeColors", <:Caml:Type<(Display * Colormap * LongRef * C_Int * C_Long) -> C_Void>>);;

def_C_fun("XFreeCursor", <:Caml:Type<(Display * Cursor) -> C_Void>>);;

def_C_fun("XFreeExtensionList", <:Caml:Type<(C_Char) -> C_Void>>);;
*)
def_C_fun("XFreeFont", <:Caml:Type<(Display * XFontStruct) -> C_Void>>);;
(*
def_C_fun("XFreeFontInfo", <:Caml:Type<(C_Char * XFontStruct * C_Int) -> C_Void>>);;

def_C_fun("XFreeFontNames", <:Caml:Type<(C_Char) -> C_Void>>);;

def_C_fun("XFreeFontPath", <:Caml:Type<(C_Char) -> C_Void>>);;
*)
def_C_fun("XFreeGC", <:Caml:Type<(Display * GC) -> C_Void>>);;
(*
def_C_fun("XFreeModifiermap", <:Caml:Type<(XModifierKeymap) -> C_Void>>);;
*)
def_C_fun("XFreePixmap", <:Caml:Type<(Display * Pixmap) -> C_Void>>);;
(*
def_C_fun("XGeometry", <:Caml:Type<(Display * C_Int * string * string * C_Int * C_Int * C_Int * C_Int * C_Int * IntRef * IntRef * IntRef * IntRef) -> C_Int>>);;

def_C_fun("XGetErrorDatabaseText", <:Caml:Type<(Display * string * string * string * string * C_Int) -> C_Void>>);;

def_C_fun("XGetErrorText", <:Caml:Type<(Display * C_Int * string * C_Int) -> C_Void>>);;

def_C_fun("XGetFontProperty", <:Caml:Type<(XFontStruct * Atom * LongRef) -> C_Int>>);;

def_C_fun("XGetGCValues", <:Caml:Type<(Display * GC * C_Long * XGCValues) -> C_Int>>);;

def_C_fun("XGetGeometry", <:Caml:Type<(Display * Drawable * Window * IntRef * IntRef * IntRef * IntRef * IntRef * IntRef) -> C_Int>>);;

def_C_fun("XGetIconName", <:Caml:Type<(Display * Window * C_Char) -> C_Int>>);;

def_C_fun("XGetInputFocus", <:Caml:Type<(Display * Window * IntRef) -> C_Void>>);;

def_C_fun("XGetKeyboardControl", <:Caml:Type<(Display * XKeyboardState) -> C_Void>>);;

def_C_fun("XGetPointerControl", <:Caml:Type<(Display * IntRef * IntRef * IntRef) -> C_Void>>);;

def_C_fun("XGetPointerMapping", <:Caml:Type<(Display * string * C_Int) -> C_Int>>);;

def_C_fun("XGetScreenSaver", <:Caml:Type<(Display * IntRef * IntRef * IntRef * IntRef) -> C_Void>>);;

def_C_fun("XGetTransientForHint", <:Caml:Type<(Display * Window * Window) -> C_Int>>);;

def_C_fun("XGetWindowProperty", <:Caml:Type<(Display * Window * Atom * C_Long * C_Long * C_Int * Atom * Atom * IntRef * LongRef * LongRef * C_Char) -> C_Int>>);;

def_C_fun("XGetWindowAttributes", <:Caml:Type<(Display * Window * XWindowAttributes) -> C_Int>>);;

def_C_fun("XGrabButton", <:Caml:Type<(Display * C_Int * C_Int * Window * C_Int * C_Int * C_Int * C_Int * Window * Cursor) -> C_Void>>);;

def_C_fun("XGrabKey", <:Caml:Type<(Display * C_Int * C_Int * Window * C_Int * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XGrabKeyboard", <:Caml:Type<(Display * Window * C_Int * C_Int * C_Int * Time) -> C_Int>>);;

def_C_fun("XGrabPointer", <:Caml:Type<(Display * Window * C_Int * C_Int * C_Int * C_Int * Window * Cursor * Time) -> C_Int>>);;

def_C_fun("XGrabServer", <:Caml:Type<(Display) -> C_Void>>);;

def_C_fun("XHeightMMOfScreen", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("XHeightOfScreen", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("XIfEvent", <:Caml:Type<(Display * XEvent * C_Function * string) -> C_Void>>);;

def_C_fun("XImageByteOrder", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("XInstallColormap", <:Caml:Type<(Display * Colormap) -> C_Void>>);;

def_C_fun("XKeysymToKeycode", <:Caml:Type<(Display * KeySym) -> KeyCode>>);;

def_C_fun("XKillClient", <:Caml:Type<(Display * XID) -> C_Void>>);;

def_C_fun("XLookupColor", <:Caml:Type<(Display * Colormap * string * XColor * XColor) -> C_Int>>);;

def_C_fun("XLowerWindow", <:Caml:Type<(Display * Window) -> C_Void>>);;
*)
def_C_fun("XMapRaised", <:Caml:Type<(Display * Window) -> C_Void>>);;

def_C_fun("XMapSubwindows", <:Caml:Type<(Display * Window) -> C_Void>>);;

def_C_fun("XMapWindow", <:Caml:Type<(Display * Window) -> C_Void>>);;
(*
def_C_fun("XMaskEvent", <:Caml:Type<(Display * C_Long * XEvent) -> C_Void>>);;

def_C_fun("XMaxCmapsOfScreen", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("XMinCmapsOfScreen", <:Caml:Type<(Screen) -> C_Int>>);;
*)
def_C_fun("XMoveResizeWindow", <:Caml:Type<(Display * Window * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XMoveWindow", <:Caml:Type<(Display * Window * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XNextEvent", <:Caml:Type<(Display * XEvent) -> C_Void>>);;
(*
def_C_fun("XNoOp", <:Caml:Type<(Display) -> C_Void>>);;

def_C_fun("XParseColor", <:Caml:Type<(Display * Colormap * string * XColor) -> C_Int>>);;

def_C_fun("XParseGeometry", <:Caml:Type<(string * IntRef * IntRef * IntRef * IntRef) -> C_Int>>);;

def_C_fun("XPeekEvent", <:Caml:Type<(Display * XEvent) -> C_Void>>);;

def_C_fun("XPeekIfEvent", <:Caml:Type<(Display * XEvent * C_Function * string) -> C_Void>>);;
*)
def_C_fun("XPending", <:Caml:Type<(Display) -> C_Int>>);;
(*
def_C_fun("XPlanesOfScreen", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("XProtocolRevision", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("XProtocolVersion", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("XPutBackEvent", <:Caml:Type<(Display * XEvent) -> C_Void>>);;
*)
def_C_fun("XPutImage", <:Caml:Type<(Display * Drawable * GC * XImage * C_Int * C_Int * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;
(*
def_C_fun("XQLength", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("XQueryBestCursor", <:Caml:Type<(Display * Drawable * C_Int * C_Int * IntRef * IntRef) -> C_Int>>);;

def_C_fun("XQueryBestSize", <:Caml:Type<(Display * C_Int * Drawable * C_Int * C_Int * IntRef * IntRef) -> C_Int>>);;

def_C_fun("XQueryBestStipple", <:Caml:Type<(Display * Drawable * C_Int * C_Int * IntRef * IntRef) -> C_Int>>);;

def_C_fun("XQueryBestTile", <:Caml:Type<(Display * Drawable * C_Int * C_Int * IntRef * IntRef) -> C_Int>>);;

def_C_fun("XQueryColor", <:Caml:Type<(Display * Colormap * XColor) -> C_Void>>);;

def_C_fun("XQueryColors", <:Caml:Type<(Display * Colormap * XColor * C_Int) -> C_Void>>);;

def_C_fun("XQueryExtension", <:Caml:Type<(Display * string * IntRef * IntRef * IntRef) -> C_Int>>);;

def_C_fun("XQueryKeymap", <:Caml:Type<(Display * string) -> C_Void>>);;

def_C_fun("XQueryPointer", <:Caml:Type<(Display * Window * Window * Window * IntRef * IntRef * IntRef * IntRef * IntRef) -> C_Int>>);;

def_C_fun("XQueryTextExtents", <:Caml:Type<(Display * XID * string * C_Int * IntRef * IntRef * IntRef * XCharStruct) -> C_Void>>);;

def_C_fun("XQueryTextExtents16", <:Caml:Type<(Display * XID * XChar2b * C_Int * IntRef * IntRef * IntRef * XCharStruct) -> C_Void>>);;

def_C_fun("XQueryTree", <:Caml:Type<(Display * Window * Window * Window * Window * IntRef) -> C_Int>>);;
*)
def_C_fun("XRaiseWindow", <:Caml:Type<(Display * Window) -> C_Void>>);;
(*
def_C_fun("XReadBitmapFile", <:Caml:Type<(Display * Drawable * string * IntRef * IntRef * Pixmap * IntRef * IntRef) -> C_Int>>);;

def_C_fun("XRebindKeysym", <:Caml:Type<(Display * KeySym * KeySym * C_Int * string * C_Int) -> C_Void>>);;

def_C_fun("XRecolorCursor", <:Caml:Type<(Display * Cursor * XColor * XColor) -> C_Void>>);;

def_C_fun("XRefreshKeyboardMapping", <:Caml:Type<(XMappingEvent) -> C_Void>>);;

def_C_fun("XRemoveFromSaveSet", <:Caml:Type<(Display * Window) -> C_Void>>);;

def_C_fun("XRemoveHost", <:Caml:Type<(Display * XHostAddress) -> C_Void>>);;

def_C_fun("XRemoveHosts", <:Caml:Type<(Display * XHostAddress * C_Int) -> C_Void>>);;
*)
def_C_fun("XReparentWindow", <:Caml:Type<(Display * Window * Window * C_Int * C_Int) -> C_Void>>);;
(*
def_C_fun("XResetScreenSaver", <:Caml:Type<(Display) -> C_Void>>);;
*)
def_C_fun("XResizeWindow", <:Caml:Type<(Display * Window * C_Int * C_Int) -> C_Void>>);;
(*
def_C_fun("XRestackWindows", <:Caml:Type<(Display * Window * C_Int) -> C_Void>>);;

def_C_fun("XRotateBuffers", <:Caml:Type<(Display * C_Int) -> C_Void>>);;

def_C_fun("XRotateWindowProperties", <:Caml:Type<(Display * Window * Atom * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XScreenCount", <:Caml:Type<(Display) -> C_Int>>);;
*)
def_C_fun("XSelectInput", <:Caml:Type<(Display * Window * C_Long) -> C_Void>>);;
(*
def_C_fun("XSendEvent", <:Caml:Type<(Display * Window * C_Int * C_Long * XEvent) -> C_Int>>);;

def_C_fun("XSetAccessControl", <:Caml:Type<(Display * C_Int) -> C_Void>>);;

def_C_fun("XSetArcMode", <:Caml:Type<(Display * GC * C_Int) -> C_Void>>);;
*)
def_C_fun("XSetBackground", <:Caml:Type<(Display * GC * C_Long) -> C_Void>>);;
(*
def_C_fun("XSetClipMask", <:Caml:Type<(Display * GC * Pixmap) -> C_Void>>);;

def_C_fun("XSetClipOrigin", <:Caml:Type<(Display * GC * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XSetClipRectangles", <:Caml:Type<(Display * GC * C_Int * C_Int * XRectangle * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XSetCloseDownMode", <:Caml:Type<(Display * C_Int) -> C_Void>>);;

def_C_fun("XSetCommand", <:Caml:Type<(Display * Window * C_Char * C_Int) -> C_Void>>);;

def_C_fun("XSetDashes", <:Caml:Type<(Display * GC * C_Int * string * C_Int) -> C_Void>>);;

def_C_fun("XSetFillRule", <:Caml:Type<(Display * GC * C_Int) -> C_Void>>);;
*)
def_C_fun("XSetFillStyle", <:Caml:Type<(Display * GC * C_Int) -> C_Void>>);;
(*
def_C_fun("XSetFont", <:Caml:Type<(Display * GC * Font) -> C_Void>>);;

def_C_fun("XSetFontPath", <:Caml:Type<(Display * C_Char * C_Int) -> C_Void>>);;
*)
def_C_fun("XSetForeground", <:Caml:Type<(Display * GC * C_Long) -> C_Void>>);;
(*
def_C_fun("XSetFunction", <:Caml:Type<(Display * GC * C_Int) -> C_Void>>);;

def_C_fun("XSetGraphicsExposures", <:Caml:Type<(Display * GC * C_Int) -> C_Void>>);;
*)
def_C_fun("XSetIconName", <:Caml:Type<(Display * Window * string) -> C_Void>>);;
(*
def_C_fun("XSetInputFocus", <:Caml:Type<(Display * Window * C_Int * Time) -> C_Void>>);;

def_C_fun("XSetLineAttributes", <:Caml:Type<(Display * GC * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XSetModifierMapping", <:Caml:Type<(Display * XModifierKeymap) -> C_Int>>);;

def_C_fun("XSetPlaneMask", <:Caml:Type<(Display * GC * C_Long) -> C_Void>>);;

def_C_fun("XSetPointerMapping", <:Caml:Type<(Display * string * C_Int) -> C_Int>>);;

def_C_fun("XSetScreenSaver", <:Caml:Type<(Display * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;
*)
def_C_fun("XSetSelectionOwner", <:Caml:Type<(Display * Atom * Window * Time) -> C_Void>>);;
(*
def_C_fun("XSetState", <:Caml:Type<(Display * GC * C_Long * C_Long * C_Int * C_Long) -> C_Void>>);;
*)
def_C_fun("XSetStipple", <:Caml:Type<(Display * GC * Pixmap) -> C_Void>>);;
(*
def_C_fun("XSetSubwindowMode", <:Caml:Type<(Display * GC * C_Int) -> C_Void>>);;

def_C_fun("XSetTSOrigin", <:Caml:Type<(Display * GC * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XSetTile", <:Caml:Type<(Display * GC * Pixmap) -> C_Void>>);;

def_C_fun("XSetWindowBackground", <:Caml:Type<(Display * Window * C_Long) -> C_Void>>);;
*)
def_C_fun("XSetWindowBackgroundPixmap", <:Caml:Type<(Display * Window * Pixmap) -> C_Void>>);;
(*
def_C_fun("XSetWindowBorder", <:Caml:Type<(Display * Window * C_Long) -> C_Void>>);;

def_C_fun("XSetWindowBorderPixmap", <:Caml:Type<(Display * Window * Pixmap) -> C_Void>>);;

def_C_fun("XSetWindowBorderWidth", <:Caml:Type<(Display * Window * C_Int) -> C_Void>>);;

def_C_fun("XSetWindowColormap", <:Caml:Type<(Display * Window * Colormap) -> C_Void>>);;

def_C_fun("XStoreBuffer", <:Caml:Type<(Display * string * C_Int * C_Int) -> C_Void>>);;
*)
def_C_fun("XStoreBytes", <:Caml:Type<(Display * string * C_Int) -> C_Void>>);;

def_C_fun("XStoreColor", <:Caml:Type<(Display * Colormap * XColor) -> C_Void>>);;
(*
def_C_fun("XStoreColors", <:Caml:Type<(Display * Colormap * XColor * C_Int) -> C_Void>>);;
*)
def_C_fun("XStoreName", <:Caml:Type<(Display * Window * string) -> C_Void>>);;
(*
def_C_fun("XStoreNamedColor", <:Caml:Type<(Display * Colormap * string * C_Long * C_Int) -> C_Void>>);;

def_C_fun("XSync", <:Caml:Type<(Display * C_Int) -> C_Void>>);;

def_C_fun("XTextExtents", <:Caml:Type<(XFontStruct * string * C_Int * IntRef * IntRef * IntRef * XCharStruct) -> C_Void>>);;

def_C_fun("XTextExtents16", <:Caml:Type<(XFontStruct * XChar2b * C_Int * IntRef * IntRef * IntRef * XCharStruct) -> C_Void>>);;
*)
def_C_fun("XTextWidth", <:Caml:Type<(XFontStruct * string * C_Int) -> C_Int>>);;
(*
def_C_fun("XTextWidth16", <:Caml:Type<(XFontStruct * XChar2b * C_Int) -> C_Int>>);;

def_C_fun("XTranslateCoordinates", <:Caml:Type<(Display * Window * Window * C_Int * C_Int * IntRef * IntRef * Window) -> C_Int>>);;

def_C_fun("XUndefineCursor", <:Caml:Type<(Display * Window) -> C_Void>>);;

def_C_fun("XUngrabButton", <:Caml:Type<(Display * C_Int * C_Int * Window) -> C_Void>>);;

def_C_fun("XUngrabKey", <:Caml:Type<(Display * C_Int * C_Int * Window) -> C_Void>>);;

def_C_fun("XUngrabKeyboard", <:Caml:Type<(Display * Time) -> C_Void>>);;

def_C_fun("XUngrabPointer", <:Caml:Type<(Display * Time) -> C_Void>>);;

def_C_fun("XUngrabServer", <:Caml:Type<(Display) -> C_Void>>);;

def_C_fun("XUninstallColormap", <:Caml:Type<(Display * Colormap) -> C_Void>>);;

def_C_fun("XUnloadFont", <:Caml:Type<(Display * Font) -> C_Void>>);;

def_C_fun("XUnmapSubwindows", <:Caml:Type<(Display * Window) -> C_Void>>);;
*)
def_C_fun("XUnmapWindow", <:Caml:Type<(Display * Window) -> C_Void>>);;
(*
def_C_fun("XVendorRelease", <:Caml:Type<(Display) -> C_Int>>);;

def_C_fun("XWarpPointer", <:Caml:Type<(Display * Window * Window * C_Int * C_Int * C_Int * C_Int * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XWidthMMOfScreen", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("XWidthOfScreen", <:Caml:Type<(Screen) -> C_Int>>);;

def_C_fun("XWindowEvent", <:Caml:Type<(Display * Window * C_Long * XEvent) -> C_Void>>);;

def_C_fun("XWriteBitmapFile", <:Caml:Type<(Display * string * Pixmap * C_Int * C_Int * C_Int * C_Int) -> C_Int>>);;
*)
type XSizeHints;;
def_C_fun("alloc_XSizeHints", <:Caml:Type<(C_Void) -> XSizeHints>>);;
(*
def_C_fun("free_XSizeHints", <:Caml:Type<(XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_win_gravity", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_win_gravity", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_base_height", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_base_height", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_base_width", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_base_width", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_max_aspect_y", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_max_aspect_y", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_max_aspect_x", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_max_aspect_x", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_min_aspect_y", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_min_aspect_y", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_min_aspect_x", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_min_aspect_x", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_height_inc", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_height_inc", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_width_inc", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_width_inc", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_max_height", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_max_height", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_max_width", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_max_width", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_min_height", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_min_height", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_min_width", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_min_width", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_height", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_height", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_width", <:Caml:Type<(XSizeHints) -> C_Int>>);;

def_C_fun("set_XSizeHints_width", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;

def_C_fun("XSizeHints_y", <:Caml:Type<(XSizeHints) -> C_Int>>);;
*)
def_C_fun("set_XSizeHints_y", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;
(*
def_C_fun("XSizeHints_x", <:Caml:Type<(XSizeHints) -> C_Int>>);;
*)
def_C_fun("set_XSizeHints_x", <:Caml:Type<(C_Int * XSizeHints) -> C_Void>>);;
(*
def_C_fun("XSizeHints_flags", <:Caml:Type<(XSizeHints) -> C_Long>>);;
*)
def_C_fun("set_XSizeHints_flags", <:Caml:Type<(C_Long * XSizeHints) -> C_Void>>);;

type XWMHints;;
def_C_fun("alloc_XWMHints", <:Caml:Type<(C_Void) -> XWMHints>>);;
(*
def_C_fun("free_XWMHints", <:Caml:Type<(XWMHints) -> C_Void>>);;

def_C_fun("XWMHints_window_group", <:Caml:Type<(XWMHints) -> XID>>);;

def_C_fun("set_XWMHints_window_group", <:Caml:Type<(XID * XWMHints) -> C_Void>>);;

def_C_fun("XWMHints_icon_mask", <:Caml:Type<(XWMHints) -> Pixmap>>);;

def_C_fun("set_XWMHints_icon_mask", <:Caml:Type<(Pixmap * XWMHints) -> C_Void>>);;

def_C_fun("XWMHints_icon_y", <:Caml:Type<(XWMHints) -> C_Int>>);;

def_C_fun("set_XWMHints_icon_y", <:Caml:Type<(C_Int * XWMHints) -> C_Void>>);;

def_C_fun("XWMHints_icon_x", <:Caml:Type<(XWMHints) -> C_Int>>);;

def_C_fun("set_XWMHints_icon_x", <:Caml:Type<(C_Int * XWMHints) -> C_Void>>);;

def_C_fun("XWMHints_icon_window", <:Caml:Type<(XWMHints) -> Window>>);;

def_C_fun("set_XWMHints_icon_window", <:Caml:Type<(Window * XWMHints) -> C_Void>>);;

def_C_fun("XWMHints_icon_pixmap", <:Caml:Type<(XWMHints) -> Pixmap>>);;

def_C_fun("set_XWMHints_icon_pixmap", <:Caml:Type<(Pixmap * XWMHints) -> C_Void>>);;

def_C_fun("XWMHints_initial_state", <:Caml:Type<(XWMHints) -> C_Int>>);;

def_C_fun("set_XWMHints_initial_state", <:Caml:Type<(C_Int * XWMHints) -> C_Void>>);;

def_C_fun("XWMHints_input", <:Caml:Type<(XWMHints) -> C_Int>>);;
*)
def_C_fun("set_XWMHints_input", <:Caml:Type<(C_Int * XWMHints) -> C_Void>>);;
(*
def_C_fun("XWMHints_flags", <:Caml:Type<(XWMHints) -> C_Long>>);;
*)
def_C_fun("set_XWMHints_flags", <:Caml:Type<(C_Long * XWMHints) -> C_Void>>);;
(*
type XTextProperty;;
def_C_fun("alloc_XTextProperty", <:Caml:Type<(C_Void) -> XTextProperty>>);;

def_C_fun("free_XTextProperty", <:Caml:Type<(XTextProperty) -> C_Void>>);;

def_C_fun("XTextProperty_nitems", <:Caml:Type<(XTextProperty) -> C_Long>>);;

def_C_fun("set_XTextProperty_nitems", <:Caml:Type<(C_Long * XTextProperty) -> C_Void>>);;

def_C_fun("XTextProperty_format", <:Caml:Type<(XTextProperty) -> C_Int>>);;

def_C_fun("set_XTextProperty_format", <:Caml:Type<(C_Int * XTextProperty) -> C_Void>>);;

def_C_fun("XTextProperty_encoding", <:Caml:Type<(XTextProperty) -> Atom>>);;

def_C_fun("set_XTextProperty_encoding", <:Caml:Type<(Atom * XTextProperty) -> C_Void>>);;

def_C_fun("XTextProperty_value", <:Caml:Type<(XTextProperty) -> string>>);;

def_C_fun("set_XTextProperty_value", <:Caml:Type<(string * XTextProperty) -> C_Void>>);;

type XIconSize;;
def_C_fun("alloc_XIconSize", <:Caml:Type<(C_Void) -> XIconSize>>);;

def_C_fun("free_XIconSize", <:Caml:Type<(XIconSize) -> C_Void>>);;

def_C_fun("XIconSize_height_inc", <:Caml:Type<(XIconSize) -> C_Int>>);;

def_C_fun("set_XIconSize_height_inc", <:Caml:Type<(C_Int * XIconSize) -> C_Void>>);;

def_C_fun("XIconSize_width_inc", <:Caml:Type<(XIconSize) -> C_Int>>);;

def_C_fun("set_XIconSize_width_inc", <:Caml:Type<(C_Int * XIconSize) -> C_Void>>);;

def_C_fun("XIconSize_max_height", <:Caml:Type<(XIconSize) -> C_Int>>);;

def_C_fun("set_XIconSize_max_height", <:Caml:Type<(C_Int * XIconSize) -> C_Void>>);;

def_C_fun("XIconSize_max_width", <:Caml:Type<(XIconSize) -> C_Int>>);;

def_C_fun("set_XIconSize_max_width", <:Caml:Type<(C_Int * XIconSize) -> C_Void>>);;

def_C_fun("XIconSize_min_height", <:Caml:Type<(XIconSize) -> C_Int>>);;

def_C_fun("set_XIconSize_min_height", <:Caml:Type<(C_Int * XIconSize) -> C_Void>>);;

def_C_fun("XIconSize_min_width", <:Caml:Type<(XIconSize) -> C_Int>>);;

def_C_fun("set_XIconSize_min_width", <:Caml:Type<(C_Int * XIconSize) -> C_Void>>);;

type XClassHint;;
def_C_fun("alloc_XClassHint", <:Caml:Type<(C_Void) -> XClassHint>>);;

def_C_fun("free_XClassHint", <:Caml:Type<(XClassHint) -> C_Void>>);;

def_C_fun("XClassHint_res_class", <:Caml:Type<(XClassHint) -> string>>);;

def_C_fun("set_XClassHint_res_class", <:Caml:Type<(string * XClassHint) -> C_Void>>);;

def_C_fun("XClassHint_res_name", <:Caml:Type<(XClassHint) -> string>>);;

def_C_fun("set_XClassHint_res_name", <:Caml:Type<(string * XClassHint) -> C_Void>>);;

type XComposeStatus;;
def_C_fun("alloc_XComposeStatus", <:Caml:Type<(C_Void) -> XComposeStatus>>);;

def_C_fun("free_XComposeStatus", <:Caml:Type<(XComposeStatus) -> C_Void>>);;

def_C_fun("XComposeStatus_chars_matched", <:Caml:Type<(XComposeStatus) -> C_Int>>);;

def_C_fun("set_XComposeStatus_chars_matched", <:Caml:Type<(C_Int * XComposeStatus) -> C_Void>>);;

def_C_fun("XComposeStatus_compose_ptr", <:Caml:Type<(XComposeStatus) -> string>>);;

def_C_fun("set_XComposeStatus_compose_ptr", <:Caml:Type<(string * XComposeStatus) -> C_Void>>);;

type Region;;
def_C_fun("Region", <:Caml:Type<(Region) -> C_Pointer>>);;

def_C_fun("set_Region", <:Caml:Type<(C_Pointer * Region) -> C_Void>>);;

type XVisualInfo;;
def_C_fun("alloc_XVisualInfo", <:Caml:Type<(C_Void) -> XVisualInfo>>);;

def_C_fun("free_XVisualInfo", <:Caml:Type<(XVisualInfo) -> C_Void>>);;

def_C_fun("XVisualInfo_bits_per_rgb", <:Caml:Type<(XVisualInfo) -> C_Int>>);;

def_C_fun("set_XVisualInfo_bits_per_rgb", <:Caml:Type<(C_Int * XVisualInfo) -> C_Void>>);;

def_C_fun("XVisualInfo_colormap_size", <:Caml:Type<(XVisualInfo) -> C_Int>>);;

def_C_fun("set_XVisualInfo_colormap_size", <:Caml:Type<(C_Int * XVisualInfo) -> C_Void>>);;

def_C_fun("XVisualInfo_blue_mask", <:Caml:Type<(XVisualInfo) -> C_Long>>);;

def_C_fun("set_XVisualInfo_blue_mask", <:Caml:Type<(C_Long * XVisualInfo) -> C_Void>>);;

def_C_fun("XVisualInfo_green_mask", <:Caml:Type<(XVisualInfo) -> C_Long>>);;

def_C_fun("set_XVisualInfo_green_mask", <:Caml:Type<(C_Long * XVisualInfo) -> C_Void>>);;

def_C_fun("XVisualInfo_red_mask", <:Caml:Type<(XVisualInfo) -> C_Long>>);;

def_C_fun("set_XVisualInfo_red_mask", <:Caml:Type<(C_Long * XVisualInfo) -> C_Void>>);;

def_C_fun("XVisualInfo_class", <:Caml:Type<(XVisualInfo) -> C_Int>>);;

def_C_fun("set_XVisualInfo_class", <:Caml:Type<(C_Int * XVisualInfo) -> C_Void>>);;

def_C_fun("XVisualInfo_depth", <:Caml:Type<(XVisualInfo) -> C_Int>>);;

def_C_fun("set_XVisualInfo_depth", <:Caml:Type<(C_Int * XVisualInfo) -> C_Void>>);;

def_C_fun("XVisualInfo_screen", <:Caml:Type<(XVisualInfo) -> C_Int>>);;

def_C_fun("set_XVisualInfo_screen", <:Caml:Type<(C_Int * XVisualInfo) -> C_Void>>);;

def_C_fun("XVisualInfo_visualid", <:Caml:Type<(XVisualInfo) -> VisualID>>);;

def_C_fun("set_XVisualInfo_visualid", <:Caml:Type<(VisualID * XVisualInfo) -> C_Void>>);;

def_C_fun("XVisualInfo_visual", <:Caml:Type<(XVisualInfo) -> Visual>>);;

def_C_fun("set_XVisualInfo_visual", <:Caml:Type<(Visual * XVisualInfo) -> C_Void>>);;

type XStandardColormap;;
def_C_fun("alloc_XStandardColormap", <:Caml:Type<(C_Void) -> XStandardColormap>>);;

def_C_fun("free_XStandardColormap", <:Caml:Type<(XStandardColormap) -> C_Void>>);;

def_C_fun("XStandardColormap_killid", <:Caml:Type<(XStandardColormap) -> XID>>);;

def_C_fun("set_XStandardColormap_killid", <:Caml:Type<(XID * XStandardColormap) -> C_Void>>);;

def_C_fun("XStandardColormap_visualid", <:Caml:Type<(XStandardColormap) -> VisualID>>);;

def_C_fun("set_XStandardColormap_visualid", <:Caml:Type<(VisualID * XStandardColormap) -> C_Void>>);;

def_C_fun("XStandardColormap_base_pixel", <:Caml:Type<(XStandardColormap) -> C_Long>>);;

def_C_fun("set_XStandardColormap_base_pixel", <:Caml:Type<(C_Long * XStandardColormap) -> C_Void>>);;

def_C_fun("XStandardColormap_blue_mult", <:Caml:Type<(XStandardColormap) -> C_Long>>);;

def_C_fun("set_XStandardColormap_blue_mult", <:Caml:Type<(C_Long * XStandardColormap) -> C_Void>>);;

def_C_fun("XStandardColormap_blue_max", <:Caml:Type<(XStandardColormap) -> C_Long>>);;

def_C_fun("set_XStandardColormap_blue_max", <:Caml:Type<(C_Long * XStandardColormap) -> C_Void>>);;

def_C_fun("XStandardColormap_green_mult", <:Caml:Type<(XStandardColormap) -> C_Long>>);;

def_C_fun("set_XStandardColormap_green_mult", <:Caml:Type<(C_Long * XStandardColormap) -> C_Void>>);;

def_C_fun("XStandardColormap_green_max", <:Caml:Type<(XStandardColormap) -> C_Long>>);;

def_C_fun("set_XStandardColormap_green_max", <:Caml:Type<(C_Long * XStandardColormap) -> C_Void>>);;

def_C_fun("XStandardColormap_red_mult", <:Caml:Type<(XStandardColormap) -> C_Long>>);;

def_C_fun("set_XStandardColormap_red_mult", <:Caml:Type<(C_Long * XStandardColormap) -> C_Void>>);;

def_C_fun("XStandardColormap_red_max", <:Caml:Type<(XStandardColormap) -> C_Long>>);;

def_C_fun("set_XStandardColormap_red_max", <:Caml:Type<(C_Long * XStandardColormap) -> C_Void>>);;

def_C_fun("XStandardColormap_colormap", <:Caml:Type<(XStandardColormap) -> Colormap>>);;

def_C_fun("set_XStandardColormap_colormap", <:Caml:Type<(Colormap * XStandardColormap) -> C_Void>>);;

type XContext == C_Int;;
def_C_fun("XSaveContext", <:Caml:Type<(Display * Window * XContext * string) -> C_Int>>);;

def_C_fun("XFindContext", <:Caml:Type<(Display * Window * XContext * caddr_t) -> C_Int>>);;

def_C_fun("XDeleteContext", <:Caml:Type<(Display * Window * XContext) -> C_Int>>);;

def_C_fun("XGetWMHints", <:Caml:Type<(Display * Window) -> XWMHints>>);;

def_C_fun("XCreateRegion", <:Caml:Type<(C_Void) -> Region>>);;

def_C_fun("XPolygonRegion", <:Caml:Type<(XPoint * C_Int * C_Int) -> Region>>);;

def_C_fun("XGetVisualInfo", <:Caml:Type<(Display * C_Long * XVisualInfo * IntRef) -> XVisualInfo>>);;

def_C_fun("XAllocSizeHints", <:Caml:Type<(C_Void) -> XSizeHints>>);;

def_C_fun("XAllocStandardColormap", <:Caml:Type<(C_Void) -> XStandardColormap>>);;

def_C_fun("XAllocWMHints", <:Caml:Type<(C_Void) -> XWMHints>>);;

def_C_fun("XAllocClassHint", <:Caml:Type<(C_Void) -> XClassHint>>);;

def_C_fun("XAllocIconSize", <:Caml:Type<(C_Void) -> XIconSize>>);;

def_C_fun("XGetWMSizeHints", <:Caml:Type<(Display * Window * XSizeHints * LongRef * Atom) -> C_Int>>);;

def_C_fun("XGetWMNormalHints", <:Caml:Type<(Display * Window * XSizeHints * LongRef) -> C_Int>>);;

def_C_fun("XGetRGBColormaps", <:Caml:Type<(Display * Window * XStandardColormap * IntRef * Atom) -> C_Int>>);;

def_C_fun("XGetTextProperty", <:Caml:Type<(Display * Window * XTextProperty * Atom) -> C_Int>>);;

def_C_fun("XGetWMName", <:Caml:Type<(Display * Window * XTextProperty) -> C_Int>>);;

def_C_fun("XGetWMIconName", <:Caml:Type<(Display * Window * XTextProperty) -> C_Int>>);;

def_C_fun("XGetWMClientMachine", <:Caml:Type<(Display * Window * XTextProperty) -> C_Int>>);;

def_C_fun("XSetWMProperties", <:Caml:Type<(Display * Window * XTextProperty * XTextProperty * C_Char * C_Int * XSizeHints * XWMHints * XClassHint) -> C_Void>>);;

def_C_fun("XSetWMSizeHints", <:Caml:Type<(Display * Window * XSizeHints * Atom) -> C_Void>>);;

def_C_fun("XSetWMNormalHints", <:Caml:Type<(Display * Window * XSizeHints) -> C_Void>>);;

def_C_fun("XSetRGBColormaps", <:Caml:Type<(Display * Window * XStandardColormap * C_Int * Atom) -> C_Void>>);;

def_C_fun("XSetTextProperty", <:Caml:Type<(Display * Window * XTextProperty * Atom) -> C_Void>>);;

def_C_fun("XSetWMName", <:Caml:Type<(Display * Window * XTextProperty) -> C_Void>>);;

def_C_fun("XSetWMIconName", <:Caml:Type<(Display * Window * XTextProperty) -> C_Void>>);;

def_C_fun("XSetWMClientMachine", <:Caml:Type<(Display * Window * XTextProperty) -> C_Void>>);;

def_C_fun("XStringListToTextProperty", <:Caml:Type<(C_Char * C_Int * XTextProperty) -> C_Int>>);;

def_C_fun("XTextPropertyToStringList", <:Caml:Type<(XTextProperty * C_Char * IntRef) -> C_Int>>);;

def_C_fun("XClipBox", <:Caml:Type<(Region * XRectangle) -> C_Void>>);;

def_C_fun("XDestroyRegion", <:Caml:Type<(Region) -> C_Void>>);;

def_C_fun("XEmptyRegion", <:Caml:Type<(Region) -> C_Void>>);;

def_C_fun("XEqualRegion", <:Caml:Type<(Region * Region) -> C_Void>>);;

def_C_fun("XGetClassHint", <:Caml:Type<(Display * Window * XClassHint) -> C_Int>>);;

def_C_fun("XGetIconSizes", <:Caml:Type<(Display * Window * XIconSize * IntRef) -> C_Int>>);;

def_C_fun("XGetNormalHints", <:Caml:Type<(Display * Window * XSizeHints) -> C_Int>>);;

def_C_fun("XGetSizeHints", <:Caml:Type<(Display * Window * XSizeHints * Atom) -> C_Int>>);;

def_C_fun("XGetStandardColormap", <:Caml:Type<(Display * Window * XStandardColormap * Atom) -> C_Int>>);;

def_C_fun("XGetZoomHints", <:Caml:Type<(Display * Window * XSizeHints) -> C_Int>>);;

def_C_fun("XIntersectRegion", <:Caml:Type<(Region * Region * Region) -> C_Void>>);;

def_C_fun("XLookupString", <:Caml:Type<(XKeyEvent * string * C_Int * KeySym * XComposeStatus) -> C_Int>>);;

def_C_fun("XMatchVisualInfo", <:Caml:Type<(Display * C_Int * C_Int * C_Int * XVisualInfo) -> C_Int>>);;

def_C_fun("XOffsetRegion", <:Caml:Type<(Region * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XPointInRegion", <:Caml:Type<(Region * C_Int * C_Int) -> C_Int>>);;

def_C_fun("XRectInRegion", <:Caml:Type<(Region * C_Int * C_Int * C_Int * C_Int) -> C_Int>>);;

def_C_fun("XSetClassHint", <:Caml:Type<(Display * Window * XClassHint) -> C_Void>>);;

def_C_fun("XSetIconSizes", <:Caml:Type<(Display * Window * XIconSize * C_Int) -> C_Void>>);;
*)
def_C_fun("XSetNormalHints", <:Caml:Type<(Display * Window * XSizeHints) -> C_Void>>);;
(*
def_C_fun("XSetSizeHints", <:Caml:Type<(Display * Window * XSizeHints * Atom) -> C_Void>>);;

def_C_fun("XSetStandardProperties", <:Caml:Type<(Display * Window * string * string * Pixmap * C_Char * C_Int * XSizeHints) -> C_Void>>);;
*)
def_C_fun("XSetWMHints", <:Caml:Type<(Display * Window * XWMHints) -> C_Void>>);;
(*
def_C_fun("XSetRegion", <:Caml:Type<(Display * GC * Region) -> C_Void>>);;

def_C_fun("XSetStandardColormap", <:Caml:Type<(Display * Window * XStandardColormap * Atom) -> C_Void>>);;

def_C_fun("XSetZoomHints", <:Caml:Type<(Display * Window * XSizeHints) -> C_Void>>);;

def_C_fun("XShrinkRegion", <:Caml:Type<(Region * C_Int * C_Int) -> C_Void>>);;

def_C_fun("XSubtractRegion", <:Caml:Type<(Region * Region * Region) -> C_Void>>);;

def_C_fun("XUnionRectWithRegion", <:Caml:Type<(XRectangle * Region * Region) -> C_Void>>);;

def_C_fun("XUnionRegion", <:Caml:Type<(Region * Region * Region) -> C_Void>>);;

def_C_fun("XWMGeometry", <:Caml:Type<(Display * C_Int * string * string * C_Int * XSizeHints * IntRef * IntRef * IntRef * IntRef * IntRef) -> C_Int>>);;

def_C_fun("XXorRegion", <:Caml:Type<(Region * Region * Region) -> C_Void>>);;


*)
external_address_cache false;;
