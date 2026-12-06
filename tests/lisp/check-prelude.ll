(setq #:system:read-case-flag t)
(de #:caml:assert (name actual expected)
  (unless (equal actual expected)
    (error 'caml-check "unexpected result" (list name actual expected)))
  (print "CAML-CHECK-OK " name))
(de #:caml:call (name argument)
  ; After CLOSE_SYSTEM, arithmetic helpers remain in the system environment.
  (let ((binding (get_global_sysvalue name)))
    (CAML_app (if binding (car binding) (ml_get_global_value name)) argument)))
(de #:caml:num (text) (#:caml:call "num_of_string" text))
(de #:caml:text (number) (#:caml:call "string_of_num" number))
(progn
  (mapc (lambda (text)
          (#:caml:assert text (#:caml:text (#:caml:num text)) text))
        '("0" "42" "32767" "65536" "4294967295" "4294967296"
          "12345678901234567890" "-12345678901234567890" "1/3"))
  (gc)
  (#:caml:assert 'large-number-after-gc
    (#:caml:text (#:caml:num "12345678901234567890")) "12345678901234567890")
  (#:caml:assert 'integer-promotion
    (#:caml:text (#:caml:call "sys_add_num" (cons (#:caml:num "32767") (#:caml:num "1"))))
    "32768")
  (#:caml:assert 'large-addition
    (#:caml:text (#:caml:call "sys_add_num"
      (cons (#:caml:num "12345678901234567890") (#:caml:num "10"))))
    "12345678901234567900")
  (#:caml:assert 'ratio-addition
    (#:caml:text (#:caml:call "sys_add_num" (cons (#:caml:num "1/2") (#:caml:num "1/3"))))
    "5/6")
  (#:caml:assert 'large-product
    (#:caml:text (#:caml:call "sys_mult_num"
      (cons (#:caml:num "12345678901234567890") (#:caml:num "12345678901234567890"))))
    "152415787532388367501905199875019052100")
  (print "CAML-PRELUDE-CHECKS-OK"))
