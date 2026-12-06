(* $Id: uinfo.ml,v 8.1 91/06/15 10:11:52 ddr Exp $
 *
 * Rogloglo toolkit: user info
 *
 * $Log:	uinfo.ml,v $
 * Revision 8.1  91/06/15  10:11:52  ddr
 * - merge avec zinc
 * 
 * Revision 7.1  91/05/11  14:29:02  ddr
 * - distrib
 *)

#standard arith false;;
#fast arith false;;

let user_info s =
  let u_info = dynamo_user_info s in
function r ->
  let f, g = u_info r in
  f, (fun wid -> g wid.user_info)
;;

let rt_set_user_info(wid, ui) =
  wid.user_info <- ui;
  ()
;;
