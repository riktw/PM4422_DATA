#include "../../headers.h"

/*
 * convert long to string
 */

char *longtostr(arg)
{
	char l25[25];

	if (arg>= -20 && arg<=20 && (arg&1)==0)
	{
/*
 * for small even numbers we have a permanent string to reduce
 * overhead.
 */
		if (e9a84[(arg>>1)*15+150]==0)
			sprintf(&e9a84[(arg>>1)*15+150],"%ld",arg);
		return(&e9a84[(arg>>1)*15+150]);
	}
	else
	{
		sprintf(l25,"%ld",arg);
		return(newstring(l25));
	}
}
