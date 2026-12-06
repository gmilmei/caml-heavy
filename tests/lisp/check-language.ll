; End-to-end tests: parsing, inference, LAP generation, dynamic loading and run.
(setq #:system:read-case-flag t)
(loadfile "src/execution.ll" t)
(loadfile "tests/lisp/check-primitives.ll" t)
(de #:caml:system-call (name argument)
  (let ((binding (get_global_sysvalue name)))
    (unless binding (error 'caml-check "missing system function" name))
    (CAML_app (car binding) argument)))
(progn
  (CAML_app set_working_dir_ref (current-directory))
  (let ((result (tag CAML_exception
                 (#:caml:system-call "load_source" "tests/smoke.ml") 'loaded)))
    (#:caml:assert 'source-file-loaded result 'loaded))
  (#:caml:assert 'compiled-arithmetic (ml_get_global_value "linux_answer") 42)
  (#:caml:assert 'compiled-closure (ml_get_global_value "linux_captured") 42)
  (#:caml:assert 'compiled-recursion
    (ml_get_global_value "linux_factorial") 120)
  (#:caml:assert 'compiled-large-arithmetic
    (#:caml:text (ml_get_global_value "linux_big")) "12345678901234567900")
  (#:caml:assert 'compiled-polymorphism (ml_get_global_value "linux_mapped") '(2 3 4))
  (#:caml:assert 'compiled-exception (ml_get_global_value "linux_caught") 42)
  (#:caml:assert 'compiled-datatype (ml_get_global_value "linux_tree_result") 42)
  (gc)
  (#:caml:assert 'compiled-closure-after-gc (#:caml:call "linux_closure" 23) 42)
  ; A type error must not introduce a value, and later source loading must work.
  (tag CAML_exception (#:caml:system-call "load_source" "tests/type-error.ml"))
  (#:caml:assert 'reject-ill-typed-declaration
    (CAML_apply get_global_value "linux_bad") ())
  (tag CAML_exception (#:caml:system-call "load_source" "tests/recovery.ml"))
  (#:caml:assert 'recover-after-type-error (ml_get_global_value "linux_recovery") 42)
  (tag CAML_exception (#:caml:system-call "load_source" "tests/runtime-error.ml"))
  (tag CAML_exception (#:caml:system-call "load_source" "tests/runtime-recovery.ml"))
  (#:caml:assert 'recover-after-runtime-exception
    (ml_get_global_value "runtime_recovered") 42)
  (tag CAML_exception (#:caml:system-call "load_source" "tests/timing.ml"))
  (#:caml:assert 'timing-library-result (ml_get_global_value "timing_answer") 42)
  (#:caml:assert 'timing-library-exception-recovery (ml_get_global_value "timing_recovered") 42)
  (tag CAML_exception (#:caml:system-call "load_source" "tests/timings.ml"))
  (#:caml:assert 'timings-library-result (ml_get_global_value "timings_answer") 42)
  (#:caml:assert 'timings-library-exception-recovery (ml_get_global_value "timings_recovered") 42)
  (#:caml:assert 'timings-library-after-gc (ml_get_global_value "timings_after_gc") 42)
  (let* ((count-ref (cons 'ref (#:caml:num "0")))
         (refs (cons (cons 'ref 0.) (cons (cons 'ref 0.) count-ref)))
         (wrapped (CAML_app (#:caml:call "mk_timings" (ml_get_global_value "timings_fail")) refs)))
    (tag CAML_exception (CAML_app wrapped 0))
    (let ((before (cdr count-ref)))
      (#:caml:assert 'timings-wrapper-recovers-after-exception (length (CAML_app wrapped 42)) 42)
      (#:caml:assert 'timings-accumulates-cons-allocations
        (#:caml:call "sys_ge_num"
          (cons (#:caml:call "sys_sub_num" (cons (cdr count-ref) before)) (#:caml:num "42"))) t)))
  (print "CAML-LANGUAGE-CHECKS-OK"))
