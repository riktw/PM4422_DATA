#include <stdio.h>
#include "../../headers.h"


char *match(arg1,arg2)
char *arg1;
{
	int d7,d6;
	struct leaf lfff0;

	assign2(d6,arg1);

	if (arg2==3)
	{
		if (d6<3)
			return(0);
	}
	else if (d6!=arg2)
		return(0);

	for (d7=0; d6>d7; d7++)
		if (*arg1++!=matchp[d7].t_token)
			return(0);

	for (d7=0; d6>d7; d7++)
	{
		if (matchp[d7].t_att[0].ai==0)
			ematts[d7].e_typ=0;
		else if ((ematts[d7].e_typ=emetype(matchp[d7].t_token))==EV_INT)
			ematts[d7].e_att.ai=matchp[d7].t_att[2].ai;
		else
			ematts[d7].e_att.as=matchp[d7].t_att[1].as;
	}

	assign2(d7,arg1);

	if (d7!=0)
	{
		lfff0=f2786(&nodes[d7]);
		if (lfff0.e_typ!=EV_INT || lfff0.e_att.ai==0)
			return(0);
	}

	if (debug)
	{
		fprintf(stderr,"Matched:");
		for (d7=0; d6>d7; d7++)
			fprintf(stderr," %3.3s",&emmnemos[matchp[d7].t_token-1]);
		fprintf(stderr,"\n");
	}

	oldmatchp=matchp;
	matchp+=d6;
	return(arg1);
}
