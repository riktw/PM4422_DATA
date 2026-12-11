#include "../../headers.h"

stkregscnt()
{
#define	rp	a5
#define	i	d7
#define	stackp	a4
#define	tokenp	a3

	int i;
	struct rstruct *rp;
	struct tokatt *stackp;
	struct token *tokenp;
	int reg;

	for (rp=rstructs; rp<rstructs+NREGS; rp++)
		if (rp->r_tcount!=0)
			assert("rp->r_tcount==0");
	for (stackp=stack; stackp<&stack[stackheight]; stackp++)
	{
		if (stackp->t_token== -1)
			incrtcount(stackp->t_att[0].ar);
		else
		{
			tokenp= &tokens[stackp->t_token];
			for (i=0; i<TOKENSIZE; i++)
				if (tokenp->t_type[i]==EV_REG)
					incrtcount(stackp->t_att[i].ar);
		}
	}
	for (i=0; i<=NREGTYPES; i++)
		for (reg=0; reg<typenregs[i]; reg++)
			incrtcount(typeregidxp[i][reg]);
	for (rp=rstructs; rp<rstructs+NREGS; rp++)
	{
		if (rp->r_refcount!=rp->r_tcount)
			assert("rp->r_refcount==rp->r_tcount");
		rp->r_tcount=0;
	}
}
