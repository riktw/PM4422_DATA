#include <stdio.h>
#include "../../headers.h"

extern FILE *ostream;
extern FILE *freopen();

openout(arg)
char *arg;
{
	if (debug)
	{
		ostream=stderr;
		if (isatty(2)==0)
			setbuf(stderr,outbuf);
	}
	else if (arg==0)
		ostream=stdout;
	else if ((ostream=freopen(arg,"w",stdout))==0)
		error("Can't create %s",arg);
}
