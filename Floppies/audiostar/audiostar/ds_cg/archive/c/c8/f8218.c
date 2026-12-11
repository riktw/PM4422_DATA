#include <stdio.h>
#include "../../headers.h"

f8218(arg1,arg2,node)
struct tokatt *arg1;
struct struct12 *arg2;
{
	struct tokatt *a3;
	int d7;
	struct leaf lfff0;

	if (arg1->t_token== -1)
	{
		d7=arg1->t_att[0].ar+1;
		if ((arg2->s0004[d7>>4]  &  (1 << (d7&0xf)))==0
		    || ((arg2->s0004[0]&1)==0 && refcount(arg1->t_att[0].ar)>1))
			return(0);
	}
	else
	{
		d7=arg1->t_token+18;
		if ((arg2->s0004[d7>>4]  &  (1 << (d7&0xf)))==0)
			return(0);
	}
	if (node==0)
		return(1);
	a3=e24d4;
	e24d4=arg1;
	lfff0=f2786(&nodes[node]);
	e24d4=a3;
	return(lfff0.e_att.ai);
}
