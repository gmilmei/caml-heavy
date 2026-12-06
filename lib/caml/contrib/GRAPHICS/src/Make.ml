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


compilef  "geometry";;
compilef  "paint";;
compilef  "frames";;
compilef  "sketches";;
compilef  "bitmaps";;
compilef  "fonts";;
compilef  "texts";;
compilef  "graphics_defaults";;
compilef  "pictures";;
compilef  "circletext";;
compilef  "cps";;
compilef  "trps";;
compilef  "display";;

do_list infix ["CT";"JSK";"BSK";"OSK";"JPICT";
               "BPICT";"OPICT";"BPICT'";"OPICT'";"APICT"];;
