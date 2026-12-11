#include <stdio.h>

main(argc,argv)
char *argv[];
{
	int c,column,width;

	width=atoi(argv[1]);
	while (1)
	{
		for (column=1; column<=width; column++)
		{
			c=fgetc(stdin);
			if (c==EOF)
				exit(0);
			if (c=='\n')
				column=0;
			fputc(c,stdout);
		}
		fputc('\n',stdout);
	}
}
