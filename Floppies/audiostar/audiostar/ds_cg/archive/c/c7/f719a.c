#include "../../headers.h"

emetype(arg)
{
	switch(e2214[arg-1]&0xf)
	{
	case 1:
	case 3:
	case 4:
	case 5:
	case 7:
	case 8:
	case 9:
	case 10:
	case 13:
			return(EV_INT);
	default:
			return(EV_STR);
	}
}
