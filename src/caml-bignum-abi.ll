; DML verifies the historical SUBR/NSUBR calling conventions. The portable
; Le-Lisp bignum bindings are interpreted FFI stubs. Give them native LAP
; entry points that bridge to those same stubs, without changing arithmetic.
(unless (featurep 'caml-bignum-abi)
  (let (#:caml:bignum-functions)
    (mapoblist
      (lambda (function)
        (when (and (null (packagecell function)) (eq (typefn function) 'expr)
                   (ge (slen (string function)) 2)
                   (equal (substring (string function) 0 2) "bn"))
          (newl #:caml:bignum-functions function))))
    (mapc
      (lambda (function)
        (let* ((alias (symbol '#:caml:bignum (string function)))
               (parameters (car (valfn function)))
               (arity (length parameters))
               (kind (if (or (and parameters (atom parameters))
                             (variablep (cdr (last parameters)))
                             (ge arity 4)) 'nsubr
                       (nth arity '(subr0 subr1 subr2 subr3)))))
          (synonym alias function)
          (loader (list (list 'fentry function kind) (list 'jmp alias)))))
      #:caml:bignum-functions)
    (loaderesolve))
  (add-feature 'caml-bignum-abi))
