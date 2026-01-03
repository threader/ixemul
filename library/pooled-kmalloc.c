/*
 *  This file is part of ixemul.library for the Amiga.
 *  Copyright (C) 1991, 1992  Markus M. Wild
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the Free
 *  Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 *  kmalloc.c,v 1.1.1.1 1994/04/04 04:30:54 amiga Exp
 *
 *  kmalloc.c,v
 * Revision 1.1.1.1  1994/04/04  04:30:54  amiga
 * Initial CVS check in.
 *
 *  Revision 1.3  1992/08/09  20:57:37  amiga
 *  add declaration
 *
 *  Revision 1.2  1992/05/22  01:43:35  mwild
 *  use buddy-alloc memory management
 *
 * Revision 1.1  1992/05/14  19:55:40  mwild
 * Initial revision
 *
 */

#define _KERNEL
#include "ixemul.h"
#include "ixalloc.h"
#include "kprintf.h"

#include <exec/memory.h>
#include <stdio.h>

#ifndef USE_OLD_ALLOC

extern void *ix_prv_mempool;

/* This is a very simple and crude malloc package, only intended to
   be used inside the library. We don't record what we allocated, as all
   allocations are inside objects that are resource tracked, so no memory
   should be lost (currently write buffers and memory files are allocated
   with these functions) */

typedef struct
{
	size_t size;
} __kmalloc_t;

#define KMALLOC_HEADER_SIZE     ((sizeof(__kmalloc_t) + MEM_BLOCKMASK) & ~MEM_BLOCKMASK)
#define KMALLOC_HEADER_2MEM(_h) ((void *)(((u_char *)(_h)) + KMALLOC_HEADER_SIZE))
#define KMALLOC_MEM_2HEADER(_m) ((__kmalloc_t *)(((u_char *)(_m)) - KMALLOC_HEADER_SIZE))

#define b_alloc(_b) AllocPooledAligned(ix_prv_mempool, (_b) + KMALLOC_HEADER_SIZE, IXALLOC_ALIGN, KMALLOC_HEADER_SIZE)
#define b_free(_h)  FreePooled(ix_prv_mempool, (_h), (_h)->size + KMALLOC_HEADER_SIZE)

void *
kmalloc (size_t size)
{
	__kmalloc_t *res;

	/* always allocate a quantity of long words so we can CopyMemQuick() later */
	size = (size + 3) & ~3;

	res = (__kmalloc_t *) b_alloc(size);
	if (res)
	{
		res->size = size;
		return KMALLOC_HEADER_2MEM(res);
	}

	return NULL;
}

void *
krealloc (void *old_mem, size_t new_size)
{
	__kmalloc_t *old_block;
	void *res = NULL;

	if (!old_mem)
		return kmalloc(new_size);

	/* always allocate a quantity of long words */
	new_size = (new_size + 3) & ~3;

	/* in that case the block is already large enough */
	old_block = KMALLOC_MEM_2HEADER(old_mem);
	if(old_block->size >= new_size)
		return old_mem;

	res = kmalloc(new_size);
	if (res)
	{
		CopyMemQuick (old_mem, res, old_block->size);

		/* according to the manpage, the old buffer should only be
		 * freed, if the allocation of the new buffer was successful */
		kfree (old_mem);
	}

	return res;
}

void
kfree (void *mem)
{
	if (!mem)
		return;

	b_free(KMALLOC_MEM_2HEADER(mem));
}

#endif /* USE_OLD_ALLOC */
