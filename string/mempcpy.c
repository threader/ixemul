#define _KERNEL
#include <ixemul.h>
#include <string.h>

void *
mempcpy(dst0, src0, length)
	void *dst0;
	const void *src0;
	size_t length;
{
	return (char *) memcpy (dst0, src0, length) + length;
}

