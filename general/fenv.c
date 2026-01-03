#define _KERNEL
#include "ixemul.h"
#include <fenv.h>

/* If the default argument is used we use this value.  */
const fenv_t __fe_dfl_env __attribute__ ((aligned (8))) = 0x0UL;
