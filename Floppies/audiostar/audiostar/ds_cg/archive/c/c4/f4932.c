#include <stdio.h>
#include "../../headers.h"
#include "../../emcode.h"

extern FILE *istream;

newemopcode()
{
	int d7;

	d7=getc(istream);			/* get next opcode	*/

	if (d7<EM_PSEUDO && d7>0)		/* non-pseudo's		*/
	{
		emopcode=d7;
		return(1);
	}

	if (d7<0xb4 && d7>=EM_PSEUDO)		/* pseudo's		*/
	{
		emopcode=d7;
		return(EM_PSEUDO);
	}

	if (d7<EM_LABEL12 && d7>=EM_LABEL12)	/* label 0 - label 59	*/
	{
		e9c3c=d7-EM_LABEL12;
		return(EM_LABEL2);
	}

	return(f4a8a(d7));		/* multiple-byte instructions	*/
}
