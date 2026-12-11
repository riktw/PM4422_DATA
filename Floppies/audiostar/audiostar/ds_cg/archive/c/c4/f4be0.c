#include <stdio.h>
#include "../../headers.h"

extern FILE *istream;

getemnum2()
{
	int d6,d7;

	d6=getc(istream);
	d7=getc(istream);
	if (d7>=128)
		d7-=256;
	return(d6|(d7<<8));
}
