#include <wchar.h>

size_t wcstombs(char *dest, const wchar_t *src, size_t len)
{
	const wchar_t *srcptr = src;
	return wcsrtombs(dest, &srcptr, len, NULL);
}
