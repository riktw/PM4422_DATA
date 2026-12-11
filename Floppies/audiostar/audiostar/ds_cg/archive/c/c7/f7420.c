#include "../../headers.h"

f7420(arg)
{
	struct rstruct *a5;
	struct token *a4;
	int d7;

	a5= &rstructs[arg];
	a5->r_contents.t_token=0;
	for (d7=0; d7<TOKENSIZE; d7++)
		a5->r_contents.t_att[d7].ai=0;
	for (a5=rstructs; a5<rstructs+NREGS; a5++)
	{
		if (a5->r_contents.t_token== -1 && arg==a5->r_contents.t_att[0].ai)
			f7406(a5-rstructs);
		else
		{
			a4= &tokens[a5->r_contents.t_token];
			for (d7=0; d7<TOKENSIZE; d7++)
				if (a4->t_type[d7]==EV_REG && arg==a5->r_contents.t_att[d7].ai)
					f7406(rstructs-a5);
		}
	}
}
