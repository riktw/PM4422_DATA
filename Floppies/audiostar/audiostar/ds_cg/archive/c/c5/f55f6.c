#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

prlabstr()
{
	if (labstr[0]==0)
		return;
	if (part_size!=0)
		assert("part_size == 0");
	fprintf(ostream,"%s:",labstr);
}
