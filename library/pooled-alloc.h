#ifndef _IXALLOC_H_
#define _IXALLOC_H_

/* Define USE_OLD_ALLOC if you want to use old buddy allocator */
/* #define USE_OLD_ALLOC */

#ifndef USE_OLD_ALLOC

/*
 * Pooled allocator
 */

#define IXALLOC_ALIGN (8) /* Default aligment to 64-bit's */

#define IXALLOC_PRV_POOL_SIZE (256 * 1024)
#define IXALLOC_PUB_POOL_SIZE (512 * 1024)

#else

/*
 * Buddy allocator
 */

/* Protos */
void   *b_alloc(int size, unsigned pool);
void    b_free(void *fb, int size);

#endif /* USE_OLD_ALLOC */

/*
 * Common stuff
 */

#ifdef USE_VMEM
#  ifndef MEMF_SWAP
#     define MEMF_SWAP   (1L<<11)
#  endif
#else
#  undef MEMF_SWAP
#  define MEMF_SWAP      0
#endif

#endif /* _IXALLOC_H_ */
