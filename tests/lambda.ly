%token EOF 0
%token IDENT 257
%token STRING 258
%token INFIX 259
%token BOOL 260
%token NUM 261
%token INT 262
%token FLOAT 263
%token CHAR 264
%token BIGINT 265
%token RATIO 266
%token DYN 267

%token TOK.12A0 TOK.7A1 TOK.7A0 TOK.6A0
%token OlD.NTERM.10A0
%token IDENT
%%
NeW.NTERM.3A0 : SupeR.NTERM.3A0  {yy_exit_from_external $1};
SupeR.NTERM.3A0 : NTERM.10A0  {$1}
;

NTERM.13A0 :   IDENT {
    $1
}
;

NTERM.7A0 :  {
    MLvar ""
}
 |  NTERM.14A0 {
    MLlist (uncons (rev $1))
}
;

NTERM.14A0 :  NTERM.13A0 {
    [$1]
}
 |  NTERM.14A0 NTERM.13A0 {
    $2::$1
}
;

NTERM.8A0 :  IDENT {
    (MLapply ((MLvar "SVar"),$1,[]))
}
 |  TOK.6A0 NTERM.10A0 TOK.7A0 {
    $2
}
;

NTERM.10A1 :  NTERM.10A1  NTERM.8A0 {
    (MLapply ((MLvar "SApply"),(MLpair ($1,$2)),[]))
}
 |  NTERM.8A0 {
    $1
}
;

NTERM.10A0 :  TOK.7A1 IDENT NTERM.7A0 TOK.12A0  NTERM.10A0 {
    (MLapply ((MLvar "SLambda"),(MLpair ((MLpair ($2,$3)),$5)),[]))
}
 |  NTERM.10A1 {
    $1
}
;

%%
let lambda_IDENT = 257;;
let lambda_STRING = -1;;
let lambda_INFIX = -1;;
let lambda_BOOL = -1;;
let lambda_NUM = -1;;
let lambda_INT = -1;;
let lambda_FLOAT = -1;;
let lambda_CHAR = -1;;
let lambda_EOF = -1;;
let lambda_BIGINT = -1;;
let lambda_RATIO = -1;;
let lambda_DYN = -1;;
let current_syntax = "lambda";;
let lambda_syntax_flag = true;;
let lambda_syntax_type = true;;
let lambda_sub_syntaxes =
[("exp",273,(MLvartyp "a"))]
;;
let lambda_strings =
[(".",269); ("\\",270); (")",271); ("(",272)]
;;
let lambda_strdelim = 
"\""
;;
let lambda_cmndelim = 
"%"
;;
let lambda_double = 
[]
;;
(* Caml part *)
let lambda =
 mk_grammar "lambda" lambda_sub_syntaxes;;
directive declare_grammar "lambda" ("exp",[]);;
default_ol_grammar:=("lambda","");;
