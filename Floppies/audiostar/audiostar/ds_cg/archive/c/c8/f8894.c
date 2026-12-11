#include "../../headers.h"

tokcompare(arg1,arg2)
struct tokatt *arg1,*arg2;
{
	struct token *a5;
	int d7;

	if (arg2->t_token!=arg1->t_token)
		return(0);

	if (arg1->t_token==0)
		return(1);

	if (arg1->t_token== -1)
	{
		if (arg2->t_att[0].ai!=arg1->t_att[0].ai)
			return(0);
		else
			return(1);
	}

	a5= &tokens[arg1->t_token];
	for (d7=0; d7<TOKENSIZE; d7++)
	{
		switch(a5->t_type[d7])
		{
		default:
			return(1);
		case EV_INT:
			if (arg1->t_att[d7].ai!=arg2->t_att[d7].ai)
				return(0);
			break;
		case EV_REG:
			if (arg1->t_att[d7].ar!=arg2->t_att[d7].ar)
				return(0);
			break;
		case EV_STR:
			if (strcmp(arg1->t_att[d7].as,arg2->t_att[d7].as)!=0)
				return(0);
			break;
		}
	}
	return(1);
}
