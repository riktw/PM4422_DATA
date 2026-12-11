#include "../../headers.h"

/*
 * Compare function used by qsort() when sorting the string table.
 */

stradrcmp(arg1,arg2)
char **arg1,**arg2;
{
	if (*arg2==*arg1)
		assert("*p1 != *p2");
	if (*arg1<*arg2)
		return(-1);
	return(1);
}
