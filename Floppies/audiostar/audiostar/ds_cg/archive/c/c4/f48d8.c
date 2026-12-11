#include "../../headers.h"

emgetchknum(arg)
{
	int d7,d6;

	d7=getemnum();
	d6=d7;
	if (d7== -1)
		faterr("unexpected EOF");
	d7-=0xf0;
	d7=1<<d7;
	if ((d7 & arg)==0)
		error("bad argument type %d",d6);
	return(d6);
}
