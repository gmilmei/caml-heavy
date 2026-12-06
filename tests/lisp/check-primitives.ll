; Check DML's native calling conventions and the portable implementations.
(mapc (lambda (spec)
        (#:caml:assert (car spec) (typefn (car spec)) (cadr spec)))
      '((ml_newer subr2) (ml_loader subr2) (ml_loader_dir subr3)
        (ml_run subr0) (ml_run_dir subr1)))
(#:caml:assert 'newer-same-file
  (ml_newer "tests/smoke.ml" "tests/smoke.ml") 0)
(#:caml:assert 'newer-missing-first
  (ml_newer "build/nonexistent-newer-probe-5c30" "tests/smoke.ml") -1)
(#:caml:assert 'newer-missing-second
  (ml_newer "tests/smoke.ml" "build/nonexistent-newer-probe-5c30") -2)
(#:caml:assert 'newer-missing-both
  (ml_newer "build/nonexistent-newer-probe-5c30"
            "build/nonexistent-newer-probe-5c30") -3)
(let ((%ps_load_flag t))
  (ml_loader_dir '((eval (mlentry)) (mov '42 a1) (return) (end)) () ())
  (#:caml:assert 'direct-loader-ignores-signature-flag (ml_run_dir ()) 42))
(let ((%ps_load_flag t) (before #:caml:loader-sequence))
  (ml_loader '((eval (mlentry)) (mov '99 a1) (return) (end)) ())
  (#:caml:assert 'native-loader-preserves-signature-mode #:caml:loader-sequence before)
  (#:caml:assert 'native-run-preserves-signature-mode (ml_run) ()))
(let ((%ps_load_flag t)
      (runner (cons () (vag (valfn 'ml_run_dir)))))
  (ml_loader_dir '((eval (mlentry)) (mov (cvalq %ps_load_flag) a1) (return) (end)) () ())
  (#:caml:assert 'native-run-dir-hides-signature-mode
    (tag CAML_exception (CAML_app runner ())) ())
  (#:caml:assert 'native-run-dir-restores-signature-mode %ps_load_flag t)
  (ml_loader_dir '((eval (mlentry)) (mov 'execution-probe a1) (jmp raise) (end)) () ())
  (#:caml:assert 'native-run-dir-propagates-exception
    (tag CAML_exception (CAML_app runner ())) 'execution-probe)
  (#:caml:assert 'native-run-dir-restores-flag-after-exception %ps_load_flag t))
(let ((#:caml:object-loading t)
      (#:caml:old-registers (list #:caml:bp #:caml:tp)))
  (ml_loader '((eval (mlentry)) (mov 'object-run-probe a1) (jmp raise) (end)) ())
  (#:caml:assert 'object-run-exception-reaches-host
    (tag CAML_exception (ml_run)) 'object-run-probe)
  (#:caml:assert 'object-run-restores-registers
    (list #:caml:bp #:caml:tp) #:caml:old-registers)
  (ml_loader_dir '((eval (mlentry)) (mov 'object-directive-probe a1) (jmp raise) (end)) () ())
  (#:caml:assert 'object-directive-exception-reaches-host
    (tag CAML_exception (ml_run_dir ())) 'object-directive-probe)
  (#:caml:assert 'object-directive-restores-registers
    (list #:caml:bp #:caml:tp) #:caml:old-registers))
(#:caml:assert 'gc-time-native-interface (typefn 'gctime) 'subr0)
(#:caml:assert 'gc-time-is-float (and (floatp (gctime)) t) t)
(let ((before (gctime)))
  (gc)
  (#:caml:assert 'gc-time-measures-collection (and (> (gctime) before) t) t))
(ml_gc_alarm ())
(let ((before (gctime)))
  (gc)
  (#:caml:assert 'gc-time-survives-alarm-switch (and (> (gctime) before) t) t))
(let ((saved (inchan)) (ch (openi "tests/smoke.ml"))
      (text (makestring 2048 97)))
  (protect
    (progn
      (inchan ch)
      (bltstring (inbuf) 0 "tail" 0 4)
      (inpos 0) (inmax 4)
      (ml-unread ch 2000 text)
      (#:caml:assert 'unread-expands-buffer (and (>= (slen (inbuf)) 2004) t) t)
      (#:caml:assert 'unread-preserves-pushed-text (substring (inbuf) 0 2000)
        (makestring 2000 97))
      (#:caml:assert 'unread-preserves-host-remainder (substring (inbuf) 2000 4) "tail")
      (inchan saved) (gc) (inchan ch)
      (#:caml:assert 'unread-buffer-survives-channel-switch-and-gc
        (list (inpos) (inmax) (substring (inbuf) 2000 4)) '(0 2004 "tail")))
    (inchan saved) (close ch)))
(loadfile "tests/lisp/check-statistics.ll" t)
(print "CAML-PRIMITIVE-CHECKS-OK")
