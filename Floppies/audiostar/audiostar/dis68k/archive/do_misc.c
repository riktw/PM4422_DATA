#include "globdef.h"

#ifdef PMDS_II
int syscall,trail0;
#endif PMDS_II

do_misc(bit0_6)
{
	int reg,d6,d5,d4,vector;

	vector=bit0_6&0xf;
	reg=bit0_6&7;
	switch(bit0_6)
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		printf("%s\t#%d",mnems.trap,vector);
#ifdef PMDS_II
		if (vector==0)
			syscall=1;
#endif
		break;
	case 16:
	case 17:
	case 18:
	case 19:
	case 20:
	case 21:
	case 22:
	case 23:
		printf("%s\t%s,#%d",mnems.link,regs.a[reg],signx(imm_data(1),16));
		break;
	case 24:
	case 25:
	case 26:
	case 27:
	case 28:
	case 29:
	case 30:
	case 31:
		printf("%s\ta%1d",mnems.unlk,reg);
		break;
	case 32:
	case 33:
	case 34:
	case 35:
	case 36:
	case 37:
	case 38:
	case 39:
		printf("%s\t%s,%s",mnems.move,regs.a[reg],regs.usp);
		break;
	case 40:
	case 41:
	case 42:
	case 43:
	case 44:
	case 45:
	case 46:
	case 47:
		printf("%s\t%s,%s",mnems.move,regs.usp,regs.a[reg]);
		break;
	case 48:
		printf("%s",mnems.reset);
		break;
	case 49:
		printf("%s",mnems.nop);
		break;
	case 50:
		printf("%s\t#%d",mnems.stop,imm_data(1));
		break;
	case 51:
		printf("%s",mnems.rte);
		break;
	case 52:
/*		if (e46ee8==29)
			printf("%s %si","rtd",imm_data(1));
		else	*/
			error("do_misc failure");
		break;
	case 53:
		printf("%s",mnems.rts);
#ifdef PMDS_II
		trail0=1;
#endif
		break;
	case 54:
		printf("%s",mnems.trapv);
		break;
	case 55:
		printf("%s",mnems.rtr);
		break;
	case 58:
	case 59:
/*		if (e46ee8==29)
		{
			d4=bit0_6&1;
			d6=getinstrbits(1);
			reg=getinstrbits(3);
			d5=f395ac(12);
			if (d4==1)
			{
				printf("%s","movec");
				if (d6==0)
					printf("d%1d,",reg);
				else
					printf("a%1d,",reg);
				control_reg(d5);
			}
			else
			{
				printf("%s","movec");
				control_reg(d5);
				if (d6==0)
					printf(",d%1d",reg);
				else
					printf(",a%1d",reg);
			}
		}
		else	*/
			printf("%s","do_misc failure");
		break;
	default:
	case 56:
	case 57:
		error("do_misc failure");
		break;
	}
}
