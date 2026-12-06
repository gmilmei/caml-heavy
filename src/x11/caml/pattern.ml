(* $Id: pattern.ml,v 8.1 91/06/15 10:29:27 ddr Exp $
 *
 * Rogloglo Toolkit: patterns
 *
 * $Log:	pattern.ml,v $
 * Revision 8.1  91/06/15  10:29:27  ddr
 * - merge avec zinc
 * 
 *)

#standard arith false;;
#fast arith false;;

type pattern = {
  patt_xdm    : xdata_m;
  pattern     : Pixmap
}
;;

let rt_create_pattern(xd, data, width, height) =
  if width < 1 or height < 1 or width > 65535 or height > 65535 then
    failwith "rt_create_pattern: invalid size";
  if length_string data < ((width + 7) quo 8) * height then
    failwith "rt_create_pattern: pixel string is too short";
  let xdm = xd.xdm in
  let pixm = XCreateBitmapFromData(xdm.dpy, xdm.rootw, data,
    CINT width, CINT height
  ) in
  xdm.end_func <- (fun () -> XFreePixmap (xdm.dpy, pixm); ()) :: xdm.end_func;
  {patt_xdm = xdm; pattern = pixm}  
;;

let rt_select_pattern patt =
  let xdm = patt.patt_xdm in
  XSetStipple(xdm.dpy, xdm.gc, patt.pattern);
  XSetFillStyle(xdm.dpy, xdm.gc, FillOpaqueStippled);
  ()
;;
