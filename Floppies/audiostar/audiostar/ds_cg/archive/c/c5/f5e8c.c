#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

pprocend()
{
	struct reg *a5;

	if (regnr>=2)
	{
		fprintf(ostream,"movem.l\t(sp)+,");
		a5=savregs;
		for (;;)
		{
			fprintf(ostream,"%s",a5->regname);
			a5++;
			if (a5== &savregs[regnr])
				break;
			putc('/',ostream);
		}
		fprintf(ostream,"\n");
	}
	else
		for (a5= &savregs[regnr-1]; a5>=savregs; a5--)
			fprintf(ostream,"move.l\t(sp)+,%s\n",a5->regname);
	fprintf(ostream,"unlk\ta6\n");
	fprintf(ostream,"rts\n");
}
