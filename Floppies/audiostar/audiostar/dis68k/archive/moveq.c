#include "globdef.h"

moveq(opcnib2)
{
	int reg;

	reg=(opcnib2>>1)&7;
	switch(opcnib2)
	{
	case 0:
	case 2:
	case 4:
	case 6:
	case 8:
	case 10:
	case 12:
	case 14:
			printf("%s\t#%d,%s",mnems.moveq,signx(getinstrbits(8),8),regs.d[reg]);
			break;
	default:
	case 1:
	case 3:
	case 5:
	case 7:
	case 9:
	case 11:
	case 13:
			error("moveq failure");
			break;
	}
}
