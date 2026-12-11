#include "../../headers.h"

char *f71e2(cgenflg)
{
	int d7;
	short lfff6[3];
	int d6;
	char *a5,*a3;
	struct tokatt *a4;

	if (cgenflg)
	{
		if (nemlines!=0 && matchp>emlines)
		{
/*
 * Remove the previously matched instructions.
 */
			nemlines -= matchp-emlines;
			for (d7=0,a4=emlines; d7<nemlines; d7++)
				*a4++= *matchp++;
			matchp=emlines;
		}
/*
 * Read a number of new em instructions
 */
		f3b26();
	}
/*
 * Hash 3 tokens together and see if we can match that combination
 * or part of it.
 */
	lfff6[0]=matchp[0].t_token;
	lfff6[1]=(lfff6[0]<<4)^matchp[1].t_token;
	lfff6[2]=(lfff6[1]<<4)^matchp[2].t_token;
	for (d7=2; d7>=0; d7--)
	{
		d6=e7bd4[lfff6[d7]&0xff];
		while (d6!=0)
		{
			a5= &e696c[d6];
			if (*a5==lfff6[d7]>>8)
			{
/*
 * match() checks if we really matched the token combination or
 * that the pattern match was caused by a hash collision.
 * (There are additional conditions except the token values.)
 */
				a3=match(a5+3,d7+1);
				if (a3!=0)
					return(a3);
			}
			d6=a5[1]|(a5[2]<<8);
		}
	}
	return(0);
}
