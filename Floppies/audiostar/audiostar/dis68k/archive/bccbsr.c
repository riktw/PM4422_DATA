#include "globdef.h"

static char size[][3]={".l",".s"};

bccbsr(opcnib2)
{
	int displ,dsp8flg;

	displ=signx(getinstrbits(8),8);
	if (displ==0)
	{
		dsp8flg=0;
		displ=signx(getinstrbits(16),16);
	}
	else
		dsp8flg=1;

	switch(opcnib2)
	{
	case 0:
		printf("%s%s\t0x%08x",mnems.bra,size[dsp8flg],reladdr(displ));
		break;
	case 1:
		printf("%s%s\t0x%08x",mnems.bsr,size[dsp8flg],reladdr(displ));
		break;
	default:
		printf("%s%s\t0x%08x",mnems.bcc[opcnib2],size[dsp8flg],reladdr(displ));
	}
}
