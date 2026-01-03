#include <stdio.h>
#include <stdlib.h>

/* This is used by the `assert' macro.  */
extern void __eprintf (const char *, const char *, unsigned int, const char *) __attribute__ ((__noreturn__));

void
__eprintf (const char *string, const char *expression, unsigned int line, const char *filename)
{
  fprintf (stderr, string, expression, line, filename);
  fflush (stderr);
  abort ();
}
