#include <stdio.h>
#include "../../headers.h"

error(arg1,arg2,arg3,arg4,arg5,arg6,arg7,arg8,arg9)
{
	fprintf(stderr,"error: ");
	fprintf(stderr,arg1,arg2,arg3,arg4,arg5,arg6,arg7,arg8,arg9);
	fprintf(stderr,"\n");
	closeout();
	exit(-1);
}
