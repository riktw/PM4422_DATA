#include <stdio.h>
#include "../../headers.h"
#include <ack/sd_class.h>

extern FILE *ostream;

pprocbegin()
{
	struct reg *a5;

	if (sdcbodflg && regnr!=0)
		fprintf(ostream,".symb\t'',%ld,%d\n",-gap,sdc_gap);
	fprintf(ostream,"link\ta6,#-%ld\n",gap);
	if (regnr>=2)
	{
		fprintf(ostream,"movem.l\t");
		a5=savregs;
		for (;;)
		{
			fprintf(ostream,"%s",a5->regname);
			if (a5== &savregs[regnr])
				break;
			putc('/',ostream);
		}
		fprintf(ostream,",-(sp)");
	}
	else
		for (a5=savregs; a5<&savregs[regnr]; a5++)
			fprintf(ostream,"move.l\t%s,-(sp)",a5->regname);
	for (a5=savregs; a5<&savregs[regnr]; a5++)
		if (a5->loffset>=0)	/* reg for parameter */
			fprintf(ostream,"move.l\t%ld(a6), %s",a5->loffset,a5->regname);
}
