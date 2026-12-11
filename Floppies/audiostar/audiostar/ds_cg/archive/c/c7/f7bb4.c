#include "../../headers.h"

char *getmem(arg)
{
	char *a5;

	a5=malloc(arg);
	if (a5==0)
		faterr("Out of memory");
	return(a5);
}
