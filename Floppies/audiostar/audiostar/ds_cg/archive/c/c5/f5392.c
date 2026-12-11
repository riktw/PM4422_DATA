#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

f5392(arg)
{
	int d7;

	f4ee4(arg);

	switch(arg)
	{
	case 0xf0:
	case 0xf1:
	case 0xf9:
		pdatpart();
		fprintf(ostream,".data4\t%s\n",e9d44);
		return(4);
	case 0xf2:
	case 0xf3:
	case 0xf4:
	case 0xf8:
		pdatpart();
		fprintf(ostream,".data4\t%s\n",e9d44);
		return(4);
	case 0xf5:
		gendata(4,e9c3c);
		return(4);
	case 0xfa:
		for (d7=0; d7<e9f44; d7++)
			gendata(1,e9c44[d7]);
		return(e9f44);
	case 0xfb:
	case 0xfc:
		if (e9c3c>4)
		{
			pdatpart();
			f57cc(e9c3c);
		}
		else
			gendata(e9c3c,atol(e9c44));
		return(e9c3c);
	case 0xfd:
		pdatpart();
		f580c();
		return(e9c3c);
	}
	assert("FALSE");
}
