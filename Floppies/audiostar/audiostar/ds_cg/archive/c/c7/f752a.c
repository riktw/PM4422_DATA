#include "../../headers.h"

f752a()
{
	struct rstruct *a5;
	int d7;

	for (a5=rstructs; a5<rstructs+17; a5++)
	{
		a5->r_contents.t_token=0;
		for (d7=0; d7<3; d7++)
			a5->r_contents.t_att[d7].ai=0;
	}
}
