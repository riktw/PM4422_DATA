#include "../../headers.h"

trimstrtbl(arg)
{
	int d7;

	for (d7=arg; d7<nstrent; d7++)
		freemem(stradrs[d7]);
	nstrent=arg;
}
