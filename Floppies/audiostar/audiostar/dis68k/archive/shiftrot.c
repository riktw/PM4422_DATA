#include "globdef.h"

char **srmp[][2]=
{
	&mnems.asr,&mnems.asl,&mnems.lsr,&mnems.lsl,
	&mnems.roxr,&mnems.roxl,&mnems.ror,&mnems.rol
};

shiftrot()
{
	int bit9_11,size,effaddr,rl,typ_ir,ir,reg,type;

	bit9_11=getinstrbits(3);
	rl=getinstrbits(1);
	size=getinstrbits(2);
	effaddr=getinstrbits(6);

	if (size==3)	/* memory shift	*/
	{
		switch(bit9_11)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			printf("%s\t#1,",*(srmp[bit9_11][rl]));
			do_eff(3,effaddr,size);
			break;
		default:
			error("switch failure");
			break;
		}
	}
	else	/* data register shift	*/
	{
		typ_ir=effaddr>>3;
		reg=effaddr&7;
		ir=typ_ir>>2;
		type=typ_ir&3;
		if (ir==0)
		{
			if (bit9_11==0)
				bit9_11=8;
			printf("%s%s\t#%d,%s",*(srmp[type][rl]),sizestr[size],bit9_11,regs.d[reg]);
		}
		else
			printf("%s%s\t%s,%s",*(srmp[type][rl]),sizestr[size],regs.d[bit9_11],regs.d[reg]);
	}
}
