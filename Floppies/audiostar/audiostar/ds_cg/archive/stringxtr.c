/*
 * Extract strings from code generator driving table
 */

#include <stdio.h>
#include <ctype.h>

main(argc,argv)
char *argv[];
{
	int nstring,n,c;
	unsigned int s;
	char **bstring,**estring;
	FILE *tablef;

	sscanf(argv[2],"%x",&bstring);
	sscanf(argv[3],"%x",&estring);
	nstring=estring-bstring;
	tablef=fopen(argv[1],"r");
	printf("char *strings[%d]=\n{\n",nstring);
	for (n=0; n<nstring; n++)
	{
		fseek(tablef,(long)(bstring+n),0);
		s=fgetc(tablef)<<24;
		s|=fgetc(tablef)<<16;
		s|=fgetc(tablef)<<8;
		s|=fgetc(tablef);
		fseek(tablef,(long)s,0);
		printf("/* %3d 0x%03x */",n,n);
		printf("\t\"");
		while ((c=fgetc(tablef))!=0)
		{
			if (iscntrl(c) || !isascii(c))
			{
				if (c=='\t')
					printf("\t");
				else
					printf("\\%o",c);
			}
			else
				printf("%c",c);
		}
		printf("\"");
		if (n!=nstring-1)
			printf(",");
		printf("\n");
	}
	printf("};\n");
}
