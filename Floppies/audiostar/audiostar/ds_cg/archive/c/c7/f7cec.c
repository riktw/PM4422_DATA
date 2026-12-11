#include "../../headers.h"

int stradrcmp();
/*
 * Removes unused strings from the table and frees the memory
 * they occupied.
 */

strtblcompact()
{
#define	tp		a3
#define	needstr		lfdf0

	int d7;
	char **a5,**a4;
	struct token *lfff0;
	struct rstruct *lffec;
	struct tokatt *tp,*a2;
	char needstr[500];

	if (nstrent<200)
		return;
	qsort(stradrs,nstrent,4,stradrcmp);	/* string table sort	*/
	for (d7=0; d7<nstrent; d7++)
		needstr[d7]=0;
	for (a2=emlines; a2<&emlines[nemlines]; a2++)
		fndstradr(a2->t_att[1].as,needstr);
	for (tp=stack; tp<&stack[stackheight]; tp++)
	{
		if (tp->t_token==-1)
			continue;
		lfff0= &tokens[tp->t_token];
		for (d7=0; d7<3; d7++)
			if (lfff0->t_type[d7]==EV_STR)
				fndstradr(tp->t_att[d7].as,needstr);
	}
	for (lffec=rstructs; lffec<rstructs+17; lffec++)
	{
		tp= &lffec->r_contents;
		if (tp->t_token== -1)
			assert("tp->t_token != -1");
		lfff0= &tokens[tp->t_token];
		for (d7=0; d7<3; d7++)
			if (lfff0->t_type[d7]==EV_STR)
				fndstradr(tp->t_att[d7].as,needstr);
	}
	for (d7=0; d7<nstrent; d7++)
		if (needstr[d7]==0)
		{
			freemem(stradrs[d7]);
			stradrs[d7]=0;
		}
	for (a4=stradrs,a5=stradrs; a5<&stradrs[nstrent]; a5++)
		if (*a5!=0)
			*a4++= *a5;
	nstrent=a4-stradrs;
}
