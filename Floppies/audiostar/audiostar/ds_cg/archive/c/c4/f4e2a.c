#include <stdio.h>
#include "../../headers.h"

extern FILE *istream;

emgetstring()
{
	int d7;
	char *a5;

	emgetchknum(TYP_F6|TYP_F5);
	if (e9c3c<0 || e9c3c>0xfe)
		faterr("string/identifier too long");
	d7=e9c3c;
	e9f44=e9c3c;
	a5=e9c44;
	while (--d7>=0)
		*a5++=getc(istream);
	*a5++=0;
}
