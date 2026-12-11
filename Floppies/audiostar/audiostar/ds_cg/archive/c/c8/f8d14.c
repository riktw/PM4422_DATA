#include "../../headers.h"

f8d14(arg1,arg2,lookah,cgenflg,arg5)
struct tokatt *arg1;
struct struct16 *arg2;
unsigned int cgenflg;
{
	struct tokatt lff60[MAXSAVE];
	struct tokatt *a5;
	int d7,diff,d5,d4;

	a5= &stack[stackheight-1];
	diff=a5-arg1;
	if (diff>MAXSAVE)
		assert("diff<=MAXSAVE");
	for (d7=1; diff>=d7; d7++)
		lff60[d7-1]=arg1[d7];
	stackheight-=diff;
	d4=tokpatlen;
	tokpatlen=1;
	d5=codegen(&rules[arg2->i0004[2]],lookah,cgenflg,0x7fff,arg5);
	tokpatlen=d4;
	for (d7=0; diff>d7; d7++)
	{
		stack[stackheight]=lff60[d7];
		stackheight++;
	}
	nallreg=0;
	return(d5);
}
