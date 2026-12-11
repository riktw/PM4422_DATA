#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;

outnwline()
{
	fputc('\n',ostream);
}
