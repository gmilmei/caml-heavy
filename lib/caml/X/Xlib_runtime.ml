#standard arith false;;
#fast arith false;;
external_address_cache true;;

(*
 * correct the types of a few functions
 *
 * these three are problems
def_C_fun("Display_atoms", <:Caml:Type<(Display) -> C_Pointer>>);;
def_C_fun("set_Display_atoms", <:Caml:Type<(C_Pointer * Display)->C_Void>>);;

def_C_fun("Display_key_bindings", <:Caml:Type<(Display) -> C_Pointer>>);;
def_C_fun("set_Display_key_bindings", <:Caml:Type<(C_Pointer * Display) -> C_Void>>);;

def_C_fun("Display_db", <:Caml:Type<(Display) -> C_Pointer>>);;
def_C_fun("set_Display_db", <:Caml:Type<(C_Pointer * Display) -> C_Void>>);;

 *)
(*
def_C_fun("XExtData_next", <:Caml:Type<(XExtData) -> XExtData>>);;

def_C_fun("set_XExtData_next", <:Caml:Type<(XExtData * XExtData) -> C_Void>>);;

def_C_fun("_XExtension_next", <:Caml:Type<(_XExtension) -> _XExtension>>);;

def_C_fun("set__XExtension_next", <:Caml:Type<(_XExtension * _XExtension) -> C_Void>>);;

def_C_fun("Screen_display", <:Caml:Type<(Screen) -> Display>>);;

def_C_fun("set_Screen_display", <:Caml:Type<(Display * Screen) -> C_Void>>);;

def_C_fun("Display_tail", <:Caml:Type<(Display) -> _XQEvent>>);;

def_C_fun("set_Display_tail", <:Caml:Type<(_XQEvent * Display) -> C_Void>>);;

def_C_fun("Display_head", <:Caml:Type<(Display) -> _XQEvent>>);;

def_C_fun("set_Display_head", <:Caml:Type<(_XQEvent * Display) -> C_Void>>);;

def_C_fun("Display_next", <:Caml:Type<(Display) -> Display>>);;

def_C_fun("set_Display_next", <:Caml:Type<(Display * Display) -> C_Void>>);;

def_C_fun("_XQEvent_next", <:Caml:Type<(_XQEvent) -> _XQEvent>>);;

def_C_fun("set__XQEvent_next", <:Caml:Type<(_XQEvent * _XQEvent) -> C_Void>>);;

def_C_fun("XAddToExtensionList", <:Caml:Type<(C_Pointer * XExtData) -> C_Void>>);;

(* this is an expanded macro, defined in Xlib_runtime.c *)
def_C_fun("XAllocID", <:Caml:Type<Display -> XID>>);;

(* this is an extra utility routine *)
def_C_fun("C_String", <:Caml:Type<string -> string>>);;

(* here's some stuff from Xutil.h *)
def_C_fun("XGetPixel", <:Caml:Type<(XImage * C_Int * C_Int) -> C_Long>>);;
def_C_fun("XPutPixel",
	  <:Caml:Type<(XImage * C_Int * C_Int * C_Long) -> C_Void>>);;
def_C_fun("XDestroyImage", <:Caml:Type<XImage -> C_Void>>);;
def_C_fun("XSubImage",
	<:Caml:Type<(XImage * C_Int * C_Int * C_Int * C_Int) -> XImage>>);;
def_C_fun("XAddPixel", <:Caml:Type<(XImage * C_Long) -> C_Void>>);;
*)
def_C_fun("XInitialize", <:Caml:Type<C_Void -> C_Void>>);;
(*
XInitialize (C_Void());; (* this sets up the error handlers *)
*)
(*
(*
 * this is stuff to make it easyer to work in C
 *)
*)
let is_null pobj = (Repr pobj) = (Repr <:obj<#0>>)
;;

def_C_fun("alloc_IntRef", <:Caml:Type<C_Void -> IntRef>>);;
def_C_fun("set_IntRef_value", <:Caml:Type<(C_Int * IntRef) -> C_Void>>);;
def_C_fun("IntRef_value", <:Caml:Type<IntRef -> C_Int>>);;
(*
def_C_fun("alloc_ShortRef", <:Caml:Type<C_Void -> ShortRef>>);;
def_C_fun("set_ShortRef_value", <:Caml:Type<(C_Int * ShortRef) -> C_Void>>);;
def_C_fun("ShortRef_value", <:Caml:Type<ShortRef -> C_Int>>);;
*)
def_C_fun("alloc_LongRef", <:Caml:Type<C_Void -> LongRef>>);;
def_C_fun("set_LongRef_value", <:Caml:Type<(C_Long * LongRef) -> C_Void>>);;
def_C_fun("LongRef_value", <:Caml:Type<LongRef -> C_Long>>);;

external_address_cache false;;
