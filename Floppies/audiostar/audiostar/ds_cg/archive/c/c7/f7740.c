#include "../../headers.h"

/*
 * Add new element to list of register parameters.
 */
struct regplelem *newregpars(offset,size,type,arg4)
{
	struct regplelem *a5;

	a5=(struct regplelem *)getmem(sizeof(struct regplelem));
	a5->p0000=regphead;
	regphead=a5;
	a5->offset=offset;
	a5->size=size;
	a5->type=type;
	a5->i0010=arg4;
	a5->i0014=0;
	return(a5);
}
