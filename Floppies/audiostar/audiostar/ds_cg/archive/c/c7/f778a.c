#include "../../headers.h"

f778a(arg1,regtype)
struct regplelem *arg1;
{
	int d7,d6;
	struct struct8 *a5;
	struct regplelem *a3;

	if (regtype!=0 && typenregs[regtype]!=0)
	{
		if (arg1->size!=rstructs[*typeregidxp[regtype]].size)
			d6= -1;
		else
			d6=cvhllrefc(arg1->offset,arg1->size,arg1->type,arg1->hllrefcnt,regtype);
		a5=e8310[regtype];
		if (d6>a5[typenregs[regtype]-1].i0004)
		{
			a3=a5[typenregs[regtype]-1].p0000;
			for (d7=typenregs[regtype]-1; d7>0; d7--)
				if (d6>a5[d7-1].i0004)
					a5[d7]=a5[d7-1];
			a5[d7].p0000=arg1;
			a5[d7].i0004=d6;
			arg1=a3;
			if (a3==0)
				return;
		}
	}
	if (typenregs[0]==0)
		return;
	if (arg1->size!=rstructs[*typeregidxp[0]].size)
		d6= -1;
	else
		d6=cvhllrefc(arg1->offset,arg1->size,arg1->type,arg1->hllrefcnt,0);
	a5=e8310[0];
	if (d6<=a5[typenregs[0]-1].i0004)
		return;
	for (d7=typenregs[0]-1; d7>0; d7--)
	{
		if (d6<=a5[d7-1].i0004)
			break;
		a5[d7]=a5[d7-1];
	}
	a5[d7].p0000=arg1;
	a5[d7].i0004=d6;
}
