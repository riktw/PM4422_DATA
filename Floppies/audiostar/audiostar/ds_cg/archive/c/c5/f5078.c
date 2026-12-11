#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

f5078(arg)
char *arg;
{
	fprintf(ostream,".symb\t'%s',%s,%d",arg,e9d44,symbclass);
	if (ea054!=0)
		fprintf(ostream,",%d\n",ea054);
	else
		fprintf(ostream,"\n");
}
