#include "../../headers.h"
#include <stdio.h>

extern FILE *ostream;

prtoken(arg)
struct tokatt *arg;
{
#define	tp	a4

	struct token *tp;
	char *a5;
	int d7;

	tp= &tokens[arg->t_token];
	if (tp->t_format== -1)
		assert("tdp->t_format != -1");
	a5=codestrings[tp->t_format];
	while ((d7= *a5++)!='\0')
	{
		if (d7>=0x20 && d7<=0x7e)
		{
			fputc(d7,ostream);
			continue;
		}
		if (d7<=0 || d7>TOKENSIZE)
			assert("c>0 && c<=TOKENSIZE");
		switch(tp->t_type[d7-1])
		{
		default:
			assert("FALSE");
		case EV_INT:
			fprintf(ostream,"%ld",arg->t_att[d7-1].ai);
			break;
		case EV_STR:
			fprintf(ostream,"%s",arg->t_att[d7-1].as);
			break;
		case EV_REG:
			fprintf(ostream,"%s",codestrings[rstructs[arg->t_att[d7-1].ar].regnamidx]);
			break;
		}
	}
}
