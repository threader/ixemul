#include <string.h>

char *
stpcpy (char *s1, const char *s2)
{
	while ((*s1++ = *s2++));
	return (s1-1);
}

