#include "../../headers.h"

copy(arg1,arg2,arg3)
register short *arg1,*arg2;
{
	if (arg3<=0)
		return;
	if (arg3&1)
		assert("sizeof(short)==2 && (nbytes&1)==0");
	arg3>>=1;
	do
	{
		*arg2++ = *arg1++;
	} while (--arg3!=0);
}
