#include "globdef.h"

sub()
{
	int opm01,opmode,reg1,effaddr,opm2,size,reg2;

	reg1=getinstrbits(3);
	opmode=getinstrbits(3);
	effaddr=getinstrbits(6);
	opm2=opmode>>2;
	opm01=opmode&3;
	size=effaddr>>3;
	reg2=effaddr&7;

	if (opmode==3 || opmode==7)
	{
		printf("%s%s\t",mnems.suba,sizestr[opm2+1]);
		do_eff(0,effaddr,opm2+1);
		printf(",%s",regs.a[reg1]);
	}
	else if (opm2==1 && size<2)
	{
		if (size==0)
			printf("%s%s\t%s,%s",mnems.subx,sizestr[opm01],regs.d[reg2],regs.d[reg1]);
		else
			printf("%s%s\t-(%s),-(%s)",mnems.subx,sizestr[opm01],regs.a[reg2],regs.a[reg1]);
	}
	else if (opmode>3)
	{
		printf("%s%s\t%s,",mnems.sub,sizestr[opm01],regs.d[reg1]);
		do_eff(3,effaddr,opm01);
	}
	else
	{
		printf("%s%s\t",mnems.sub,sizestr[opm01]);
		do_eff(0,effaddr,opm01);
		printf(",%s",regs.d[reg1]);
	}
}
