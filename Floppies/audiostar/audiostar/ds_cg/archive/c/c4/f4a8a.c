/* NIET GECONTROLEERD */
#include "../../headers.h"
#include <stdio.h>
#include "../../emcode.h"

extern int e9c38,e9c3c,e9c40;
extern FILE *istream;

f4a8a(arg)
{
	int d7;

	switch(arg)
	{
	case EM_LABEL12:			/* label 60 - 255	*/
			e9c3c=getc(istream);
			break;
	case 0xf2:
			e9c40=getc(istream);
			break;
	case 0xf3:
			e9c40=getemnum2();
			break;
	case 0xf5:
			arg=0xf5;
	case EM_LABEL2:				/* label 256 - label 32767 */
			e9c3c=getemnum2();
			break;
	case 0xf6:				/* number 		*/
			arg=0xf5;
			e9c3c=getemnum4();
			break;
	case 0xf4:				/* character string	*/
	case 0xf9:
	case 0xfa:
			emgetstring();
			break;
	case 0xf8:
			e9c38=emgetchknum(TYP_STRING|TYP_F3|TYP_F2);
			emgetchknum(TYP_F6|TYP_F5);
			break;
	case 0xfb:
	case 0xfc:
	case 0xfd:
			emgetchknum(TYP_F6|TYP_F5);
			d7=e9c3c;
			emgetstring();
			e9c3c=d7;
			break;
	}
	return(arg);
}
