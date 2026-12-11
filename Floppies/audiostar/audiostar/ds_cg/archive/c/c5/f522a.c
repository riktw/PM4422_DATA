#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

prsymbreg(arg1,arg2,arg3,arg4)
{
	fprintf(ostream,".symb\t'%s',%ld,%d,%d\n",arg1,arg2,(short)arg3,(short)arg4);
}
