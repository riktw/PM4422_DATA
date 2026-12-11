#include "../../headers.h"

costfunc(arg1,arg2)
{
	struct leaf result1,result2;

	result1=f2786(&nodes[arg1]);
	result2=f2786(&nodes[arg2]);
	if (result1.e_typ!=EV_INT || result2.e_typ!=EV_INT)
		assert("result1.e_typ == EV_INT && result2.e_typ == EV_INT");
	return((result1.e_att.ai*e82bc)/e82c0 + (result2.e_att.ai*e82c4)/e82c8);
}
