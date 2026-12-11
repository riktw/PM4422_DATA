#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

f52cc(arg1,arg2,arg3)
{
	int d7;
	if (arg1%4 != 0)
		faterr("bad BSS size");
	if (arg3==0 || (arg2==0xf5 && e9c3c==0))
	{
		switchsegm(3);
		fprintf(ostream,"%s:.space\t%d",labstr,arg1);
		labstr[0]=0;
	}
	else
	{
		switchsegm(1);
		f559a();
		while (arg1>0)
			arg1 -= (d7=f5392(arg2));
		if (d7%4 != 0)
			faterr("bad BSS initializer");
	}
}
