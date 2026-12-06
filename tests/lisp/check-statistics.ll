(unless (eq (#:caml:statistics-build "make --no-print-directory -s build/statistics-probe.so") 0)
  (error 'caml-check "cannot build allocation probe" ()))
(unless (#:caml:statistics-dlopen
          (catenate (current-directory) "build/statistics-probe.so") 258)
  (error 'caml-check "cannot load allocation probe" ()))
(defextern #:caml:cons-probe (t fix) string "caml_cons_probe")
(defextern #:caml:cons-exhaust-probe (t) string "caml_cons_exhaust_probe")
(defextern #:caml:cons-native-probe (t t fix) string "caml_cons_native_probe")
(#:caml:assert 'cons-count-native-interface (typefn 'cons-count) 'subr0)
(gc)
(mapc (lambda (n)
        (#:caml:assert (concat 'exact-cons-allocation- n)
          (#:caml:cons-probe #:caml:cons-state n) (string n)))
      '(0 1 17 20000 20000))
(#:caml:assert 'cons-count-promotes-to-caml-num
  (#:caml:call "sys_ge_num" (cons (cons-count) (#:caml:num "40000"))) t)
(let ((before (cons-count)))
  (gc)
  (#:caml:assert 'cons-count-survives-collection
    (#:caml:call "sys_ge_num" (cons (cons-count) before)) t))
(#:caml:assert 'cons-count-survives-automatic-collection
  (#:caml:cons-exhaust-probe #:caml:cons-state) "ok")
(loader '((fentry #:caml:cons-probe-loop subr1)
          (mov a1 a3) (mov nil a1) (mov nil a2)
          100 (sobgez a3 101) (return)
          101 (cons a1 a2) (bra 100) (end)))
(loaderesolve)
(#:caml:assert 'exact-native-cons-allocation
  (#:caml:cons-native-probe #:caml:cons-state '#:caml:cons-probe-loop 37) "37")
