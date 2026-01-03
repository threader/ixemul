#include <wchar.h>
#include <stddef.h>

wchar_t *wcsstr(const wchar_t *p, const wchar_t *q)
{
	size_t i, j;

	for(i = 0; p[i]; ++i)
	{
		for(j = 0; p[i + j] == q[j]; ++j);

		if(!q[j])
			return (wchar_t*) p+i;
	}

	return NULL;
}
