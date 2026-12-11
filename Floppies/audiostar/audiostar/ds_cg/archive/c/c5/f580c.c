#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

f580c()
{
	switch(e9c3c)
	{
	case 4:
		fprintf(ostream,".datf4 %s\n",e9c44);
		break;
	case 8:
		fprintf(ostream,".datf8 %s\n",e9c44);
		break;
	case 16:
		fprintf(ostream,".datf8 %s\n",e9c44);
		break;
	default:
		faterr("bad fcon size");
		break;
	}
}
