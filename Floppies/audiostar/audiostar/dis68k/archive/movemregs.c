#include "globdef.h"

movemregs(reglist,mode)
{
	int reg,notfirst;

	notfirst=0;
	for (reg=0; reg<16; reg++)
	{
		if ((reglist&1)==1)
		{
			if (notfirst)
				printf("/");
			if (reg<8)
			{
				if (mode==4)
					printf("%s",regs.a[7-reg]);
				else
					printf("%s",regs.d[reg]);
			}
			else if (mode==4)
				printf("%s",regs.d[15-reg]);
			else
				printf("%s",regs.a[reg-8]);
			notfirst=1;
		}
		reglist>>=1;
	}
}
