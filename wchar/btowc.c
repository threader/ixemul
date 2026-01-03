#include <wchar.h>

wint_t btowc(int c)
{
	if(c == EOF)
		return WEOF;

	return c > 0x7f ? WEOF : c;
}
