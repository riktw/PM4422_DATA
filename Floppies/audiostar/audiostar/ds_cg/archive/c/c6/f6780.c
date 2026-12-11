#include "../../headers.h"

stofilnam(arg)
char *arg;
{
	struct strnlelem *a5;

	a5=(struct strnlelem *)getmem(sizeof(struct strnlelem));
	a5->next=fnrhead;
	a5->name=getmem(strlen(arg)+1);
	strcpy(a5->name,arg);
	a5->number= ++e1c8c;
	fnrhead=a5;
	return(a5->number);
}
