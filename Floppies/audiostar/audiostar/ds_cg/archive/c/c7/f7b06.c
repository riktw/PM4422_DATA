#include "../../headers.h"


offtoreg(offset)
{
	struct regplelem *a5;

	for (a5=regphead; a5!=0; a5=a5->next)
		if (offset==a5->offset)
			return(a5->regidx);
	return(-1);
}
