#include "../../headers.h"

char *nwstrcat(arg1,arg2)
char *arg1,*arg2;
{
	char *a5;

	if (arg1==0)
		return(arg2);
	if (arg2==0)
		return(arg1);
	a5=newstrent(strlen(arg1)+strlen(arg2));
	strcpy(a5,arg1);
	strcat(a5,arg2);
	return(a5);
}
