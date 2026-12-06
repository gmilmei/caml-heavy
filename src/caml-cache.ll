; Replace only GELL's compiler invocation. Translation and live literal
; construction still run, so cached modules contain no saved Lisp addresses.
(defvar #:caml:cache-helper (catenate (current-directory) "/build/caml-cache"))
(defextern #:caml:shell-status (string) fix "system")
(unless (probefile #:caml:cache-helper)
  (error 'caml-cache "missing native compiler cache; run make" ()))
(de #:caml:shell-quote (text)
  (let ((result "'"))
    (for (i 0 1 (sub1 (slen text)))
      (setq result (catenate result
        (if (eq (sref text i) 39)
            (catenate "'" (makestring 1 34) "'" (makestring 1 34) "'")
            (substring text i 1)))))
    (catenate result "'")))
(remfn 'gell-cc)
(de gell-cc (source output)
  (let ((status (#:caml:shell-status
    (catenate (#:caml:shell-quote #:caml:cache-helper) " "
              (#:caml:shell-quote source) " " (#:caml:shell-quote output)))))
    (unless (eq status 0) (error 'caml-cache "native compilation failed" source))
    t))
