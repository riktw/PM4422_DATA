#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

f6116()
{
	if (ferror(ostream))
		error("Write error on output");
}
