#include "headers.h"

#define	assign2(v,p)	{if ((v= *p++)>=128) v=((v-128)<<8)|*p++;}

main()
{
	int d7,d6,i;
	char *a5,*a3;

	for (i=0; i<=255; i++)
	{
		printf("Hash value: %d\n",i);
		for (d7=0; d7<3; d7++)
		{
			printf("Match length: %d\n",d7+1);
			d6=e7bd4[i];
			while (d6!=0)
			{
				a5= &e696c[d6];
				if ((a3=match(a5+3,d7+1))!=0)
					printf("\trulep: %x\n",a3);
				d6=a5[1]|(a5[2]<<8);
			}
		}
		printf("\n");
	}
}

char *match(arg1,arg2)
char *arg1;
{
	int d7,d6,tokens[10];

	assign2(d6,arg1);

	if (arg2==3)
	{
		if (d6<3)
			return(0);
	}
	else if (d6!=arg2)
		return(0);

	for (d7=0; d6>d7; d7++)
		tokens[d7]= *arg1++;

	assign2(d7,arg1);

	if (d7!=0)
		printf("Inspect node[%d]\n",d7);

	printf("Match:");
	for (d7=0; d6>d7; d7++)
		printf(" %3.3s",&emmnemos[tokens[d7]-1]);

	return(arg1);
}
