#include "../../headers.h"

/*
 * Retrieve label name from label number (symbolic debugging).
 */
char *getlabel(labno)
short labno;
{
	struct struct12b *a5;

	for (a5=labhead; a5!=0; a5=a5->next)
		if (a5->number==labno)
			return(a5->name);
	return(0);
}
