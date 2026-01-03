#define _KERNEL
#include "ixemul.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

char *
strndup(str, n)
	const char *str;
	size_t n;
{
	char *copy;

	if (!(copy = (char *) syscall (SYS_malloc, n + 1)))
		return((char *)NULL);
	strncpy(copy, str, n);
	copy[n] = '\0';
	return(copy);
}

