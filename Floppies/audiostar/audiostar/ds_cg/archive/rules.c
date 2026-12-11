#include <stdio.h>
#include "headers.h"
#include "cgcode.h"

#define	assign2(v,p)	{if ((v= *p++)>=128) v=((v-128)<<8)|*p++;}

int nemmatch;
char matchem[10][5];

main()
{
	int d7,d6,i,nrule,rule,ruleidx,j;
	char *a5,*a3;

	for (i=0; i<=255; i++)
	{
		printf("Hash value: %d\n",i);
		for (d7=0; d7<3; d7++)
		{
			d6=e7bd4[i];
			while (d6!=0)
			{
				a5= &e696c[d6];
				if ((a3=match(a5+3,d7+1))!=0)
				{
					printf("rulidxp: %x",a3);
					nrule= *a3++;
					printf("\tnrules: %d\n",nrule);
					for (rule=0; rule<nrule; rule++)
					{
						assign2(ruleidx,a3);
						printf("em:");
						for (j=0; j<nemmatch; j++)
							printf(matchem[j]);
						printf("\t\trule: %d\truleidx: 0x%x\n",rule,ruleidx);
						itprtrule(&rules[ruleidx]);
						printf("\n");
					}
				}
				d6=a5[1]|(a5[2]<<8);
			}
		}
		printf("\n\n");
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

	nemmatch=d6;
	for (d7=0; d6>d7; d7++)
		sprintf(matchem[d7]," %3.3s",&emmnemos[tokens[d7]-1]);

	return(arg1);
}

itprtrule(rulep)
char *rulep;
{
	int d7,node;
	int n;
	int lfa04;
	int lf9f4;
	int lf9b8;
	int lf9a8;
	int costnode2,costnode1,lf98c,lf978[5];
	int emrepplen,emreptok;

	for (;;)
	{
	printf("\nrulep: 0x%x\n",rulep);
	switch(*rulep++&0x1f)
	{
	default:
		printf("Unknown cgcode!!\n");
		return;
	case NEXTEM:
		printf("NEXTEM\n");
		return;
	case COERC:
		printf("COERC\n");
		break;
	case XXMATCH:
		printf("XXMATCH\n");
	case XMATCH:
		printf("XMATCH\n");
		tokpatlen=(rulep[-1]>>5)&7;
		printf("tokpatlen=%d  ",tokpatlen);
		for (d7=0; d7<tokpatlen; d7++)
		{
			assign2(lf978[d7],rulep);
			printf("tokpatt[%d]=%d  ",d7,lf978[d7]);
		}
		printf("\n");
		lf978[d7]=0;
		break;
	case MATCH:
		printf("MATCH\n");
		tokpatlen=(rulep[-1]>>5)&7;
		printf("tokpatlen=%d  ",tokpatlen);
		for (d7=0; d7<tokpatlen; d7++)
		{
			assign2(lf978[d7],rulep);
			printf("tokpatt[%d]=%d  ",d7,lf978[d7]);
		}
		printf("\n");
		lf978[d7]=0;
		break;
	case REMOVE:
		printf("REMOVE\n");
		if ((rulep[-1]&0x20)!=0)
		{
			assign2(lfa04,rulep);
			printf("lfa04=0x%x  ",lfa04);
			assign2(node,rulep)
			printf("node=0x%x\n",node);
		}
		else
		{
			assign2(lfa04,rulep);
			printf("lfa04=0x%x\n",lfa04);
		}
		break;
	case RREMOVE:
		printf("RREMOVE\n");
		assign2(node,rulep);
		printf("node=0x%x\n",node);
		break;
	case DEALLOCATE:
		printf("DEALLOCATE\n");
		assign2(lf9f4,rulep);
		printf("lf9f4=0x%x\n",lf9f4);
		break;
	case REALLOCATE:
		printf("REALLOCATE\n");
		break;
	case ALLOCATE:
		printf("ALLOCATE\n");
		if ((rulep[-1]&0x20)!=0)
		{
			assign2(lf9b8,rulep);
			printf("lf9b8=0x%x  ",lf9b8);
			assign2(lf9f4,rulep);
			printf("lf9f4=0x%x\n",lf9f4);
		}
		else
		{
			assign2(lf9b8,rulep);
			printf("lf9b8=0x%x\n",lf9b8);
			lf9f4=0;
		}
		break;
	case LOUTPUT:
		printf("LOUTPUT\n");
		assign2(lf9a8,rulep);
		printf("stridx=0%d  ",lf9a8);
		assign2(node,rulep);
		printf("attrleaf=%d\n",node);
		prfstring(e58d8[lf9a8]);
/*		prleafatt(node);*/
		printf("<attr>");
		break;
	case ROUTPUT:
		printf("ROUTPUT\n");
		d7=(rulep[-1]>>5)&0x7;
		printf("d7=%d\n",d7);
		do
		{
			assign2(lf9a8,rulep);
			printf("stridx=%d\n",lf9a8);
			prfstring(e58d8[lf9a8]);
			printf("\n");
		} while (d7--!=0);
		break;
	case MOVE:
		printf("MOVE\n");
		assign2(lf9f4,rulep);
		printf("lf9f4=0x%x\n",lf9f4);
		assign2(lf9f4,rulep);
		printf("lf9f4=0x%x\n",lf9f4);
		break;
	case ERASE:
		printf("ERASE\n");
		assign2(node,rulep);
		printf("regleaf=%d\n",node);
		break;
	case TOKREPLACE:
		printf("TOKREPLACE\n");
		lf98c=(rulep[-1]>>5)&0x7;
		printf("tokrepllen=%d\n",lf98c);
		for (d7=0; d7<lf98c; d7++)
		{
			assign2(lf9f4,rulep);
			printf("lf9f4=0x%x\n",lf9f4);
		}
		break;
	case EMREPLACE:
		printf("EMREPLACE\n");
		emrepplen=(rulep[-1]>>5)&0x7;
		printf("emrepplen=%d\n",emrepplen);
		for (d7=0; d7<emrepplen; d7++)
		{
			assign2(emreptok,rulep);
			printf(" %3.3s",&emmnemos[emreptok-1]);
			assign2(node,rulep);
			printf(" attnode=%d\n",node);
		}
		break;
	case COST:
		printf("COST\n");
		assign2(costnode1,rulep);
		printf("costnode1=%d  ",costnode1);
		assign2(costnode2,rulep);
		printf("costnode2=%d\n",costnode2);
		break;
	case END:
		printf("END\n");
		break;
	case RETURN:
		printf("RETURN\n");
cgreturn:
		return;
	} /* end switch		*/
	} /* end for(;;)	*/
}

prfstring(arg)
char *arg;
{

	int d7;

	while ((d7= *arg++)!=0)
	{
		switch(d7)
		{
		default:
			fputc(d7,stdout);
			break;
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
			fputc('\\',stdout);
			fputc(d7+'0',stdout);
			break;
		}
	}
}

/*
prleafatt(arg)
{
	struct leaf lfff8;

	lfff8=f2786(&nodes[arg]);
	switch (lfff8.e_typ)
	{
	default:
		assert("FALSE");
	case EV_INT:
		printf("%ld",lfff8.e_att.ai);
		break;
	case EV_REG:
		printf("%s",e58d8[rstructs[lfff8.e_att.ar].regnamidx]);
		break;
	case EV_STR:
		printf("%s",lfff8.e_att.as);
		break;
	}
}
*/
