#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

prfstring(arg)
char *arg;
{
#define	regno		d5
#define	fldno		d6
#define	tp		a4
#define	dummy		lffe8

	int d7,fldno,regno,d4,d3,dummy;
	struct tokatt *tp;

	textsegm();
	while ((d7= *arg++)!=0)
	{
		switch(d7)
		{
		default:
			fputc(d7,ostream);
			break;
		case 1:
			d4= *arg++;
			tp= &stack[stackheight-d4];
			if (tp->t_token== -1)
				fprintf(ostream,"%s",codestrings[rstructs[tp->t_att[0].ar].regnamidx]);
			else
/*
 * Interpret and print format string indexed by tokens[tp->token].t_format.
 */
				prtoken(tp);
			break;
		case 2:
			d4= *arg++;
			fldno= *arg++;
			tp= &stack[stackheight-d4];
			if (tp->t_token== -1)
				assert("tp->t_token != -1");
			switch(tokens[tp->t_token].t_type[fldno-1])
			{
			default:
				assert("FALSE");
			case EV_INT:
				fprintf(ostream,"%ld",tp->t_att[fldno-1].ai);
				break;
			case EV_STR:
				fprintf(ostream,"%s",tp->t_att[fldno-1].as);
				break;
			case EV_REG:
				if (tp->t_att[fldno-1].ar<=0 || tp->t_att[fldno-1].ar>=17)
					assert("tp->t_att[fldno-1].ar>0 && tp->t_att[fldno-1].ar<NREGS");
				fprintf(ostream,"%s",codestrings[rstructs[tp->t_att[fldno-1].ar].regnamidx]);
				break;
			}
		case 3:
			d3= *arg++;
			fprintf(ostream,"%ld",ematts[d3-1].e_att.ai);
			break;
		case 4:
			d3= *arg++;
			fprintf(ostream,"%s",ematts[d3-1].e_att.as);
			break;
		case 5:
			regno= *arg++;
			dummy= *arg++;
			if (regno<=0 || regno>nallreg)
				assert("regno>=1 && regno<=nallreg");
			regno=allocregs[regno-1];
			fprintf(ostream,"%s",codestrings[rstructs[regno].regnamidx]);
			break;
		}
	}
}
