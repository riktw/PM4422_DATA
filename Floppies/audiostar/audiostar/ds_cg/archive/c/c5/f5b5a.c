#include <stdio.h>
#include "../../headers.h"
#include <ack/sd_class.h>

extern FILE *ostream;

savereg(regname,loffset,size)
char *regname;
{
/*
 * NREG registers available for permanent allocation in a function
 * 68k44: NREG==9: d3,d4,d5,d6,d7,a2,a3,a4,a5.
 */
	if (regnr>=9)
		assert("regnr < NREG");
	savregs[regnr].regname=regname;
	savregs[regnr].loffset=loffset;
	savregs[regnr].size=size;
	regnr++;
	if (loffset== -1)
	{
		if (sdcbodflg)
			fprintf(ostream,".symb\t'%s',%ld,%d\n",regname,arg3,sdc_rgt);
		if (nsavreg==0)
		{
			fprintf(ostream,"Save all regvars for nonlocal goto\n");
			nsavreg++;
		}
	}
	else
	{
		if (loffset>=0)
			fprintf(ostream,"Parameter %ld into %s\n",loffset,regname);
		else
			fprintf(ostream,"Local %ld into %s\n",loffset,regname);
		if (sdcbodflg)
			fprintf(ostream,".symb\t'',%ld,%d,%d\n",loffset,sdc_ltr,offtoreg(loffset));
	}
}
