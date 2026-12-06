; Le-Lisp GETENV returns an interned symbol for a present value.
; Caml strings are Lisp strings, not symbols with the same printed name.
(de #:caml:environment-string (name)
  (let ((value (getenv name))) (if value (string value) "")))
