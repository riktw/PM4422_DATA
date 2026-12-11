#include "../../headers.h"

char *newstring(arg)
{
	char *a5;

	a5=newstrent(strlen(arg));
	strcpy(a5,arg);
	return(a5);
}
