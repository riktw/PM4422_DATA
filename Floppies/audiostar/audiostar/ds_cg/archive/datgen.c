#include <stdio.h>

main(argc,argv)
char *argv[];
{
	FILE *datf,*labf;
	int n,addr,baddr,labaddr,c;
	char labstr[8],force;

	datf=fopen(argv[1],"r");
	labf=fopen(argv[2],"r");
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
	baddr=0;
	fputs("\t.sect\t.data_1\n",stdout);
	force=0;
	while (fgets(labstr,5,labf)!=NULL)
	{
		fgetc(labf);
		sscanf(labstr,"%x",&labaddr);
		for (addr=baddr; addr<labaddr; addr++)
		{
			if (addr%16==0 || force)
			{
				fputs("\t.data1\t",stdout);
				force=0;
			}
			else
				fputc(',',stdout);
			c=fgetc(datf);
			printf("0x%x",c);
			if (addr%16==15 || addr==labaddr-1)
				fputc('\n',stdout);
		}
		printf("_e%s:\n",labstr);
		baddr=labaddr;
		force=1;
	}
	addr=baddr;
	while ((c=fgetc(datf))!=EOF)
	{
		if (addr%16==0 || force)
		{
			fputs("\t.data1\t",stdout);
			force=0;
		}
		else
			fputc(',',stdout);
		printf("0x%x",c);
		if (addr%16==15)
			fputc('\n',stdout);
		addr++;
	}
	fputc('\n',stdout);
}
