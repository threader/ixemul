#include <string.h>

char *
stpncpy (char *s1, const char *s2, size_t n)
{
	char *s = s1;
	if (n != 0)
	{
		do {
			if (!(*s1++ = *s2++))
			{
				while (--n != 0)
					*s1++=0;
				break;
			}
			s = s1;
		} while (--n != 0);
	}
	return s;
}

