; Follow the historical make-caml order, after bootstrap-prelude.ll.
(setq #:system:read-case-flag t)
(progn
  (load "src/caml-loader-extras.ll")
  (#:caml:load-object "sys")
  (setq add_path (ml_get_global_value "add_path"))
  (setq dir_of (ml_get_global_value "dir_of"))
  (mapc '#:caml:load-object
    '("channels" "format" "para_print" "print" "unify" "ML" "cam"
      "type_env" "print_prog" "print_syntax" "init_glob" "sys_env" "value"
      "ml" "abbrev" "lex" "end_channels" "parser" "grammar" "typing_error"
      "any" "init_typing" "init_overload" "overload" "typing_type" "typing"
      "init_tran" "tran" "reducing" "lapping" "env" "toplevel"))
  (print "CAML-COMPILER-OK"))
