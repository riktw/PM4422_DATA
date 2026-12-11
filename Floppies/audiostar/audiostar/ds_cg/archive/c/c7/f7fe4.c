#include "../../headers.h"

s1268gtol(arg)
struct struct1268 *arg;
{
	arg->stackheight=stackheight;
	copy(stack,arg->stack,stackheight*sizeof(struct tokatt));
	arg->nallreg=nallreg;
	copy(allocregs,arg->allocregs,nallreg*sizeof(int));
	arg->p0158=e24d4;
	copy(ematts,arg->ematts,5*sizeof(struct leaf));
	copy(rstructs,arg->rstructs,NREGS*sizeof(struct rstruct));
	arg->nemlines=nemlines;
	copy(emlines,arg->emlines,nemlines*sizeof(struct tokatt));
	arg->matchp=matchp;
	arg->oldmatchp=oldmatchp;
	arg->tokpatlen=tokpatlen;
	arg->nstrent=nstrent;
}
