#include <stdio.h>

#define	BDATA_2	(0x9a68+7*4)	/* 7 ints in head_em en head_cc */
#define	EDATA_2 0xb1f4

main(argc,argv)
char *argv[];
{
	FILE *labf;
	int n,addr,baddr,labaddr,c;
	char labstr[8],force;

	labf=fopen(argv[1],"r");
	n=0;
	while (fgets(labstr,5,labf)!=NULL)
	{
		fgetc(labf);
		if (n%8==0)
			fputs("\t.define\t",stdout);
		else
			fputc(',',stdout);
		printf("_e%s",labstr);
		if (n%8==7)
			fputc('\n',stdout);
		n++;
	}
	fputc('\n',stdout);
	fseek(labf,0L,0);
	baddr=BDATA_2;
	fputs("\t.sect\t.data_2\n",stdout);
	while (fgets(labstr,5,labf)!=NULL)
	{
		force=1;
		fgetc(labf);
		sscanf(labstr,"%x",&labaddr);
		for (addr=baddr; addr<labaddr; addr++)
		{
			if (addr%16==0 || force)
			{
				fputs("\t.data1\t0",stdout);
				force=0;
			}
			else
				fputs(",0",stdout);
			if (addr%16==15 || addr==labaddr-1)
				fputc('\n',stdout);
		}
		printf("_e%s:\n",labstr);
		baddr=labaddr;
	}
	addr=baddr;
	while (addr<EDATA_2)
	{
		if (addr%16==0 || force)
		{
			fputs("\t.data1\t0",stdout);
			force=0;
		}
		else
			fputs(",0",stdout);
		if (addr%16==15)
			fputc('\n',stdout);
		addr++;
	}
	fputc('\n',stdout);
}
