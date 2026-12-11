#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

f5002()
{
	fprintf(ostream,".symb\t'%s',%ld,%d",e9c44,ea058,symbclass);
	if (ea054!=0)
		fprintf(ostream,",%d\n",ea054);
	else
		fprintf(ostream,"\n");
}
