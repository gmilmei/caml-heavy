; Local Caml Heavy compatibility layer for the portable Le-Lisp 15.26 backend.
; Load before the historical .lo files. Does not alter installed files.
; Le-Lisp library sources expect case folding, Caml's sources preserve case.
(let ((#:system:read-case-flag ())) (loadmodule 'bnn))
(setq #:system:read-case-flag t)
(setq lazy ())
(setq compatible t parallel ())
(setq #:user:redef-flag t)
(load "src/caml-env.ll")
(unless (getenv "CAML_NO_CACHE") (load "src/caml-cache.ll"))
(load "src/frontend.ll")

; The original Caml LAP registers were backed by Lisp variable cells too.
; Use literal-rooted cells shared by every generated module. The values are
; stack addresses, outside the GC heap; the live stack itself remains rooted.
(defvar #:caml:bp ())
(defvar #:caml:tp ())
(unless (typefn '#:caml:original-operand)
  (synonym '#:caml:original-operand '#:modtoc:operand))
(remfn '#:modtoc:operand)
(de #:modtoc:operand (op)
  (cond ((eq op 'bp) (#:modtoc:operand '(cvalq #:caml:bp)))
        ((eq op 'tp) (#:modtoc:operand '(cvalq #:caml:tp)))
        ((and (consp op) (eq (car op) '&) (memq (cadr op) '(bp tp)))
         (#:modtoc:wn0 "(" (#:modtoc:opr (cadr op)) " + " (caddr op) ")->Val"))
        (t (#:caml:original-operand op))))

; Caml uses strings as mutable byte arrays, including equal zero-filled
; bignum scratch buffers. GELL's default EQUAL deduplication aliases those
; distinct buffers and silently corrupts arithmetic. Only floats are values.
(remfn '#:modtoc:literal-index)
(de #:modtoc:literal-index (op)
  (let ((existing (if (floatp op)
                       (member op #:modtoc:list-litterals)
                       (memq op #:modtoc:list-litterals))))
    (if existing (sub1 (length existing))
      (progn (newl #:modtoc:list-litterals op)
             (#:modtoc:literal-index op)))))

; GELL splits ENTRYs into C procedures. Native LAP permits falling through
; from one ENTRY into the next, so emit an explicit transfer at that boundary.
; Without this, e.g. hash_univ_aux returns an uninitialized C continuation.
(unless (typefn '#:caml:original-normalize)
  (synonym '#:caml:original-normalize '#:gell:normalize))
(remfn '#:gell:normalize)
(de #:gell:normalize (instructions)
  (let ((input (#:caml:original-normalize instructions)) result active terminal)
    (mapc
      (lambda (instruction)
        (let ((opcode (when (consp instruction) (car instruction))))
          (cond
            ((eq opcode 'entry)
             (when (and active (not terminal))
               (newl result (list 'bra (cadr instruction))))
             (setq active t terminal ()))
            ((memq opcode '(fentry title end endl eval)) ())
            (t (setq terminal (and (memq opcode '(bra bri brx jmp return)) t))))
          (newl result instruction)))
      input)
    (nreverse result)))

; A new TITLE must finish pending definitions from files without a final END.
; F-nary.lo is one such file; discarding it would silently lose its wrappers.
(unless (typefn '#:caml:original-loader)
  (synonym '#:caml:original-loader 'loader))
(remfn 'loader)
(de loader (instructions . verbose)
  (when (and (consp (car instructions)) (eq (caar instructions) 'title))
    (loaderesolve))
  (apply '#:caml:original-loader (cons instructions verbose)))

; Historical LO files can alias a function before their final END marker.
; Materialize that pending definition before SYNONYM inspects its binding.
(unless (typefn '#:caml:original-synonym)
  (synonym '#:caml:original-synonym 'synonym))
(remfn 'synonym)
(de synonym (name target)
  (when (assq target #:gell:entries) (loaderesolve))
  (#:caml:original-synonym name target))
(remfn 'synonymq)
(dmd synonymq (name target)
  (list 'synonym (kwote name) (kwote target)))

; Caml patches shared closure cells during initialization. Serializing the
; literal table into .le and reading it back breaks their identity relative
; to the already live global environment. Transfer the rooted vector itself.
(defvar #:caml:live-literals ())
(de #:caml:take-literals (name)
  (let ((binding (assoc name #:caml:live-literals)))
    (unless binding (error 'caml-loader "missing live literal table" name))
    (setq #:caml:live-literals (delq binding #:caml:live-literals))
    (cdr binding)))

(remfn '#:modtoc:close-elaborate-channel)
(de #:modtoc:close-elaborate-channel ()
  (newl #:caml:live-literals
    (cons #:modtoc:c-module-table-name
          (apply 'vector (reverse #:modtoc:list-litterals))))
  (with ((outchan #:modtoc:elaborate-channel)
         (obase 10) (printlevel 1000) (printlength 30000)
         (rmargin (add1 (slen (outbuf)))) (lmargin 0))
    (let ((#:system:print-for-read t) (#:system:print-with-abbrev-flag ()))
      (#:modtoc:princ1 40)
      (prin 'defcelaborate #:modtoc:c-module-table-name)
      (let ((#:system:print-for-read ()))
        (print " """ #:modtoc:date """"))
      (print (kwote
        (mapcar (lambda (entry)
                  (cons (#:modtoc:get-real-ll-name (car entry)) (cdr entry)))
                #:modtoc:list-fentry)))
      (print (list '#:caml:take-literals #:modtoc:c-module-table-name))
      (#:modtoc:princ1 41) (print)
      (mapc '#:modtoc:print-elaborate-channel
            (nreverse #:modtoc:exprs-to-elaborate-channel))
      (print (list 'defccheck (kwote #:modtoc:list-of-fvalqued-symbols)))))
  (close #:modtoc:elaborate-channel))

(load "src/caml-bignum-abi.ll")
