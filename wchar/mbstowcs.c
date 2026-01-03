#include <stdlib.h>
#include <wchar.h>

/* from stdlib.h */
#undef mbstowcs
size_t mbstowcs(wchar_t *dest, const char *src, size_t n)
{
	return mbsrtowcs(dest, &src, n, NULL);
}
