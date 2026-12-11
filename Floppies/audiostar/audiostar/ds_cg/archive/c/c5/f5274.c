#include <stdio.h>
#include "../../headers.h"
#include <ack/sd_class.h>

extern FILE *ostream;

symb_lab()
{
	if (sdcbodflg && (label=f68e6((short)e9c3c))!=0)
		fprintf(ostream,".symb\t'%s',.,%d\n",label,sdc_lab);
}
