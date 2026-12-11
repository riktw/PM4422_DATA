#include "../../headers.h"

/*#define	nstrent		e1e74
#define	stradrs		ea2e4

extern int nstrent;
extern char *stradrs[];
*/
/*
 * Searches the ordered string table for the address in arg1.
 * If found (at entry n), it sets element n of the array pointed
 * to by arg2 to 1.
 */
fndstradr(arg1,arg2)
char *arg1,*arg2;
{
	int d7,d6,d5;

	d7=0;
	d5=nstrent-1;
	while (d7<d5)
	{
		d6=(d5+d7)>>1;
		if (stradrs[d6]==arg1)
		{
			arg2[d6]=1;
			return;
		}
		if (arg1<stradrs[d6])
			d5=d6-1;
		else
			d7=d6+1;
	}
	if (d5==d7 && stradrs[d7]==arg1)
		arg2[d7]=1;
}
