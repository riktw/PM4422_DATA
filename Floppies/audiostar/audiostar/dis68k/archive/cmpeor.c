#include "globdef.h"

cmpeor()
{
	int opmode,opm01,effaddr,reg1,opm2,mode,reg2;

	reg1=getinstrbits(3);
	opmode=getinstrbits(3);
	effaddr=getinstrbits(6);
	opm2=opmode>>2;
	opm01=opmode&3;
	mode=effaddr>>3;
	reg2=effaddr&7;

	if (opmode<3)
	{
		printf("%s%s\t",mnems.cmp,sizestr[opm01]);
		do_eff(0,effaddr,opm01);
		printf(",%s",regs.d[reg1]);
	}
	else if (opmode==3 || opmode==7)
	{
		printf("%s%s\t",mnems.cmpa,szstr[opm2]);
		do_eff(0,effaddr,opm2+1);
		printf(",%s",regs.a[reg1]);
	}
	else if (mode==1)
		printf("%s%s\t(%s)+,(%s)+",mnems.cmpm,sizestr[opm01],regs.a[reg2],regs.a[reg1]);
	else
	{
		printf("%s%s\t%s,",mnems.eor,sizestr[opm01],regs.d[reg1]);
		do_eff(4,effaddr,opm01);
	}
}
