#include "../../headers.h"

struct strnlelem *rstofilnam(arg)
char *arg;
{
	struct strnlelem *a5;

	for (a5=fnrhead; a5!=0; a5=a5->next)
	{
		if (strcmp(a5->name,arg)!=0)
			continue;
		if (a5->number!=fnrnum)
		{
			fnrnum=a5->number;
			symb_fnr(a5->number);
		}
		return(a5);
	}
	return(0);
}
