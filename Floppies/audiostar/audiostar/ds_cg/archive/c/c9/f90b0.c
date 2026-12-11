#include "../../headers.h"

struct struct16 *f90b0(arg1,arg2)
struct tokatt *arg1;
struct struct12 *arg2;
{
	int d7;
	struct struct16 *a5;
	struct rstruct **a4;
	struct tokatt lffec;

	for (a5=e8184; a5<e8184+12; a5++)
	{
		if (arg1!=0)
		{
			if (f8218(arg1,&e5f20[a5->i0000],0)==0)
				continue;
		}
		else
		{
			if (a5->i0000!=0)
				continue;
		}
		if (a5->i0004[0]==0)
		{
			f85ea(a5->i0004[1],&lffec,arg1,0);
			if (f8218(&lffec,arg2,0)!=0)
				return(a5);
		}
		else
		{
			ead70=(int *)getmem((NREGS+1)*sizeof(int));
			ead70[0]=0;
			for (a4=e8298[a5->i0004[0]]; *a4!=0; a4++)
			{
				d7= *a4-rstructs;
				f85ea(a5->i0004[1],&lffec,arg1,d7);
				if (f8218(&lffec,arg2,0)!=0)
				{
					ead70[1+[ead70[0]]=d7;
					ead70[0]++;
				}
			}
			if (ead70[0]!=0)
				return(a5);
			freemem(ead70);
		}
	}
	return(0);
}
