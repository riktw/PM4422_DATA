#include "globdef.h"

static int movesz[]={0,0,2,1};

move(opcnib1)
{
	int size,dst,dstmode,dstreg,src;

	size=movesz[opcnib1];
	dst=getinstrbits(6);
	src=getinstrbits(6);
	dstmode=dst&7;
	dstreg=dst>>3;
	dst=dstreg+(dstmode<<3);
	if (dstmode==1 && opcnib1>1)
	{
		printf("%s%s\t",mnems.movea,sizestr[size]);
		do_eff(0,src,size);
		printf(",%s",regs.a[dstreg]);
	}
	else
	{
		printf("%s%s\t",mnems.move,sizestr[size]);
		do_eff(0,src,size);
		printf(",");
		do_eff(4,dst,size);
	}
}
