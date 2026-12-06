; Linux foreign calls use the portable kernel's encoded 64-bit addresses.
(unless (featurep 'caml-linux-foreign)
  (defvar #:caml:foreign-used ())
  (defvar #:caml:foreign-bindings ())
  (defvar #:caml:foreign-libraries ())
  (defextern #:caml:foreign-build (string) fix "system")
  (unless (probefile (catenate (current-directory) "build/foreign-runtime.so"))
    (error 'caml-foreign "missing foreign-call adapter; run make" ()))
  (de #:caml:foreign-system-call (name argument)
    (CAML_app (car (get_global_sysvalue name)) argument))

  ; Preserve the original type stamp and representations, adding the wide
  ; address form that LOC/GETGLOBAL already return in the portable kernel.
  (de #:caml:extend-address-type (binding)
    (let* ((variant (vref binding 4))
         (old-descriptor (cadar (vref variant 3)))
         (address-id (vref binding 0))
         (vector-id (#:caml:foreign-system-call "get_sys_type_num" "vect"))
         (int-id (#:caml:foreign-system-call "get_sys_type_num" "int"))
         (arrow-id (#:caml:foreign-system-call "get_sys_type_num" "->")))
    (vset binding 3 (cons 5 (vref binding 3)))
    (vset variant 2 (acons "Addr_wide" 5 (vref variant 2)))
    (vset variant 3
      (cons (list "Addr_wide"
              (vector (vref old-descriptor 0) '(Superfluous_constructor 5)
                      (vref old-descriptor 2) (vref old-descriptor 3))
              arrow-id (list vector-id (list int-id)) (list address-id))
            (vref variant 3)))))
  (let ((binding (#:caml:foreign-system-call "get_sys_type" "address")))
    (#:caml:extend-address-type binding)
    (#:caml:extend-address-type
      (cdr (#:caml:foreign-system-call "inv_global_type" (vref binding 0)))))
  ; Constructor lookup uses the value environment as well as the variant
  ; descriptor. Register the wide form there so source code can match and
  ; construct the same addresses that native LOC64 returns.
  (ml_iappl load_global_valtype
    '("Addr_wide" #[1 (Superfluous_constructor 5) Passive ()]
      "->" ("vect" ("int")) ("address")))

  (de #:caml:foreign-link ()
    (mapc 'remfn '(#:caml:foreign-open #:caml:foreign-symbol #:caml:foreign-error
                   #:caml:foreign-command #:caml:foreign-dispatch #:caml:foreign-origin))
    (defextern #:caml:foreign-open (string fix) external "dlopen")
    (defextern #:caml:foreign-symbol (external string) external "dlsym")
    (defextern #:caml:foreign-error () string "dlerror")
    (defextern #:caml:foreign-command (string) fix "system")
    (when (eq (#:caml:foreign-open
                 (catenate (current-directory) "build/foreign-runtime.so") 258) 0)
      (error 'caml-foreign "cannot load foreign-call adapter" ()))
    (defextern #:caml:foreign-dispatch (t) t "caml_foreign_dispatch")
    (defextern #:caml:foreign-origin (external) string "caml_foreign_origin"))
  (#:caml:foreign-link)

  (de #:caml:foreign-library-symbol (name)
    (let ((address ()) (libraries #:caml:foreign-libraries))
      (while (and libraries (or (null address) (eq address 0)))
        (setq address (#:caml:foreign-symbol (caddar libraries) name))
        (setq libraries (cdr libraries)))
      (or address 0)))
  (de #:caml:foreign-locate (name)
    (let* ((address (#:caml:foreign-library-symbol name))
           (alternate
             (when (gt (slen name) 0)
               (if (eq (sref name 0) 95)
                   (when (gt (slen name) 1) (substring name 1 (sub1 (slen name))))
                 (catenate "_" name)))))
      ; GETGLOBAL itself adds/removes a leading underscore. Apply that
      ; compatibility search to our selected libraries before global lookup,
      ; or RTLD_DEFAULT could return an older library's alias instead.
      (when (and (eq address 0) alternate)
        (setq address (#:caml:foreign-library-symbol alternate)))
      (when (eq address 0) (setq address (getglobal name)))
      (cons (if (eq address 0) "" (#:caml:foreign-origin address)) address)))
  (de #:caml:foreign-resolve (name) (cdr (#:caml:foreign-locate name)))

  ; Persistent ML objects contain the LAP stub name. Its identity must not
  ; depend on definition order or an address assigned by this process.
  ; The compact full SHA-256 key also fits the old printer's token margin.
  (de #:caml:foreign-stub-name (origin name result arguments)
    (let* ((obase 10) (codes (string result)))
      (mapc (lambda (code) (setq codes (catenate codes "," code))) arguments)
      (#:caml:foreign-request
        (catenate "--binding-key --origin " (#:caml:foreign-quote origin)
                  " --symbol " (#:caml:foreign-quote name)
                  " --codes " (#:caml:foreign-quote codes)))))

  (de #:caml:foreign-result (worker argument)
    (let ((result (tag CAML_exception (cons 'completed (funcall worker argument)))))
      (if (and (consp result) (eq (car result) 'completed))
          (cons () (cdr result))
        (cons t result))))
  ; FAILURE is a superfluous constructor on strings in historical Caml: its
  ; runtime packet is the string itself, not a tagged (failure . text) pair.
  (de #:caml:foreign-fail (message) (exit CAML_exception message))
  (de #:caml:foreign-address (name)
    (#:caml:foreign-result
      (lambda (value)
        (let ((address (#:caml:foreign-resolve value)))
          (unless (eq address 0) (setq #:caml:foreign-used t))
          address)) name))

  (de #:caml:foreign-quote (value)
    (let ((result "'"))
      (for (i 0 1 (sub1 (slen value)))
        (setq result (catenate result
          (if (eq (sref value i) 39)
              (catenate "'" (makestring 1 34) "'" (makestring 1 34) "'")
            (substring value i 1)))))
      (catenate result "'")))
  (de #:caml:foreign-read (file)
    (let ((#:sys-package:itsoft ()) (saved (inchan)) (ch (openi file)))
      (protect (progn (inchan ch) (read))
        (when (eq (inchan) ch) (close ch)) (inchan saved))))
  (de #:caml:foreign-read-error (file)
    ; Internal stderr EOF must not run ML's EOF hook: it marks the caller's
    ; input stream finished and can make the next ML read close that stream.
    (let ((#:sys-package:itsoft ()) (saved (inchan)) (ch (openi file)) (message ""))
      (protect
        (progn
          (inchan ch)
          (untilexit eof
            (setq message (catenate message (readline) (makestring 1 10)))))
        (when (eq (inchan) ch) (close ch)) (inchan saved))
      message))
  (de #:caml:foreign-request (arguments)
    (let* ((directory (#:gell:checked (gell-directory)))
           (result-file (catenate directory "/foreign.result"))
           (error-file (catenate directory "/foreign.error"))
           (command (catenate
             (#:caml:foreign-quote (catenate (current-directory) "build/caml-native")) " foreign "
             arguments " --result " (#:caml:foreign-quote result-file)
             " 2>" (#:caml:foreign-quote error-file))))
      (protect
        (progn
          (unless (eq (#:caml:foreign-command command) 0)
            (#:caml:foreign-fail (#:caml:foreign-read-error error-file)))
          (#:caml:foreign-read result-file))
        (when (probefile result-file) (deletefile result-file))
        (when (probefile error-file) (deletefile error-file)))))
  (de #:caml:foreign-load-worker (file)
    (let* ((source (#:caml:foreign-system-call "abs_path" file))
           (prepared (#:caml:foreign-request (#:caml:foreign-quote source)))
           (existing (assoc (car prepared) #:caml:foreign-libraries)))
      (if existing
        (if (equal (cadddr existing) (caddr prepared))
          (progn
            ; Re-select the existing library without another DLOPEN or a
            ; duplicate record. Already compiled bindings keep their targets.
            (setq #:caml:foreign-libraries
              (cons existing (delq existing #:caml:foreign-libraries)))
            (caddr existing))
          (#:caml:foreign-fail "External library changed; start a fresh session to reload it"))
        (let ((handle (#:caml:foreign-open (cadr prepared) 258)))
          (when (eq handle 0)
            (#:caml:foreign-fail (catenate "load_external: " (#:caml:foreign-error))))
          (setq #:caml:foreign-used t)
          (newl #:caml:foreign-libraries
            (list (car prepared) (cadr prepared) handle (caddr prepared)))
          handle))))
  (de #:caml:foreign-load (file)
    (#:caml:foreign-result '#:caml:foreign-load-worker file))

  (de #:caml:foreign-type-code (type)
    (or (cdr (assq type '((t . 0) (fix . 1) (float . 2) (string . 3) (external . 10)
                          (vector . 4) (rfix . 5) (rfloat . 6)
                          (fixvector . 7) (floatvector . 8))))
        (#:caml:foreign-fail (catenate "Unsupported foreign argument type: " type))))
  (de #:caml:foreign-dispatch-failure (message) message)

  (de #:caml:foreign-assemble (code)
    (synonym '#:caml:foreign-saved-syserror 'syserror)
    (let ((#:sys-package:itsoft ()))
      (protect
        (progn
          (synonym 'syserror '#:caml:host-syserror)
          (unless (catcherror () (loader code) (loaderesolve) t)
            (#:caml:foreign-fail "Cannot compile external C binding")))
        (synonym 'syserror '#:caml:foreign-saved-syserror))))

  ; Persisted callers may be loaded before their C declarations. Give only
  ; our reserved stub names a native SUBR1 entry, so MODTOC knows the ABI.
  ; The placeholder raises in ML, after all interpreted loader frames have
  ; returned. GELL resolves the symbol's current function on every call;
  ; a later DEFINE_EXTERNAL_FUNCTION replaces this entry for existing code.
  (de #:caml:foreign-unbound-message (target)
    (when (symbolp target)
      (let ((name (string target)) (valid t))
        (cond
          ((and (eq (slen name) 56) (equal (substring name 0 4) "cx1-"))
           (for (i 4 1 55)
             (let ((ch (sref name i)))
               (unless (or (and (ge ch 97) (le ch 122))
                           (and (ge ch 50) (le ch 55))) (setq valid ()))))
           (when valid
             "Missing external C binding; load its library and call define_external_function"))
          ((and (gt (slen name) 12) (equal (substring name 0 12) "caml-extern-"))
           (for (i 12 1 (sub1 (slen name)))
             (let ((ch (sref name i)))
               (unless (and (ge ch 48) (le ch 57)) (setq valid ()))))
           (when valid "Obsolete external C binding; recompile this Caml object"))))))
  (de #:caml:foreign-ensure-references (instructions)
    (mapc
      (lambda (instruction)
        (when (and (consp instruction) (memq (car instruction) '(jcall jmp)))
          (let* ((target (cadr instruction))
                 (message (#:caml:foreign-unbound-message target)))
            (when (and message (null (typefn target))
                       (null (assq target #:gell:entries)))
              ; LOADER has already collected the caller's pending entries.
              ; Keep that partially built module separate from this entry.
              (let ((#:gell:entries ()) (#:gell:instructions ()))
                (#:caml:foreign-assemble
                  (list (list 'fentry target 'subr1)
                        (list 'mov (kwote message) 'a1)
                        '(jmp raise) '(end))))))))
      instructions))

  (de #:caml:foreign-define-worker (argument)
    (let* ((name (car argument))
           (type (#:caml:foreign-system-call "expand_MLtype" (cadr argument)))
           (c-name (cddr argument))
           (signature (#:caml:foreign-system-call "MLtype_to_extern" type))
           (arguments (cadr signature))
           (result-type (cddr signature))
           (found (#:caml:foreign-locate c-name))
           (address (cdr found))
           (return-code (if (car signature) 11 (#:caml:foreign-type-code result-type)))
           (argument-codes (mapcar '#:caml:foreign-type-code arguments))
           (stub-name (#:caml:foreign-stub-name (car found) c-name return-code argument-codes))
           (stub (concat stub-name))
           (existing (assoc stub-name #:caml:foreign-bindings))
           (code ()))
      (when (eq address 0)
        (#:caml:foreign-fail (catenate "Unknown external procedure: " c-name)))
      (when (> (length arguments) 16)
        (#:caml:foreign-fail "External C calls accept at most 16 arguments"))
      (unless (memq return-code '(0 1 2 3 10 11))
        (#:caml:foreign-fail "Foreign array and indirect result types are unsupported"))
      (setq code
        (list (list 'fentry stub 'subr1)
              '(push (@ 102)) '(push 'ml_external_failure)
              '(push dlink) '(push tag) '(stack dlink) '(push (@ 101))
              '(mov a1 a2)
              (list 'mov (kwote (vector address return-code (apply 'vector argument-codes))) 'a1)
              '(jcall cons) '(jmp #:caml:foreign-dispatch)
              101 '(mov (& 1) dlink) '(adjstk '4)
              '(mov (car a1) a2) '(mov (cdr a1) a1) '(btnil a2 103)
              '(jcall #:caml:foreign-dispatch-failure) '(jmp raise)
              103 '(return) 102 '(jmp ml_raise_external_failure) '(end)))
      (setq #:caml:foreign-used t)
      (if existing
        (unless (equal (cdr existing) address)
          (#:caml:foreign-fail "External C binding changed within this process"))
        (progn
          (#:caml:foreign-assemble code)
          (newl #:caml:foreign-bindings (cons stub-name address))))
      (#:caml:foreign-system-call "load_global_valtype"
        (cons name (cons
          (cons 'Primitive (cons 1
            (append (list (cons 'Call (cons 1 stub-name)))
              (when (car signature) (list (car (get_global_sysvalue "nullconst")))))))
          type)))
      name))
  (de #:caml:foreign-define (argument)
    (#:caml:foreign-result '#:caml:foreign-define-worker argument))

  (loader '((fentry #:caml:foreign-define-entry subr1)
            (jcall #:caml:foreign-define) (bra 100)
            (fentry cload subr1)
            (jcall #:caml:foreign-load) (bra 100)
            (fentry address_of_external subr1)
            (jcall #:caml:foreign-address)
            100 (mov (car a1) a2) (mov (cdr a1) a1)
            (btnil a2 101) (jmp raise) 101 (return) (end)))
  (loaderesolve)
  (let ((binding (car (get_global_sysvalue "define_external_function"))))
    (rplaca binding ())
    (rplacd binding (vag (valfn '#:caml:foreign-define-entry))))
  (synonym '#:caml:foreign-original-normalize '#:gell:normalize)
  (remfn '#:gell:normalize)
  (de #:gell:normalize (instructions)
    (#:caml:foreign-ensure-references instructions)
    (#:caml:foreign-original-normalize instructions))
  (add-feature 'caml-linux-foreign))
