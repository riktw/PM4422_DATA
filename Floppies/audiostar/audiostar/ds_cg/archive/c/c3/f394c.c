#include "../../headers.h"

f394c(arg)
{
	int d7,d6;
	struct structx *a5;
	int **a4;

	if (arg==nneedreg)
	{
		for (a5=reglsthead; a5!=0; a5=a5->p0000)
		{
			for (d7=0; d7<nneedreg; d7++)
				if (e9be0[a5->x_regidx[d7]]!=e9be0[e9bc8[d7]])
					goto I3a2a;
			for (d7=0; d7<nneedreg; d7++)
			{
				for (d6=0; d7>d6; d6++)
					if ((a5->x_regidx[d6]==a5->x_regidx[d7])!=(e9bc8[d7]==e9bc8[d6]))
						goto I3a2a;
			}
			return;
I3a2a: ;
		}
		a5=(struct structx *)getmem(sizeof(struct structx));
		a5->p0000=reglsthead;
		for (d7=0; d7<nneedreg; d7++)
			a5->x_regidx[d7]=e9bc8[d7];
		reglsthead=a5;
	}
	else
	{
		a4=e9bd8[arg];
		for (d7=a4[0]-1; d7>=0; d7--)
		{
			e9bc8[arg]=a4[1+d7];
			f394c(arg+1);	/* recursive */
		}
	}
}
