(* Defining the grammar for lambda expressions *)
#use "lambda_gram";;

(* Generating automatically the pretty-printer *)
printers_from_grammars_in_file "lambda_gram" "lambda_gram.pp";;

(* Compiling it *)
compile "lambda_gram.pp";;


(* Defining it as a user's defined system printer *)
#printer exp;;
