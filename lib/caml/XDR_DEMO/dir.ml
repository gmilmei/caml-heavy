#use (lib_directory^"xdr_get");;#use (lib_directory^"xdr_translators");;
load_external "/usr/local/caml/V3.1/lib/XDR_DEMO/rpc_caml_dir.o";;
define_external_function ("read_dir_basic",<:CAML:Type<string * string * int -> address>>,"_caml_dir");;
type nametype == string
and namelist =  False |  True of namenode
and namenode = {name : nametype; next : namelist }
and readdir_res =  N_0 of namelist |  Default;;
let source_translator = xdr_value_to_string o (convert_caml_value 
(Xdr
 [(Constant_def ("MAXNAMELEN",255));
  (Type_def
   (Reg_decl
    (Non_optional,(String (Bounded (Var_const "MAXNAMELEN"))),
     "nametype")));
  (Type_def
   (Reg_decl
    (Optional,(Defined_type ("namenode",Struc)),"namelist")));
  (Type_def
   (Reg_decl
    (Non_optional,
     (Struct
      [(Reg_decl
        (Non_optional,(Defined_type ("nametype",Other)),"name"));
       (Reg_decl
        (Non_optional,(Defined_type ("namelist",Other)),"next"))]),
     "namenode")));
  (Type_def
   (Reg_decl
    (Non_optional,
     (Union
      ((Reg_decl (Non_optional,Integer,"errno")),
       [((Num_const 0),
         (Reg_decl
          (Non_optional,(Defined_type ("namelist",Other)),"list")))],
       (Default_case Void_decl))),
     "readdir_res")))]) "nametype" <:gtype<nametype>> [("Default",
                                                        "Default");
                                                       ("N_0",
                                                        "N_0");
                                                       ("True",
                                                        "True");
                                                       ("False",
                                                        "False")]);;
let target_translator = convert_xdr_value 
(Xdr
 [(Constant_def ("MAXNAMELEN",255));
  (Type_def
   (Reg_decl
    (Non_optional,(String (Bounded (Var_const "MAXNAMELEN"))),
     "nametype")));
  (Type_def
   (Reg_decl
    (Optional,(Defined_type ("namenode",Struc)),"namelist")));
  (Type_def
   (Reg_decl
    (Non_optional,
     (Struct
      [(Reg_decl
        (Non_optional,(Defined_type ("nametype",Other)),"name"));
       (Reg_decl
        (Non_optional,(Defined_type ("namelist",Other)),"next"))]),
     "namenode")));
  (Type_def
   (Reg_decl
    (Non_optional,
     (Union
      ((Reg_decl (Non_optional,Integer,"errno")),
       [((Num_const 0),
         (Reg_decl
          (Non_optional,(Defined_type ("namelist",Other)),"list")))],
       (Default_case Void_decl))),
     "readdir_res")))]) "readdir_res" <:gtype<readdir_res>> [("Default",
                                                              "Default");
                                                             ("N_0",
                                                              "N_0");
                                                             ("True",
                                                              "True");
                                                             ("False",
                                                              "False")] ;; 
let read_dir_basic2 = function x -> read_dir_basic ("petrus",x,string_length x);;
let read_dir_basic3 = magic o target_translator o read_dir_basic2 o source_translator o Repr ;;
let read_dir = (read_dir_basic3:(nametype->readdir_res));;
export_from_sys_to_usr <:Caml:Export_list<type nametype and namelist and 
namenode and readdir_res; value read_dir>>;;
