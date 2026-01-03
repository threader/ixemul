#define _KERNEL
#include "ixemul.h"

#include <stdlib.h>

long double
strtold(const char *s, char **sp)
{
	return strtod(s, sp);
}

