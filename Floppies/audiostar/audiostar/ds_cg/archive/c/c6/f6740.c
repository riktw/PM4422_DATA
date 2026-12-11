#include "../../headers.h"

struct romplelem *getrompars(label)
char *label;
{
	struct romplelem *a5;

	for (a5=romphead; a5!=0; a5=a5->next)
	{
		if (strcmp(a5->label,label)==0)
			return(a5);
	}
	return(0);
}
