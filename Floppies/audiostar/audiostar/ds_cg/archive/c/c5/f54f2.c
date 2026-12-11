#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

switchsegm(segment)
{
	if (segment!=cursegm)
	{
		pdatpart();
		cursegm=segment;
		if (segment>=0)
			fprintf(ostream,"%s\n",segnames[segment]);
	}
}
