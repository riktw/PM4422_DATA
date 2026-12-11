#include <stdio.h>

struct csa
{
	char *deflt;
	int locase,ncase;
	char *caddr[1];
};

char *csa4(descr,index)
register struct csa *descr;
{
	char *addr;

	fprintf(stderr,"switch(0x%x)\n",index);
	index-=descr->locase;
	if (index<0 || index>descr->ncase)
	{
		if ((addr=descr->deflt)==0)
			fprintf(stderr,"no case for arg\n");
	}
	else if ((addr=descr->caddr[index])==0)
		fprintf(stderr,"case address == 0\n");
	return(addr);
}
