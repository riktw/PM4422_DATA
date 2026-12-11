#include <stdio.h>

struct csb
{
	char *deflt;
	int nentries;
	struct
	{
		int	cval;
		char	*caddr;
	} cva[1];
};

char *csb4(descr,index)
register struct csb *descr;
{
	int n;
	char *addr;

	fprintf(stderr,"switch(0x%x)\n",index);
	for (n=0; n<descr->nentries; n++)
		if (descr->cva[n].cval==index)
		{
			if ((addr=descr->cva[n].caddr)==0)
				fprintf(stderr,"case address == 0\n");
			return(addr);
		}
	fprintf(stderr,"no case match\n");
	if ((addr=descr->deflt)==0)
		fprintf(stderr,"default address == 0\n");
	return(addr);
}
