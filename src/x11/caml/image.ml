(* $Id: image.ml,v 8.2 91/06/19 19:43:46 ddr Exp $
 *
 * Rogloglo Toolkit: images
 *
 * $Log:	image.ml,v $
 * Revision 8.2  91/06/19  19:43:46  ddr
 * - merge avec zinc 1.3
 * 
 * Revision 8.1  91/06/15  10:27:33  ddr
 * - merge avec zinc
 * 
 *)

#standard arith false;;
#fast arith false;;

define_external_function ("graphics_create_image",
  <:CAML:Type<Display * Visual * C_Int * C_Int * C_Int * C_Int * C_Int * C_Int * C_Int -> XImage>>,
  "ML_graphics_create_image");;
define_external_function ("graphics_image_error", <:CAML:Type<unit -> string>>, "ML_graphics_image_error");;
define_external_function ("graphics_validate_image", <:CAML:Type<XImage * C_Long -> string>>, "ML_graphics_validate_image");;
define_external_function ("graphics_free_image", <:CAML:Type<XImage -> string>>, "ML_graphics_free_image");;
define_external_function ("graphics_put_image",
  <:CAML:Type<Display * Drawable * GC * XImage * string * C_Long * C_Int * C_Int * C_Int * C_Int * C_Int * C_Int -> string>>,
  "ML_graphics_put_image");;
let graphics_require message = if message <> "" then failwith message;;
let free_XImage image = graphics_require (graphics_free_image image); void;;
let XCreateEmptyImage args =
  let image = graphics_create_image args in
  if is_null image then failwith (graphics_image_error ()); image;;
let XPutImageWithData(a,b,c,image,data,f,g,h,i,j,k) =
  graphics_require (graphics_put_image (a,b,c,image,data,CLONG (length_string data),f,g,h,i,j,k));
  void;;
(* end *)

type image = {
  ximage      : XImage;
  im_data     : string
}
;;

let rt_create_image(xd, data, width, height, depth) =
  let xdm = xd.xdm in
  let image = XCreateEmptyImage(
    xdm.dpy, xdm.vis, CINT depth,
    (if depth = 1 then XYBitmap else ZPixmap), Zero_Int,
    CINT width, CINT height, CINT 8, Zero_Int
  ) in
  let error = graphics_validate_image (image, CLONG (length_string data)) in
  if error <> "" then (free_XImage image; failwith error);
  set_XImage_bitmap_bit_order(LSBFirst, image);
  set_XImage_byte_order(LSBFirst, image);
  xdm.end_func <- (function () ->
    free_XImage image;
    ()
  ) :: xdm.end_func;
  {ximage = image; im_data = data}
;;

let rt_put_image(draw, image, s_x, s_y, d_x, d_y, width, height) =
  let ximage = image.ximage and im_data = image.im_data in
  let xdm, draw = match draw with
    C'WidgetDr wid -> wid.wid_xd.xdm, wid.win
  | C'PixmapDr pixm -> pixm.pixm_xdm, pixm.pixmap in
  XPutImageWithData(xdm.dpy, draw, xdm.gc, ximage, im_data,
    CINT s_x, CINT s_y,
    CINT d_x, CINT d_y, CINT width, CINT height
  );
  ()
;;
