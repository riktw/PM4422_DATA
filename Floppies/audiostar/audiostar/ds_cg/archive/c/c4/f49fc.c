#include <stdio.h>
#include "../../headers.h"

extern int e9c3c;
extern FILE *istream;

getemnum()
{
	int d7;

	d7=getc(istream);
	if (d7<0xf0 && d7>=0)
	{
		e9c3c=d7-0xf0/2;	/* convert 1-byte number to int	*/
		return(0xf5);
	}
	else
		return(f4a8a(d7));
}
