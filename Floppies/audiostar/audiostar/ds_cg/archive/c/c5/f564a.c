#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

pdatpart()
{
	if (part_size==0)
		return;
	fprintf(ostream,".data4\t0x%lx\n",part_data);
	part_size=0;
	part_data=0;
}
