let dpy = xd.xdm.dpy;;
let canvas = rt_create_pixmap (xd, 64, 64);;
let drawing = PixmapDr canvas;;
let pixel x y = probe_pixel (dpy, canvas.pixmap, CINT x, CINT y);;
XSetForeground (dpy, xd.xdm.gc, xd.xdm.white);;
rt_fill_rectangle (drawing, 0, 0, 64, 64);;
XSetForeground (dpy, xd.xdm.gc, xd.xdm.black);;
rt_draw_point (drawing, 3, 4);;
rt_draw_line (drawing, 1, 30, 25, 30);;
rt_fill_rectangle (drawing, 10, 10, 10, 10);;
x11_sync dpy;;
let point_pixel = pixel 3 4 = xd.xdm.black && pixel 4 4 = xd.xdm.white;;
let line_pixel = pixel 15 30 = xd.xdm.black;;
let rectangle_pixel = pixel 12 12 = xd.xdm.black && pixel 9 12 = xd.xdm.white;;
let rec long_path n = if n < 0 then [] else (n,40) :: long_path (n - 1);;
rt_draw_lines (drawing, long_path 32);;
let ticks = [0;2;4;6;8;10;12;14;16;18;20];;
let polygon = map (fun n -> (35+n,5)) ticks
  @ map (fun n -> (55,5+n)) (tl ticks)
  @ map (fun n -> (55-n,25)) (tl ticks)
  @ map (fun n -> (35,25-n)) [2;4;6;8;10;12;14;16;18];;
rt_fill_polygon (drawing, polygon);;
rt_draw_lines (drawing, []);;
x11_sync dpy;;
let long_polyline = pixel 0 40 = xd.xdm.black && pixel 32 40 = xd.xdm.black;;
let large_polygon = pixel 45 15 = xd.xdm.black && pixel 34 15 = xd.xdm.white;;
let read_pixels filename count =
  let channel = file_open filename 0 in
  let data = make_string count ` ` in
  let received = file_read channel data in
  file_close channel;
  if received <> count then failwith "pixel fixture is incomplete"; data;;
let bitmap_data = read_pixels (graphics_directory ^ "/bitmap") 2;;
let bitmap = rt_create_image (xd, bitmap_data, 8, 2, 1);;
let image_detached_initially = num_of_C_Int (probe_detached bitmap.ximage) = 1;;
rt_put_image (drawing, bitmap, 0, 0, 0, 50, 8, 2);;
x11_sync dpy;;
let bitmap_pixels = pixel 0 50 = xd.xdm.black && pixel 1 50 = xd.xdm.white
  && pixel 0 51 = xd.xdm.white && pixel 1 51 = xd.xdm.black;;
let image_detached_after_put = num_of_C_Int (probe_detached bitmap.ximage) = 1;;
let replacement = file_open (graphics_directory ^ "/replacement") 0;;
file_read replacement bitmap_data;;
file_close replacement;;
gc false;;
rt_put_image (drawing, bitmap, 0, 0, 8, 50, 8, 2);;
x11_sync dpy;;
let image_after_gc_and_mutation = pixel 8 50 = xd.xdm.black && pixel 9 50 = xd.xdm.black
  && pixel 8 51 = xd.xdm.white;;
let full_data = read_pixels (graphics_directory ^ "/pixels") 32;;
let full_image = rt_create_image (xd, full_data, 4, 2, 24);;
rt_put_image (drawing, full_image, 0, 0, 20, 50, 4, 2);;
x11_sync dpy;;
let full_depth_pixels = pixel 20 50 = xd.xdm.black && pixel 21 50 = xd.xdm.white
  && pixel 20 51 = xd.xdm.white;;
let live_images = num_of_C_Int (probe_images ());;
let short_image_rejected = try rt_create_image (xd, "x", 8, 2, 1); false with failure _ -> true;;
let invalid_image_size = try rt_create_image (xd, "x", 0, 2, 1); false with failure _ -> true;;
let invalid_image_rectangle = try rt_put_image (drawing, bitmap, 7, 0, 0, 0, 2, 1); false with failure _ -> true;;
let no_failed_image_leaks = num_of_C_Int (probe_images ()) = live_images;;
let short_pattern_rejected = try rt_create_pattern (xd, "x", 16, 2); false with failure _ -> true;;
let pattern = rt_create_pattern (xd, read_pixels (graphics_directory ^ "/bitmap") 2, 8, 2);;
rt_select_pattern pattern;;
rt_fill_rectangle (drawing, 32, 50, 16, 4);;
x11_sync dpy;;
let stippled_pixels = pixel 32 50 = xd.xdm.black && pixel 33 50 = xd.xdm.white
  && pixel 32 51 = xd.xdm.white && pixel 33 51 = xd.xdm.black;;
XSetFillStyle (dpy, xd.xdm.gc, FillSolid);;
XFreePixmap (dpy, canvas.pixmap);;
