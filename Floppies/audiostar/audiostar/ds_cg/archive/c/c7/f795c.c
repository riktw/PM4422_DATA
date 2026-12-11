#include "../../headers.h"
#include <ack/sd_class.h>

prsymballregs()
{
	int regtype,reg,regidx;

	for (regtype=0; regtype<=NREGTYPES-1; regtype++)
		for (reg=0; reg<typenregs[regtype]; reg++)
		{
			regidx=typeregidxp[regtype][reg];
			prsymbreg(codestrings[rstructs[regidx].regnamidx],rstructs[regidx].size,sdc_reg,regidx);
		}
}
