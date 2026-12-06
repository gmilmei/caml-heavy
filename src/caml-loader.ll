; Portable replacement for the architecture-specific parts of F-load.lo.
; Code and closures stay in native GELL modules, not in a mutable code arena.
(unless (boundp '#:caml:constants) (defvar #:caml:constants ()))
(unless (boundp '#:caml:last-entry) (defvar #:caml:last-entry ()))
(unless (boundp '#:caml:loader-sequence) (defvar #:caml:loader-sequence 0))
(unless (boundp '%ps_load_flag) (defvar %ps_load_flag ()))

(de mlquote (label value)
  (kwote (cdr (or (assq label #:caml:constants)
                 (car (setq #:caml:constants
                            (acons label value #:caml:constants)))))))

(de ml_loader (instructions ignored)
  (unless %ps_load_flag
  (let ((#:caml:constants ()) result
        (entry (concat 'caml-init- (incr #:caml:loader-sequence))))
    (mapc (lambda (instruction)
            (cond ((equal instruction '(eval (mlentry)))
                   (newl result (list 'fentry entry 'subr0))
                   (newl result (list 'entry entry 'subr0)))
                  ((and (consp instruction) (eq (car instruction) 'fentry)
                        (eq (cadr instruction) 'mleval))
                   (newl result (list 'fentry entry (caddr instruction))))
                  ((and (consp instruction) (eq (car instruction) 'entry)
                        (eq (cadr instruction) 'mleval))
                   (newl result (list 'entry entry (caddr instruction))))
                  (t (newl result instruction))))
          instructions)
    (loader (nreverse result))
    (loaderesolve)
    (setq #:caml:last-entry entry)
    ())))

(de ml_run () (unless %ps_load_flag (funcall #:caml:last-entry)))
(synonym 'run 'ml_run)

; Loader EVAL operands require quoted values, matching the historical loader.
(de #:caml:quoted-global (name result)
  ; CAML_apply returns a singleton on success, including for a NIL value.
  (if result (cons 'quote result)
    (error 'caml-loader "undefined Caml global" name)))
(de mlval (name) (#:caml:quoted-global name (get_global_value name)))
(de mlsys (name) (#:caml:quoted-global name (get_global_sysvalue name)))
(de mltyp (name) (#:caml:quoted-global name (get_global_type name)))
(de systyp (name) (#:caml:quoted-global name (get_global_systype name)))

(de caml_loadfile (#:caml:file #:caml:redef)
  ; Loaded Lisp uses dynamic bindings too (F-streams defines CHANNEL).
  ; Keep loader state in a private namespace so its DEFVARs cannot change it.
  (let ((#:caml:saved-input (inchan))
        (#:caml:input-channel (openi #:caml:file)))
    (protect
      (progn (inchan #:caml:input-channel) (untilexit eof (eval (read))))
      (when (and #:caml:input-channel (eq (inchan) #:caml:input-channel))
        (close #:caml:input-channel))
      (inchan #:caml:saved-input)))
  #:caml:file)
(add-feature 'caml-signature-loader)
