#include "ixemul.h"

/* I wish I knew a more elegant way to do this:

   sstr(STACKSIZE) -> str((16384)) -> "(16384)"
*/
#define str(s) #s
#define sstr(s) str(s)

#ifndef __PPC__
asm("\n"
"	.data\n"
"	.even\n"
"	.globl  ___stack\n"
"	.ascii  \"StCk\"\n"        | Magic cookie
"___stack:\n"
"	.long   " sstr(STACKSIZE) "\n"
"	.ascii  \"sTcK\"\n"        | Magic cookie
);
#else
asm("\n"
"	.section \".data\"\n"
"	.align  2\n"
"	.globl  __stack\n"
"	.ascii  \"StCk\"\n"        /* Magic cookie */
"__stack:\n"
"	.long   " sstr(STACKSIZE * 2) "\n"
"	.ascii  \"sTcK\"\n"        /* Magic cookie */
);

#endif
