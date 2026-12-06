; Pin freshly loaded native modules until the initial image has been saved.
; Compiler temporary files are not a durable source for a later snapshot.
(defvar #:caml:module-stage
  (let ((value (getenv "CAML_MODULE_STAGE"))) (if value (string value) "")))
(synonym '#:caml:original-load-gell 'load-gell-module)
(remfn 'load-gell-module)
(de load-gell-module (file . verbose)
  (apply '#:caml:original-load-gell (cons file verbose))
  (let* ((record (car #:gell:modules))
         (base (getenv "CAML_BASE_LIBRARY"))
         (target (if base (string base)
                   (catenate #:caml:module-stage "/" (car record) ".so"))))
    (unless (or base (copyfile (cadr record) target))
      (error 'caml-bootstrap "cannot preserve loaded native module" (cadr record)))
    (rplaca (cdr record) target)))
