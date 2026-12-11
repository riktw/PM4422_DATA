#include "../../headers.h"

f89c0(ruleidx)
{
	int d7,d6,d5,d4,d3,size2,size;
	char *a5;
	struct tokatt *a4;

	d6=0;
	a5= &rules[ruleidx];

	switch(*a5&0x1f)
	{
	default:
		if (stackheight==0)
			return(0);
		else
			return(100);
	case 1:
		break;
	case 3:
		d6++;
	case 2:
		d6++;
		break;
	}
	d5= (*a5++ >> 5) & 0x7;
	if (d5>stackheight)
	{
		if (d6!=0)
			return(0x7fff);
		d5=stackheight;
	}
	else if (d5!=stackheight && d6==2)
		return(0x7fff);

	d3=0;
	for (a4= &stack[stackheight-1],d7=0; d5>d7; d7++,a4--)
	{
		d4= *a5++;
		if (d4>=128)
			d4=((d4-128)<<8)|*a5++;
		if (f8218(a4,&e5f20[d4],0)==0)
		{
			if (d6!=0)
				return(0x7fff);
			size2=getsize2(d4);
			size=getsize(a4);
			if (size<size2)
				return(100);
			if (size>size2)
				return(99-d7);
		}
		else
			d3++;
	}
	if (d3==d5)
	{
		if (d6!=0)
			return(0);
		return(10-d3);
	}
	return(20-d3);
}
