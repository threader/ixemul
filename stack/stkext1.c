
#ifdef __PPC__

/* Called with the return address of the caller in r0.
 * Can't change any register besides r0, r11-r12, ctr, ccr0.
 * Puts r0 back into lr before returning.
 */

asm("\n"
"	.section \".text\"\n"
"	.align  2\n"
"	.globl  __stkext1\n"
"	.type   __stkext1,@function\n"
"\n"
"__stkext1:\n"
#if defined(LBASEREL)
"	addis   12,13,__stk_limit@drelha\n"
"	mflr    11\n"
"	lwz     12,__stk_limit@drell(12)\n"
#elif defined(BASEREL)
"	mflr    11\n"
"	lwz     12,__stk_limit@sdarel(13)\n"
#else
"	lis     12,__stk_limit@ha\n"
"	mflr    11\n"
"	lwz     12,__stk_limit@l(12)\n"
#endif
"	mtctr   11\n"
"	cmp     0,12,1\n"
"	mtlr    0\n"
"	bltctr+\n"
"	b       __stkext_f\n"
"__end_stkext1:\n"
"	.size   __stkext1,__end_stkext1-__stkext1\n"
);

#endif

