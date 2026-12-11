#include <stdio.h>
#include "../../headers.h"

faterr(arg1,arg2,arg3,arg4,arg5,arg6,arg7,arg8,arg9)
{
	fprintf(stderr,"fatal: ");
	fprintf(stderr,arg1,arg2,arg3,arg4,arg5,arg6,arg7,arg8,arg9);
	fprintf(stderr,"\n");
	closeout();
	illins();
	exit(-1);
}
