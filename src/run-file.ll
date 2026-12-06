(setq #:system:read-case-flag t)
(loadfile "src/frontend.ll" t)
(loadfile "src/execution.ll" t)
(loadfile "src/console-support.ll" t)
(#:caml:installation-capture)
(print "CAML-FRONTEND-READY")
(when (getenv "CAML_CONSOLE") (loadfile "src/console.ll" t) (end))
; Native I/O errors during source evaluation belong to Caml's system handler.
; Leaving the bootstrap handler installed drops batch mode into Lisp's REPL.
(setq #:sys-package:itsoft 'ml_itsoft)
(synonym 'syserror '#:ml_itsoft:syserror)
; Reuse the prepared unary reset trampoline: in batch mode its dispatcher
; raises the common interactive-only error without queuing a request.
(let ((#:caml:entry (vag (valfn '#:caml:session-reset-entry))))
  (mapc (lambda (#:caml:name)
          (let ((#:caml:binding (get_global_sysvalue #:caml:name)))
            (when #:caml:binding
              (rplaca (car #:caml:binding) ())
              (rplacd (car #:caml:binding) #:caml:entry))))
        '("save_image" "save_caml_image" "restore_image" "reset")))
(de #:caml:run-source (#:caml:path)
  (let ((#:caml:binding (get_global_sysvalue "load_source")))
    (unless #:caml:binding (error 'caml "missing source loader" ()))
    (CAML_app (car #:caml:binding) #:caml:path)))
(let ((#:caml:run-result
        (tag CAML_exception
          (let ((#:caml:directory (#:caml:environment-string "CAML_RUN_DIRECTORY"))
                (#:caml:source (#:caml:environment-string "CAML_RUN_FILE")))
            (CAML_app set_working_dir_ref (catenate #:caml:directory "/"))
            (#:caml:run-source #:caml:source))
          'completed)))
  (if (eq #:caml:run-result 'completed)
      (print "CAML-RUN-OK")
    (print "CAML-RUN-FAILED " #:caml:run-result)
    (end 1)))
(end)
