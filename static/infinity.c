/* infinity.c - copy from libm directly */
extern const union __infinity_un {
	unsigned char   __uc[8];
	double          __ud;
} __infinity;

extern const union __nan_un {
	unsigned char __uc[sizeof(float)];
	float         __uf;
} __nan;

/* bytes for +Infinity on powerpc */
const union __infinity_un __infinity = { { 0x7f, 0xf0, 0, 0, 0, 0, 0, 0 } };

/* bytes for NaN */
const union __nan_un __nan = { { 0xff, 0xc0, 0, 0 } };
