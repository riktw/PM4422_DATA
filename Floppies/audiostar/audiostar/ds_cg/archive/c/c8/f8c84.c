#include "../../headers.h"

chgrefcounts(arg1,arg2)
struct tokatt *arg1;
{
	struct token *a5;
	int d7;

	if (arg1->t_token== -1)
	{
/*
 * r_refcount+=arg2
 */
		chgreftcount(arg1->t_att[0].ar,arg2,0);
		return;
	}

	a5= &tokens[arg1->t_token];
	for (d7=0; d7<TOKENSIZE; d7++)
		if (a5->t_type[d7]==EV_REG)
/*
 * r_refcount+=arg2
 */
			chgreftcount(arg1->t_att[d7].ar,arg2,0);
}
