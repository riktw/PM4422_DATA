#include "globdef.h"

imm_eff(size,effaddr)
{
	if (effaddr==0x3c && size<2)	/* status reg addressing	*/
	{
		if (size==0)
			printf(regs.ccr);
		else
			printf(regs.sr);
	}
	else
		do_eff(4,effaddr,size);
}
