#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

closeout()
{
	if (debug)
		fflush(stderr);
	else
		fclose(ostream);
}
