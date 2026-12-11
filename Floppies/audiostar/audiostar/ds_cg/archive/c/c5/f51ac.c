#include <stdio.h>
#include "../../headers.h"
#include <ack/sd_class.h>

extern FILE *ostream;

symb_eop()
{
	fprintf(ostream,".symb\t'',.,%d,%d\n",sdc_eop,(short)e9f48);
}
