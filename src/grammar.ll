; Keep the historical grammar compiler, replacing only its external filter.
(unless (featurep 'caml-modern-yacc)
  (CAML_app (car (get_global_sysvalue "store_sys_value"))
    (cons "camlyacc_directory" (catenate (current-directory) "/bin/")))
  (add-feature 'caml-modern-yacc))
