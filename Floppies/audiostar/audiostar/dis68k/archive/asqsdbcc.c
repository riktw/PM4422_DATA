#include "globdef.h"

asqsdbcc(opcnib2)
{
	int effaddr,data,size,subqflg;
	char *s;

	subqflg=opcnib2&1;
	size=getinstrbits(2);
	effaddr=getinstrbits(6);
	if (size!=3)	/* addq or subq	*/
	{
		if (subqflg)
			s=mnems.subq;
		else
			s=mnems.addq;
		data=opcnib2>>1;
		if (data==0)
			data=8;
		printf("%s%s\t#%d,",s,sizestr[size],data);
		do_eff(1,effaddr,size);
	}
	else	/* scc or dbcc	*/
	{
		if ((effaddr>>3)==1)	/* dbcc	*/
			printf("%s\td%1d,0x%08x",mnems.dbcc[opcnib2],regs.d[effaddr&7],reladdr(signx(getinstrbits(16),16)));
		else	/* scc	*/
		{
			printf("%s\t",mnems.scc[opcnib2]);
			eff_addr(effaddr);
		}
	}
}
