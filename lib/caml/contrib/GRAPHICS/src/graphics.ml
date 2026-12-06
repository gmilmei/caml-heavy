
(*************************************************************************)
(*                                                                       *)
(*                     Projet      Formel                                *)
(*                                                                       *)
(*                    CAML: users' library                               *)
(*                                                                       *)
(*************************************************************************)
(*                                                                       *)
(*                            LIENS                                      *)
(*                        45 rue d'Ulm                                   *)
(*                         75005 PARIS                                   *)
(*                            France                                     *)
(*                                                                       *)
(*************************************************************************)

(* graphics.ml    caml graphic system interfaces with postscript      *)
(*              Emmanuel Chailloux & Guy Cousineau                       *)


load  "geometry";;
load  "paint";;
load  "frames";;
load  "sketches";;
load  "bitmaps";;
load  "fonts";;
load  "texts";;
load  "graphics_defaults";;
load  "pictures";;
load  "circletext";;
load  "cps";;
load  "trps";;
load  "display";;

do_list infix ["CT";"JSK";"BSK";"OSK";"JPICT";
               "BPICT";"OPICT";"BPICT'";"OPICT'";"APICT"];;
