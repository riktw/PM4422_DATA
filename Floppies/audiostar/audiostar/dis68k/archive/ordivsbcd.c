#include "globdef.h"

ordivsbcd()
{
	int effaddr,reg,opmode,opm01,rm;

	reg=getinstrbits(3);
	opmode=getinstrbits(3);
	effaddr=getinstrbits(6);

	switch(opmode)
	{
	case 3:
		printf("%s\t",mnems.divu);
		do_eff(2,effaddr,1);
		printf(",%s",regs.d[reg]);
		break;
	case 7:
		printf("%s\t",mnems.divs);
		do_eff(2,effaddr,1);
		printf(",%s",regs.d[reg]);
		break;
	case 0:
	case 1:
	case 2:
	case 4:
	case 5:
	case 6:
		opm01=opmode&3;
		rm=effaddr>>3;
		if (opmode==4 && rm<2)
		{
			if (rm==0)
				printf("%s\t%s,%s",mnems.sbcd,regs.d[effaddr&7],regs.d[reg]);
			else if (rm==1)
				printf("%s\t-(%s),-(%s)",mnems.sbcd,regs.a[effaddr&7],regs.a[reg]);
		}
		else if (opmode<4)
		{
			printf("%s%s\t",mnems.or,sizestr[opm01]);
			do_eff(2,effaddr,opm01);
			printf(",%s",regs.d[reg]);
		}
		else
		{
			printf("%s%s\t%s,",mnems.or,sizestr[opm01],regs.d[reg]);
			do_eff(3,effaddr,opm01);
		}
		break;
	default:
		error("no match");
		break;
	}
}
