/* $Id: c-fail.c,v 7.1 91/05/28 20:49:40 ddr Exp $ */
/* Pour declencher des exceptions CAML a partir d'une fonction C */

#include "../common/lelisp.h"

void failwith(s)
     char * s;
{
  pusharg(LLT_STRING, s);
  (void) lispcall(LLT_T, 1, getsym("ml_external_failure"));
}
