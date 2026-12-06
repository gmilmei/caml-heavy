printer lambda =
delimitor "\""
rule  exp0 =
    print SVar s -> IDENT s
        | e -> [Literal "("; exp e; Literal ")"]

and  app =
    print SApply (e,e0) -> [<hov 1>app e; \-; exp0 e0]
        | e -> exp0 e

and entry exp =
    print SLambda ((s,sl),e)
           -> [<hov 1>Literal "\\"; IDENT s;
                      * (print s -> \-; IDENT s) sl; Literal "."; \-;
                      exp e]
        | e -> app e
;;

