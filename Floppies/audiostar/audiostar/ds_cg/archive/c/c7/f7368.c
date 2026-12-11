#include "../../headers.h"

chgreftcount(arg1,arg2,arg3)
{
	struct rstruct *a5;

	a5= &rstructs[arg1];
	a5->r_refcount+=arg2;
	if (arg3)
		a5->r_tcount+=arg2;
	if (a5->r_refcount<0)
		assert("rp->r_refcount >= 0");
}
