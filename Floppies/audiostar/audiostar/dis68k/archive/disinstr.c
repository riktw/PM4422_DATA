#include "globdef.h"

unsigned int curpc;

extern int addrflg;
extern unsigned int pc;

#ifdef PMDS_II
int nextword;
extern int syscall,trail0;
#endif PMDS_II

disinstr()
{
	int opcnib1;
#ifdef PMDS_II
	int sysid;
#endif PMDS_II

	if (addrflg)
		printf("%08x\t",pc);

#ifdef PMDS_II
	if (syscall)
	{
		syscall=0;
		sysid=getinstrbits(16);
		printf(".data2\t%d",sysid);
		if (sysid<NSYSCALL)
		{
			printf("\t!%s system call",scallnm[sysid]);
			trail0=1;
		}
		printf("\n");
		return;
	}
	if (trail0)
	{
		trail0=0;
		nextword=getinstrbits(16);
		if (nextword==0)
		{
			printf(".data2\t0\n");
			return;
		}
		else
			ungetibits(nextword,16);
	}
#endif PMDS_II

	opcnib1=getinstrbits(4);
	curpc=pc;
	switch(opcnib1)
	{
	case 0:
		bit_imm(getinstrbits(6));
		break;
	case 1:
		move(opcnib1);
		break;
	case 2:
		move(opcnib1);
		break;
	case 3:
		move(opcnib1);
		break;
	case 4:
		miscel(getinstrbits(6));
		break;
	case 5:
		asqsdbcc(getinstrbits(4));
		break;
	case 6:
		bccbsr(getinstrbits(4));
		break;
	case 7:
		moveq(getinstrbits(4));
		break;
	case 8:
		ordivsbcd();
		break;
	case 9:
		sub();
		break;
	case 10:
		cantdis();
		break;
	case 11:
		cmpeor();
		break;
	case 12:
		andmuladdexg();
		break;
	case 13:
		add();
		break;
	case 14:
		shiftrot();
		break;
	case 15:
		cantdis();
		break;
	default:
		error("no match");
		break;
	}
	printf("\n");
}
