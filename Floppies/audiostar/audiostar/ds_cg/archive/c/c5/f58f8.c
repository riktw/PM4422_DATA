#include "../../headers.h"

segname(arg)
char *arg;
{
	switch(*arg)
	{
	case 't':
			segnames[0]=malloc(strlen(arg+1)+7);
			strncpy(segnames[0],".sect\t",6);
			strcpy(segnames[0]+6,arg+1);
			break;
	case 'c':
			segnames[1]=malloc(strlen(arg+1)+7);
			strncpy(segnames[1],".sect\t",6);
			strcpy(segnames[1]+6,arg+1);
			break;
	case 'r':
			segnames[2]=malloc(strlen(arg+1)+7);
			strncpy(segnames[2],".sect\t",6);
			strcpy(segnames[2]+6,arg+1);
			break;
	case 'b':
			segnames[3]=malloc(strlen(arg+1)+7);
			strncpy(segnames[3],".sect\t",6);
			strcpy(segnames[3]+6,arg+1);
			break;
	default:
			error("Unknown flag %s",arg);
			break;
	}
}
