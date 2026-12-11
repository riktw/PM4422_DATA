#include "../../headers.h"

/*
 * Store label name and number in label list (symbolic debugging)
 */
stolabel(labname,labnum)
char *labname;
short labnum;
{
	struct struct12b *a5;

	a5=(struct struct12b *)getmem(sizeof(struct struct12b));
	a5->next=labhead;
	a5->name=getmem(strlen(labname)+1);
	strcpy(a5->name,labname);
	a5->number=labnum;
	labhead=a5;
}
