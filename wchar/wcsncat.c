#include <wchar.h>

wchar_t *wcsncat(wchar_t *p, const wchar_t *q, size_t n)
{
		wchar_t *s = p;

	if (n != 0)
	{
		while(*p)
			++p;

		do
		{
			if (!(*p++ = *q++))
				break;
		}
		while (--n != 0);

		if(n == 0)
			*p = 0;
	}

	return s;
}
