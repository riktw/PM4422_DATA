/* NIET GECONTROLEERD */
#include <stdio.h>
#include "../../headers.h"

extern FILE *istream;

getemnum4()
{
	int d7,d6;

	d7=getc(istream);
	d7|=getc(istream)<<8;
	d7|=getc(istream)*0x10000;
	d6=getc(istream);
	if (d6>=128)
		d6-=256;
	return(d7|d6*0x1000000);
}
