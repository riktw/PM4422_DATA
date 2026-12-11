#include "globdef.h"

index(idxbyte)
{
	switch(idxbyte)
	{
	case 0:
	case 16:
	case 32:
	case 48:
	case 64:
	case 80:
	case 96:
	case 112:
		printf("%s.w",regs.d[(idxbyte>>4)&7]);
		break;
	case 8:
	case 24:
	case 40:
	case 56:
	case 72:
	case 88:
	case 104:
	case 120:
		printf("%s.l",regs.d[(idxbyte>>4)&7]);
		break;
	case 128:
	case 144:
	case 160:
	case 176:
	case 192:
	case 208:
	case 224:
	case 240:
		printf("%s.w",regs.a[(idxbyte>>4)&7]);
		break;
	case 136:
	case 152:
	case 168:
	case 184:
	case 200:
	case 216:
	case 232:
	case 248:
		printf("%s.l",regs.a[(idxbyte>>4)&7]);
		break;
	default:
		error("index failure");
		break;
	}
}
