#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

f50ec(arg)
{
	char *a5;

	arg=emgetchknum(arg);
	switch(arg)
	{
	case 0xf4:
	case 0xf9:
			a5=e9d44;
			*a5++='_';
			sprintf(a5,"%.*s",e9f44,e9c44);
			break;
	case 0xf2:
	case 0xf3:
			sprintf(e9d44,"_%d",e9c40);
			break;
	case 0xf0:
	case 0xf1:
	case 0xf5:
	case 0xf6:
	case 0xf7:
	case 0xf8:
			break;
	}
	return(arg);
}
