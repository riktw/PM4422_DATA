#include "../../headers.h"

getsize(stackp)
struct tokatt *stackp;
{
	if (stackp->t_token== -1)
		return(rstructs[stackp->t_att[0].ar].r_size);
	else
		return(tokens[stackp->t_token].t_size);
}
