#define _KERNEL
#include "ixemul.h"
#include <libgen.h>
#include <string.h>

/* Copyright 2005 Shaun Jackman
 * Permission to use, copy, modify, and distribute this software
 * is freely granted, provided that this notice is preserved.
 */

/* Adjusted for amiga path support by Harry Sintonen. */

char *basename(char *path)
{
	char *p;
	if( path == NULL || *path == '\0' )
		return ".";
	p = path + strlen(path) - 1;
	while( *p == '/' ) {
		if( p == path )
			return path;
		*p-- = '\0';
	}
	while( p >= path && *p != '/' && *p != ':' )
		p--;
	return p + 1;
}

char *dirname(char *path)
{
	char *p;
	if( path == NULL || *path == '\0' )
		return ".";
	p = path + strlen(path) - 1;
	while( *p == '/' ) {
		if( p == path )
			return path;
		*p-- = '\0';
	}
	while( p >= path && *p != '/' && *p != ':' )
		p--;
	return
		p < path ? "." :
		p == path ? (p[0] == '/' ? "/" : ":") :
		*p == ':' ? (p[1] = '\0', path) :
		(*p = '\0', path);
}
