#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

f5fea(arg)
{
	int d7;
	if (arg==8)
		for(;;)
		{
			d7=emgetchknum(0x821c);
			if (d7==255)
				return;
			f4ee4(d7);
			fprintf(ostream,".define %s\n",e9d44);
		}
	while (emgetchknum(0xbfff)!=255)
		;
}
