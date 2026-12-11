#include <stdio.h>
#include "../../headers.h"
#include <ack/sd_class.h>

extern FILE *ostream;

symb_fnr(arg)
short arg;
{
	if (sdcbodflg)
	{
		textsegm();
		fprintf(ostream,".symb\t'',.,%d,%d\n",sdc_fnr,arg);
	}
}
