#include "globdef.h"

miscel(bit6_11)
{
	int effaddr,size,sz,mode,reglist,reg1;

	size=bit6_11&3;
	reg1=bit6_11>>3;
	sz=bit6_11&1;
	effaddr=getinstrbits(6);
	mode=effaddr>>3;
	switch(bit6_11)
	{
	case 0:
	case 1:
	case 2:
		printf("%s%s\t",mnems.negx,sizestr[size]);
		do_eff(4,effaddr,size);
		break;
	case 3:
		printf("%s\t%s,",mnems.move,regs.sr);
		do_eff(4,effaddr,1);
		break;
	case 8:
	case 9:
	case 10:
		printf("%s%s\t",mnems.clr,sizestr[size]);
		do_eff(4,effaddr,size);
		break;
	case 11:
/*		if (e46ee8==29)
		{
			printf("%s %or","move",1);
			do_eff(4,effaddr,1);
		}
		else	*/
			error("illegal instruction");
		break;
	case 16:
	case 17:
	case 18:
		printf("%s%s\t",mnems.neg,sizestr[size]);
		do_eff(4,effaddr,size);
		break;
	case 19:
		printf("%s\t",mnems.move);
		do_eff(2,effaddr,1);
		printf(",%s",regs.ccr);
		break;
	case 24:
	case 25:
	case 26:
		printf("%s%s\t",mnems.not,sizestr[size]);
		do_eff(4,effaddr,size);
		break;
	case 27:
		printf("%s\t",mnems.move);
		do_eff(2,effaddr,1);
		printf(",%s",regs.sr);
		break;
	case 6:
	case 14:
	case 22:
	case 30:
	case 38:
	case 46:
	case 54:
	case 62:
		printf("%s\t",mnems.chk);
		do_eff(2,effaddr,1);
		printf(",%s",regs.d[reg1]);
		break;
	case 7:
	case 15:
	case 23:
	case 31:
	case 39:
	case 47:
	case 55:
	case 63:
		printf("%s\t",mnems.lea);
		do_eff(5,effaddr,size);
		printf(",%s",regs.a[reg1]);
		break;
	case 32:
		printf("%s\t",mnems.nbcd);
		do_eff(4,effaddr,size);
		break;
	case 33:
		if (mode==0)
			printf("%s\t%s",mnems.swap,regs.d[effaddr&7]);
		else
		{
			printf("%s\t",mnems.pea);
			do_eff(5,effaddr,size);
		}
		break;
	case 34:
	case 35:
		if (mode==0)
			printf("%s%s\t%s",mnems.ext,szstr[sz],regs.d[effaddr&7]);
		else
		{
			reglist=getinstrbits(16);
			printf("%s%s\t",mnems.movem,szstr[sz]);
			movemregs(reglist,mode);
			printf("%s",",");
			do_eff(6,effaddr,sz);
		}
		break;
	case 40:
	case 41:
	case 42:
		printf("%s%s\t",mnems.tst,sizestr[size]);
		do_eff(4,effaddr,size);
		break;
	case 43:
		printf("%s\t",mnems.tas);
		do_eff(4,effaddr,size);
		break;
	case 50:
	case 51:
		reglist=getinstrbits(16);
		printf("%s%s\t",mnems.movem,szstr[sz]);
		do_eff(7,effaddr,sz+1);
		printf("%s",",");
		movemregs(reglist,mode);
		break;
	case 57:
		do_misc(effaddr);
		break;
	case 58:
		printf("%s\t",mnems.jsr);
		do_eff(5,effaddr,size);
		break;
	case 59:
		printf("%s\t",mnems.jmp);
		do_eff(5,effaddr,size);
		break;
	default:
	case 4:
	case 5:
	case 12:
	case 13:
	case 20:
	case 21:
	case 28:
	case 29:
	case 36:
	case 37:
	case 44:
	case 45:
	case 48:
	case 49:
	case 52:
	case 53:
	case 56:
	case 60:
	case 61:
		error("miscel_failure");
		break;
	}
}
