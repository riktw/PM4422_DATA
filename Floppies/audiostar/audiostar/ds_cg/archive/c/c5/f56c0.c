#include "../../headers.h"

gendata(datsiz,datval)
{
	while (part_size%datsiz!=0)
		part_size++;
	if (part_size==4)
		pdatpart();
	switch(datsiz)
	{
	case 1:
		datval&=0xff;
		datval<<=((3-part_size)<<3);
		part_data|=datval;
		break;
	case 2:
		datval&=0xffff;
		if (part_size!=0 && part_size!=2)
			assert("part_size == 0 || part_size == 2");
		if (part_size==0)
			datval<<=16;
		part_data|=datval;
		break;
	case 4:
		part_data=datval;
		break;
	default:
		assert("0");
		break;
	}
	part_size+=datsiz;
}
