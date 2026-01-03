#include <wchar.h>

wchar_t *wcsncpy(wchar_t *p, const wchar_t *q, size_t n)
{
	wchar_t *s = p;

	if (n != 0)
	{
		do
		{
			if (!(*p++ = *q++))
			{
				while (--n != 0)
					*p++=0;
				break;
			}
		}
		while (--n != 0);
	}

	return s;
}
