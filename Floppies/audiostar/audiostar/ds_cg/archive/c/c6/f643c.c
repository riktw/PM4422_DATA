#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

prleafatt(arg)
{
	struct leaf lfff8;

	lfff8=f2786(&nodes[arg]);
	switch (lfff8.e_typ)
	{
	default:
		assert("FALSE");
	case EV_INT:
		fprintf(ostream,"%ld",lfff8.e_att.ai);
		break;
	case EV_REG:
		fprintf(ostream,"%s",e58d8[rstructs[lfff8.e_att.ar].regnamidx]);
		break;
	case EV_STR:
		fprintf(ostream,"%s",lfff8.e_att.as);
		break;
	}
}
