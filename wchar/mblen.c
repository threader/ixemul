#include <stdlib.h>
#include <wchar.h>

/* from stdlib.h */
#undef mblen
int mblen(const char* s, size_t n)
{
	return mbrlen(s, n, NULL);
}
