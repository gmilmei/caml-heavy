(* $Id: ddr_ext.ml,v 8.1 91/06/20 14:46:13 ddr Exp $
 *
 * $Log:	ddr_ext.ml,v $
 * Revision 8.1  91/06/20  14:46:13  ddr
 * - distrib
 * 
 * Revision 7.1  91/05/28  20:51:18  ddr
 * - distrib
 * 
 * Revision 6.2  91/05/27  11:01:24  ddr
 * - sockets
 * 
 * Revision 6.1  91/04/22  14:48:48  ddr
 * - distrib
 *)

#standard arith false;;
#fast arith false;;
external_address_cache true;;

define_external_function
  ("ddr_take_error", <:CAML:Type<unit -> string>>, "ML_ddr_take_error");;
let ddr_check () =
  let message = ddr_take_error () in if message <> "" then failwith message;;
let ddr_result result = ddr_check (); result;;
let ddr_failure operation =
  let message = ddr_take_error () in
  failwith (if message = "" then operation else message);;
let MinusOne_Int = C_Int(address_of_num(-1));;

(*
def_C_fun("free_fd_set", <:Caml:Type<fd_set -> C_Void>>);;
*)
def_C_fun("FD_ZERO", <:Caml:Type<fd_set -> C_Void>>);;
def_C_fun("FD_SET", <:Caml:Type<C_Int * fd_set -> C_Void>>);;
def_C_fun("FD_ISSET", <:Caml:Type<C_Int * fd_set -> C_Int>>);;
def_C_fun("fselect", <:Caml:Type<C_Int * fd_set * C_Long -> C_Int>>);;

let FD_ZERO set = ddr_result (FD_ZERO set);;
let FD_SET args = ddr_result (FD_SET args);;
let FD_ISSET args = ddr_result (FD_ISSET args);;
let fselect args = ddr_result (fselect args);;
def_C_fun ("free_fd_set", <:CAML:Type<fd_set -> C_Void>>);;
let def_C_fun (fname, ftype) =
	define_external_function(fname, ftype, ("_ML_" ^ fname))
;;

let patch_C_fun(name, mlt) =
  define_external_function(name, mlt, "_patch_ML_" ^ name)
;;

patch_C_fun("alloc_XPoint", <:Caml:Type<C_Int -> XPoint>>);;
patch_C_fun("set_XPoint_x", <:Caml:Type<C_Short * XPoint * C_Int -> C_Void>>);;
patch_C_fun("set_XPoint_y", <:Caml:Type<C_Short * XPoint * C_Int -> C_Void>>);;
patch_C_fun("XPoint_x", <:Caml:Type<XPoint * C_Int -> C_Short>>);;
patch_C_fun("XPoint_y", <:Caml:Type<XPoint * C_Int -> C_Short>>);;

let alloc_XPoint count = ddr_result (alloc_XPoint count);;
let set_XPoint_x args = ddr_result (set_XPoint_x args);;
let set_XPoint_y args = ddr_result (set_XPoint_y args);;
let XPoint_x args = ddr_result (XPoint_x args);;
let XPoint_y args = ddr_result (XPoint_y args);;
patch_C_fun ("free_XPoint", <:CAML:Type<XPoint -> C_Void>>);;
let free_XPoint points = ddr_result (free_XPoint points);;
(* files *)

type file_desc = 'FileDesc of C_Int;;

#directive define_external_function(
  "file_open", <:Caml:Type<string * C_Int -> C_Int>>, "ML_file_open"
);;
let file_open path flag =
  let fd = file_open(path, CINT flag) in
  if fd = MinusOne_Int then ddr_failure "file_open"
  else 'FileDesc fd
;;

#directive define_external_function(
  "file_read", <:Caml:Type<C_Int * string * C_Int -> C_Int>>, "ML_file_read"
);;
let file_read ('FileDesc s) str =
  if length_string str > 2147483647 then failwith "file_read: invalid length";
  let len = num_of_C_Int(file_read(s, str, CINT(length_string str))) in
  if len < 0 then ddr_failure "file_read" else len
;;

#directive define_external_function(
  "file_write", <:Caml:Type<C_Int * string * C_Int -> C_Int>>, "ML_file_write"
);;
let file_write ('FileDesc s) str len =
  if len < 0 or len > length_string str or len > 2147483647 then
    failwith "file_write: invalid length";
  let len = num_of_C_Int(file_write(s, str, CINT len)) in
  if len < 0 then ddr_failure "file_write" else len
;;

#directive define_external_function(
  "file_close", <:Caml:Type<C_Int -> C_Int>>, "ML_file_close"
);;
let file_close ('FileDesc s) =
  if num_of_C_Int (file_close s) < 0 then ddr_failure "file_close"; ()
;;

#directive define_external_function(
  "file_creat", <:Caml:Type<string * C_Int -> C_Int>>, "ML_file_creat"
);;
let file_creat path mode =
  let fd = file_creat(path, CINT mode) in
  if fd = MinusOne_Int then ddr_failure "file_creat"
  else 'FileDesc fd
;;

let file_number ('FileDesc s) = (num_of_C_Int s);;


(* sockets *)

#directive define_external_function(
  "socket_server", <:Caml:Type<C_Int -> C_Int>>, "_ML_socket_server"
);;
#directive define_external_function(
  "socket_client", <:Caml:Type<string * C_Int -> C_Int>>, "_ML_socket_client"
);;

let socket_server p =
  if p < 1 or p > 65535 then failwith "socket_server: invalid port";
  'FileDesc (ddr_result (socket_server (CINT p)));;
let socket_client h p =
  if p < 1 or p > 65535 then failwith "socket_client: invalid port";
  'FileDesc (ddr_result (socket_client (h, CINT p)));;

external_address_cache false;;

external_address_cache false;;
