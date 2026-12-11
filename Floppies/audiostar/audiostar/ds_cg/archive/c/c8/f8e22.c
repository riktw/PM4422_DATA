#include "../../headers.h"

f8e22(stackp,lookah,cgenflg)
struct tokatt *stackp;
{
	struct tokatt lfec0[MAXFSTACK];
	struct tokatt *lfebc;
	int lfea0[7];
	int d7,cost,diff,d4,d3;
	struct tokatt *a5;
	struct struct24 *a4;
	struct rstruct **a3,*a2;

	cost=0;
	for (a5=stack; a5<=stackp; stackp--)
	{
		for (a4=e7fd4; a4<e7fd4+18; a4++)
		{
			if (f8218(a5,&e5f20[a4->i0000],a4->i0004)==0)
				continue;
			if (a4->i0008>=0)
			{
				for (a3=e8298[a4->i0008]; *a3!=0; a3++)
				{
					a2= *a3;
					if (refcount(a2-rstructs)==0)
						break;
				}
				if (a2==0)
					continue;
			}
			lfebc= &stack[stackheight-1];
			diff=lfebc-a5;
			if (diff>MAXFSTACK)
				assert("diff<=MAXFSTACK");
			for (d7=1; diff>=d7; d7++)
				lfec0[d7-1]=a5[d7];
			stackheight-=diff;
			d3=tokpatlen;
			tokpatlen=1;
			d4=nallreg;
			for (d7=0; d4>d7; d7++)
				lfea0[d7]=allocregs[d7];
			if (a4->i0008>=0)
			{
				nallreg=1;
				allocregs[0]=a2-rstructs;
/*
 * r_refcount++
 */
				chgreftcount(allocregs[0],1,0);
			}
			else
				nallreg=0;
			cost+=codegen(&rules[a4->s24_ruleidx],lookah,cgenflg,0x7fff,0);
			cost+=costfunc(a4->s24_costnode1,a4->s24_costnode2);
			tokpatlen=d3;
			for (d7=0; diff>d7; d7++)
			{
				stack[stackheight]=lfec0[d7];
				stackheight++;
			}
			nallreg=d4;
			for (d7=0; d4>d7; d7++)
				allocregs[d7]=lfea0[d7];
			goto I909a;
		}
		assert("FALSE");
I909a: ;
	}
	return(cost);
}
