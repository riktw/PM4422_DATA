#include "../../headers.h"

setflttype(arg)
char *arg;
{
	switch(atoi(arg))
	{
	case 0:
			floattype=0;
			break;
	case 1:
			faterr("no hardware floating point supported");
			break;
	case 2:
			floattype=2;
			break;
	default:
			faterr("illegal floating point type");
			break;
	}
}
