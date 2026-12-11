#include "../../headers.h"

procbegin(gtoflg)
{
	int regtype,reg;
	struct regplelem *a5;
	struct rstruct *lfff0;

	textsegm();
	inisavreg();
	for (regtype=0; regtype<=NREGTYPES; regtype++)
	{
		for (reg=0; reg<typenregs[regtype]; reg++)
		{
			if (gtoflg) /* Save all regs for non-local goto */
			{
				lfff0= &rstructs[typeregidxp[regtype][reg]];
				savereg(codestrings[lfff0->regnamidx],-1,lfff0->size);
			}
			else if (e8310[regtype][reg].i0004>0)
			{
				a5=e8310[regtype][reg].regparp;
				a5->regidx=typeregidxp[regtype][reg];
				savereg(codestrings[rstructs[a5->regidx].regnamidx],a5->offset,a5->size);
			}
		}
	}
	pprocbegin();
}
