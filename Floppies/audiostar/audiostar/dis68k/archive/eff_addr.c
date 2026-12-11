#include "globdef.h"

eff_addr(effaddr,size)
{
	int idxbyte,offset;

	switch(effaddr)
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
		printf("%s",regs.d[effaddr&7]);
		break;
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		printf("%s",regs.a[effaddr&7]);
		break;
	case 16:
	case 17:
	case 18:
	case 19:
	case 20:
	case 21:
	case 22:
	case 23:
		printf("(%s)",regs.a[effaddr&7]);
		break;
	case 24:
	case 25:
	case 26:
	case 27:
	case 28:
	case 29:
	case 30:
	case 31:
		printf("(%s)+",regs.a[effaddr&7]);
		break;
	case 32:
	case 33:
	case 34:
	case 35:
	case 36:
	case 37:
	case 38:
	case 39:
		printf("-(%s)",regs.a[effaddr&7]);
		break;
	case 40:
	case 41:
	case 42:
	case 43:
	case 44:
	case 45:
	case 46:
	case 47:
		printf("%d(%s)",signx(getinstrbits(16),16),regs.a[effaddr&7]);
		break;
	case 48:
	case 49:
	case 50:
	case 51:
	case 52:
	case 53:
	case 54:
	case 55:
		idxbyte=getinstrbits(8);
		offset=signx(getinstrbits(8),8);
		printf("%d(%s,",offset,regs.a[effaddr&7]);
		index(idxbyte);
		printf(")");
		break;
	case 56:
		printf("0x%04x.w",signx(getinstrbits(16),16));
		break;
	case 57:
		printf("0x%08x.l",getinstrbits(32));
		break;
	case 58:
		printf("%d(pc)",signx(getinstrbits(16),16));
		break;
	case 59:
		idxbyte=getinstrbits(8);
		printf("%d(pc,",signx(getinstrbits(8),8));
		index(idxbyte);
		printf(")");
		break;
	case 60:
		printf("#%d",imm_data(size));
		break;
	default:
		error("eff_addr failure");
		break;
	}
}
