#include <stdlib.h>
#include <wchar.h>

/* from stdlib.h */
#undef wctomb
int wctomb(char *pwc, wchar_t s)
{
	return wcrtomb(pwc, s, NULL);
}
