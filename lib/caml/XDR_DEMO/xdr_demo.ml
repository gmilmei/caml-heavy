let demo_dir =  (lib_directory ^ "XDR_DEMO/");;

import_function "petrus" "_caml_dir" (demo_dir ^ "rpc_caml_dir.o")
                (demo_dir ^ "dir")  "read_dir" ;; 

xdr_load (demo_dir ^ "dir");;

let rec  pretty_dir = function
  (N_0 x) -> pretty_dir1 x
| Default -> []

and pretty_dir1 = (fun x -> match x with 
  False -> []
| (True z) -> (z.name)::(pretty_dir1 (z.next)));;

let catalog = pretty_dir o read_dir;;
