#include "../../headers.h"

incrtcount(arg)
{
	struct rstruct *a5;

	a5= &rstructs[arg];
	a5->r_tcount++;
}
