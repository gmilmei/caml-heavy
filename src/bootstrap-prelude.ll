; Continue after bootstrap.ll in the same Le-Lisp process.
(setq #:system:read-case-flag t)
(unless (boundp '#:caml:loaded-modules)
  (defvar #:caml:loaded-modules '("glob")))
(de #:caml:load-object (name)
  (unless (member name #:caml:loaded-modules)
    (print "CAML-BOOTSTRAP " name)
    (caml_loadfile (catenate "src/caml/lap/" name ".lo") t)
    (loaderesolve)
    (newl #:caml:loaded-modules name)
    (print "CAML-MODULE-OK " name)))

(defvar store_global_type (ml_get_global_value "store_global_type"))
(defvar load_global_types (ml_get_global_value "load_global_types"))
(defvar get_global_type (ml_get_global_value "get_global_type_num"))
(defvar get_global_systype (ml_get_global_value "get_sys_type_num"))
(defvar load_global_label (ml_get_global_value "load_global_label"))
(defvar get_global_overloaded_value (ml_get_global_value "get_global_overloaded_value"))
(defvar load_global_ovtype (ml_get_global_value "load_global_ovtype"))
(de mloval (name)
  (#:caml:quoted-global name (CAML_apply get_global_overloaded_value name)))

; The historical patch restores Sun/Sony machine addresses and terminal state.
; Neither operation applies to this portable C backend.
(de ml_patch_restore () ())

(progn
  (load "src/caml-file-hooks.ll")
  (unless (typefn '#:caml:host-syserror)
    (synonym '#:caml:host-syserror 'syserror))
  (#:caml:load-object "F-save")
  (synonym 'syserror '#:caml:host-syserror)
  (#:caml:load-object "F-streams")
  (ml_store_global_value "current_system" (string (system))
    '((Value 1 Ordinary_value . Unknown_value) 2))
  (ml_store_global_value "caml_directory"
    (let ((directory (current-directory)))
      (if (and (gt (slen directory) 1)
               (eq (sref directory (sub1 (slen directory))) 47))
          (substring directory 0 (sub1 (slen directory))) directory))
    '((Value 1 Ordinary_value . Unknown_value) 2))
  (ml_store_global_value "caml_version" "V3.1"
    '((Value 1 Ordinary_value . Unknown_value) 2))
  (ml_store_global_value "caml_name" "Saint_Jean_Baptiste"
    '((Value 1 Ordinary_value . Unknown_value) 2))
  (ml_store_global_value "system_directory" "src/caml/lap/"
    '((Value 1 Ordinary_value . Unknown_value) 2))
  (setq banner
    (let ((today (date)))
      (catenate "   CAML (" (string (system)) ") (V3.1.1) by INRIA "
                (substring (short-string-date today) 0 7) " "
                (if (lt (vref today 2) 10) " " "") (string (vref today 2)))))
  (ml_store_global_value "banner" banner
    '((Value 1 Ordinary_value . Unknown_value) 2))
  (mapc '#:caml:load-object
    '("init_prelude" "ints" "nats" "big_ints" "ratios" "nums" "F-nums" "prelude"))
  (print "CAML-PRELUDE-OK"))
