#include "globdef.h"

andmuladdexg()
{
	int effaddr,reg1,opm01,mode,opmode;

	reg1=getinstrbits(3);
	opmode=getinstrbits(3);
	effaddr=getinstrbits(6);
	opm01=opmode&3;
	mode=effaddr>>3;

	switch(opmode)
	{
	case 0:
	case 1:
	case 2:
		printf("%s%s\t",mnems.and,sizestr[opm01]);
		do_eff(2,effaddr,opm01);
		printf(",%s",regs.d[reg1]);
		break;
	case 3:
		printf("%s\t",mnems.mulu);
		do_eff(2,effaddr,1);
		printf(",%s",regs.d[reg1]);
		break;
	case 4:
		if (mode==0)
			printf("%s\t%s,%s","abcd",regs.d[effaddr&7],regs.d[reg1]);
		else if (mode==1)
			printf("%s\t-(%s),-(%s)",mnems.abcd,regs.a[effaddr&7],regs.a[reg1]);
		else
		{
			printf("%s%s\t%s,",mnems.and,sizestr[opm01],regs.d[reg1]);
			do_eff(3,effaddr,opm01);
		}
		break;
	case 5:
		if (mode==0)
			printf("%s\t%s,%s",mnems.exg,regs.d[reg1],regs.d[effaddr&7]);
		else if (mode==1)
			printf("%s\t%s,%s",mnems.exg,regs.a[effaddr&7],regs.a[reg1]);
		else
		{
			printf("%s%s\t%s,",mnems.and,sizestr[opm01],regs.d[reg1]);
			do_eff(3,effaddr,opm01);
		}
		break;
	case 6:
		if (mode==1)
			printf("%s\t%s,%s",mnems.exg,regs.d[reg1],regs.d[effaddr&7]);
		else
		{
			printf("%s%s\t%s",mnems.and,sizestr[opm01],regs.d[reg1]);
			do_eff(3,effaddr,opm01);
		}
		break;
	case 7:
		printf("%s\t",mnems.muls);
		do_eff(2,effaddr,1);
		printf(",%s",regs.d[reg1]);
		break;
	default:
		error("no match");
		break;
	}
}
