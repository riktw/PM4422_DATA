#include "../../headers.h"

char *newstrent(arg)
{
	char *a5;
	if (nstrent==500)
		faterr("String table overflow");
	a5=getmem(arg+1);
	stradrs[nstrent]=a5;
	nstrent++;
	return(a5);
}
