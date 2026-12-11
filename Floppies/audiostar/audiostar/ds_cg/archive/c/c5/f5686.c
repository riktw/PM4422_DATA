#include "../../headers.h"

/*
 * convert numeric hol-variable address to string
 */
holtos(arg)
{
	sprintf(e9c44,"%ld+hol%d",arg,holno);
	newstring(e9c44);
}
