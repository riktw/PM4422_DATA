#include "../../headers.h"

freeregplst()
{
	int regtype,reg;
	struct regplelem *a5,*a3;
	struct struct8 *a4;

	for (a5=regphead; a5!=0; a5=a3)
	{
		a3=a5->next;
		freemem(a5);
	}
	regphead=0;
	for (regtype=0; regtype<=NREGTYPES; regtype++)
	{
		for (reg=0; reg<typenregs[regtype]; reg++)
		{
			a4= &e8310[regtype][reg];
			a4->p0000=0;
			a4->i0004=0;
		}
	}
}
