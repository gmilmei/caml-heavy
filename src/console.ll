; Use the original terminal evaluator. TML_LOOP returns on ML's END exception;
; CAML_LOOP is the historical outer loop, which restarts it after returning.
(setq #:system:read-case-flag t)
(progn
(loadfile "src/console-support.ll" t)
(setq core-name (#:caml:environment-string "CAML_SESSION_CORE"))
(#:caml:console-signal 2 (vag (getglobal "ll_break")))
(CAML_app set_working_dir_ref
  (catenate (#:caml:environment-string "CAML_RUN_DIRECTORY") "/"))
(CAML_app set_home_dir_ref (#:caml:environment-string "HOME"))
(setq #:system:real-terminal-flag ())
(inchan ())
(prompt "# ")
(print "CAML-CONSOLE-READY")
(print banner)
(let ((#:caml:console-step (CAML_app (car (get_global_sysvalue "caml_handler"))
                      (CAML_app (car (get_global_sysvalue "system_handler"))
                                (car (get_global_sysvalue "tml"))))))
  (untilexit #:caml:console-done
    (let ((#:caml:console-result
            (tag CAML_exception (CAML_app #:caml:console-step ()) 'completed)))
      (unless (eq #:caml:console-result 'completed)
        (if (eq #:caml:console-result 'end) (exit #:caml:console-done ())
          (print "CAML-CONSOLE-FAILED " #:caml:console-result)
          (end 1)))
      (when #:caml:session-request
        (#:caml:session-perform)))))
(print "CAML-CONSOLE-OK")
(end))
