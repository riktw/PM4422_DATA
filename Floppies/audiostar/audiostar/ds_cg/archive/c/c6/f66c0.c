#include "../../headers.h"

savrompars(label,paramp)
char *label;
int *paramp;
{
	struct romplelem *a5;
	int d7;

	a5=(struct romplelem *)getmem(sizeof(struct romplelem));
	a5->next=romphead;
	a5->label=getmem(strlen(label)+1);
	strcpy(a5->label,label);
	for (d7=0; d7<=3; d7++)
		a5->params[d7]=paramp[d7];
	romphead=a5;
}
