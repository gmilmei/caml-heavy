; Keep the portable loader, but reuse the unrelated original F-load helpers.
(setq #:system:read-case-flag t)
(defextern ml_newer (string string) fix "newer")
(let ((#:caml:saved-input (inchan))
      (#:caml:input-channel (openi "src/caml/lap/F-load.lo"))
      #:caml:form)
  (protect
    (progn
      (inchan #:caml:input-channel)
      (untilexit eof
        (setq #:caml:form (read))
        (when (and (consp #:caml:form) (eq (car #:caml:form) 'loader)
                   (consp (cadr #:caml:form)) (eq (caadr #:caml:form) 'quote))
          (let ((#:caml:instructions (cadadr #:caml:form)))
            (when (and (consp (car #:caml:instructions))
                       (eq (caar #:caml:instructions) 'fentry)
                       (memq (cadar #:caml:instructions)
                         '(ml_inchan ml_load_compiledfile ml_load_compiled_file
                           ml_print_ml_obj ml_print_ml_quote print_ml_obj)))
              (loader #:caml:instructions)))))
      (loaderesolve))
    (when (and #:caml:input-channel (eq (inchan) #:caml:input-channel))
      (close #:caml:input-channel))
    (inchan #:caml:saved-input)))

(de ml_loader_dir (instructions ignored1 ignored2)
  (let ((%ps_load_flag ())) (ml_loader instructions ())))
(de ml_run_dir (ignored) (let ((%ps_load_flag ())) (ml_run)))

; These Lisp variables hold Caml closures, independently of the Lisp function
; bindings of the same names. They are used by the grammar .lo files.
(ml_loader '(101 (mov nil a2) (mov nil a3) (jmp ml_loader_dir)
             (eval (mlentry))
             (mov (eval (mlquote 102 '(()))) a1) (mov (@ 101) (cdr a1))
             (mov (eval (mlquote 102 '(()))) a1) (return) (end)) ())
(setq ml_loader_dir (ml_run))
(ml_loader '(101 (jmp ml_run_dir) (eval (mlentry))
             (mov (eval (mlquote 102 '(()))) a1) (mov (@ 101) (cdr a1))
             (mov (eval (mlquote 102 '(()))) a1) (return) (end)) ())
(setq ml_run_dir (ml_run))
(ml_loader '(101 (push (car a1)) (mov (cdr a1) a1)
             (mov a1 a2) (pop a1) (jmp ml_loader)
             (eval (mlentry))
             (mov (eval (mlquote 102 '(()))) a1) (mov (@ 101) (cdr a1))
             (mov (eval (mlquote 102 '(()))) a1) (return) (end)) ())
(setq caml_loader (ml_run))
