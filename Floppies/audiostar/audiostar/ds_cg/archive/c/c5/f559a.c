#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

f559a()
{
	if (labstr[0]==0)
		return;
	if (part_size!='\0')
		assert("part_size == 0");
	fprintf(ostream,"%s:",labstr);
	labstr[0]='\0';
}
