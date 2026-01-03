#define _KERNEL
#include "ixemul.h"
#include <wchar.h>

size_t mbrlen(const char *s, size_t n, mbstate_t *ps)
{
	if(!ps)
	{
		usetup;
		ps = &u_ptr->u_is;
	}

	return mbrtowc (NULL, s, n, ps);
}
