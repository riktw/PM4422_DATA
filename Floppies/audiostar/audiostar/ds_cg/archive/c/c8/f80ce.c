#include "../../headers.h"

s1268ltog(arg)
struct struct1268 *arg;
{
	stackheight=arg->stackheight;
	copy(arg->stackheight,stack,stackheight*sizeof(struct tokatt));
	nallreg=arg->nallreg;
	copy(arg->allocregs,allocregs,nallreg*sizeof(int));
	e24d4=arg->p0158;
	copy(arg->ematts,ematts,5*sizeof(struct leaf));
	copy(arg->rstructs,rstructs,NREGS*sizeof(struct rstruct));
	nemlines=arg->nemlines;
	copy(arg->emlines,emlines,nemlines*sizeof(struct tokatt));
	matchp=arg->matchp;
	oldmatchp=arg->oldmatchp;
	tokpatlen=arg->tokpatlen;
	trimstrtbl(arg->nstrent);
}
