#include <stdio.h>
#include "../../headers.h"

extern FILE *istream;

openifile(arg)
char *arg;
{
	if ((istream=freopen(arg,"r",stdin))==0)
		error("Can't open %s",arg);
	if (getemnum2()!=0xad)
		error("Bad format %s",arg);
}
