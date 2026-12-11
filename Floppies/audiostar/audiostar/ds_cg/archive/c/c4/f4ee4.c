#include "../../headers.h"

char *f4ee4(arg)
{
	char *a5;

	switch(arg)
	{
/*
 * non-symbolic instruction labels
 */
	case 0xf0:
	case 0xf1:
			sprintf(e9d44,"I%03x%x",procnum,e9c3c);
			break;
/*
 * non-symbolic data labels
 */
	case 0xf2:
	case 0xf3:
			sprintf(e9d44,"_%d",e9c40);
			break;
/*
 * immediate values
 */
	case 0xf5:
			sprintf(e9d44,"#%ld",e9c3c);
			break;
/*
 * symbolic addresses
 */
	case 0xf4:
	case 0xf9:
			a5=e9d44;
			*a5++='_';
			sprintf(a5,"%.*s",e9f44,e9c44);
			break;
/*
 * address + offset
 */
	case 0xf8:
			f4ee4(e9c38);
			a5=e9d44;
			while (*a5!=0)
				a5++;
			if (e9c3c>=0)
				*a5++='+';
			sprintf(a5,"%ld",e9c3c);
			break;
/*
 * end of args
 */
	case 0xff:
			return("\0");
	}
	return(newstring(e9d44));
}
