#include "../../headers.h"

f831e(arg1,token)
struct tokatt *token;
{
#define	inp	a4
#define	tp	a3
#define	result	lffe4

	int d7,d6;
	struct in *inp;
	struct tokatt *tp;
	struct leaf result;

	if (arg1==0)
	{
		token->t_token=0;
		for (d7=0; d7<TOKENSIZE; d7++)
			token->t_att[d7].ar=0;
	}
	inp= &e622c[arg1];
	switch(inp->i0000)
	{
	default:
		assert("FALSE");
	case 1:
		tp= &stack[stackheight-inp->in_info[0]];
		if (inp->in_info[1]==0)
			*token= *tp;
		else
		{
			token->t_token= -1;
			if (tokens[tp->t_token].t_type[inp->in_info[1]-1]!=EV_REG)
				assert("tokens[tp->t_token].t_type[inp->in_info[1]-1] == EV_REG");
			token->t_att[0].ar=tp->t_att[inp->in_info[1]-1].ar;
		}
		break;
	case 2:
		token->t_token= -1;
		token->t_att[0].ar=inp->in_info[0];
		break;
	case 5:
		result=f2786(&nodes[inp->in_info[0]]);
		d7=offtoreg(result.e_att.ai);
		if (d7<=0)
			assert("i>0");
		token->t_token= -1;
		token->t_att[0].ar=d7;
		break;
	case 3:
		token->t_token= -1;
		d6=allocregs[inp->in_info[0]];
		token->t_att[0].ar=d6;
		break;
	case 4:
		token->t_token=inp->in_info[0];
		for (d7=0; d7<3; d7++)
		{
			if (inp->in_info[d7+1]==0)
			{
				if (tokens[token->t_token].t_type[d7]!=0)
					assert("tokens[token->t_token].t_type[i]==0");
				token->t_att[d7].ar=0;
			}
			else
			{
				result=f2786(&nodes[inp->in_info[d7+1]]);
				if (tokens[token->t_token].t_type[d7]!=result.e_typ)
					assert("tokens[token->t_token].t_type[i]==result.e_typ");
				if (result.e_typ==EV_INT)
					token->t_att[d7].ai=result.e_att.ai;
				else if (result.e_typ==EV_STR)
					token->t_att[d7].as=result.e_att.as;
				else
					token->t_att[d7].ar=result.e_att.ar;
			}
		}
	}
}
