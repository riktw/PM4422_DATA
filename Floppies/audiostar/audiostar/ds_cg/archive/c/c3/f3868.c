#include "../../headers.h"

struct structx *f3868(arg1,nreg)
int *arg1[];
{
	int d7,d6,d5;

	d5=0;
	for (d7=0; d7<NREGS; d7++)
	{
		e9be0[d7]=d5;
		d5++;
		if (refcount(d7)!=0)
			continue;
		for (d6=0; d7>d6; d6++)
		{
			if (e4984[d7]==e4984[d6] && 
			    tokcompare(&rstructs[d7].r_contents,&rstructs[d6].r_contents)!=0)
			{
				e9be0[d7]=e9be0[d6];
				break;
			}
		}
	}
	nneedreg=nreg;
	e9bd8=arg1;
	reglsthead=0;
	f394c(0);
	return(reglsthead);
}
