#include "../../headers.h"

f85ea(instno,token,tp,att)
struct tokatt *token,*tp;
{
	int d7,d6;
	struct in *inp;
	struct leaf result;

	if (instno==0)
		assert("instno!=0");
	inp= &e622c[instno];
	switch(inp->i0000)
	{
	default:
		assert("FALSE");
	case 1:
		if (inp->in_info[0]!=1)
			assert("inp->in_info[0] == 1");
		if (inp->in_info[1]==0)
			*token= *tp;
		else
		{
			token->t_token= -1;
			if (tokens[tp->t_token].t_type[inp->in_info[1]-1]!=EV_REG)
				assert("tokens[tp->t_token].t_type[inp->in_info[1]-1] == EV_REG");
			token->t_att[0].ar=tp->t_att[inp->in_info[1]-1].ar;
		}
		return;
	case 2:
		token->t_token= -1;
		token->t_att[0].ar=inp->in_info[0];
		return;
	case 3:
		token->t_token= -1;
		if (inp->in_info[0]!=0)
			assert("inp->in_info[0]==0");
		token->t_att[0].ar=att;
		return;
	case 4:
		d6=stackheight;
		stackheight=tp-stack+1;
		token->t_token=inp->in_info[0];
		for (d7=0; d7<3; d7++)
		{
			if (inp->in_info[d7+1]==0)
			{
				if (tokens[token->t_token].t_type[d7]!=0)
					assert("tokens[token->t_token].t_type[i]==0");
				token->t_att[d7].ar=0;
				continue;
			}
			result=f2786(&nodes[inp->in_info[d7+1]]);
			if (tokens[token->t_token].t_type[d7]!=result.e_typ)
				assert("tokens[token->t_token].t_type[i]==result.e_typ");
			if (result.e_typ==EV_INT)
				token->t_att[d7].ai=result.e_att.ai;
			else if (result.e_typ==EV_STR)
				token->t_att[d7].as=result.e_att.as;
			else	/* EV_REG	*/
				token->t_att[d7].ar=result.e_att.ar;
		}
		stackheight=d6;
	}
}
