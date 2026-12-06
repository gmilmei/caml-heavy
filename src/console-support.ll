; Prepare native console and checkpoint adapters before saving the base image.
(unless (featurep 'caml-console-support)
; Caml's LAP emitter assumes the old machine runtime polls interrupts.
; Add INTEST at code entries and branch labels of new interactive fragments.
; Preserve the native SUBR2 interface used by DML and the grammar loader.
(synonym '#:caml:console-original-loader 'ml_loader)
(de #:caml:console-loader (instructions ignored)
  (let (result)
    (mapc (lambda (instruction)
            (newl result instruction)
            (when (or (and (atom instruction) instruction)
                      (and (consp instruction) (eq (car instruction) 'entry))
                      (equal instruction '(eval (mlentry))))
              (newl result '(intest))))
          instructions)
    (#:caml:console-original-loader (nreverse result) ignored)))
(loader '((fentry ml_loader subr2) (jmp #:caml:console-loader) (end)))
(loaderesolve)
(defextern #:caml:console-signal (fix t) t "signal")
(#:caml:console-signal 2 (vag (getglobal "ll_break")))
(setq #:sys-package:itsoft 'ml_itsoft)
(synonym 'syserror '#:ml_itsoft:syserror)
(loadfile "src/session.ll" t)
  (add-feature 'caml-console-support))
