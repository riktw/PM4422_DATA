#include "globdef.h"

bit_imm(bit6_11)
{
	int sz_typ,effaddr,d5,d4,d3,lffe8,mode,reg1,reg2,sz_dir;
	char *sizep,*mp;

	sz_typ=bit6_11&3;
	sizep=sizestr[sz_typ];
	effaddr=getinstrbits(6);

	switch(bit6_11)
	{
	case 0:
	case 1:
	case 2:
		printf("%s%s\t#%d,",mnems.ori,sizep,imm_data(sz_typ));
		imm_eff(sz_typ,effaddr);
		break;
	case 3:
		error("bit_imm size failure");
		break;
	case 4:
	case 5:
	case 6:
	case 7:
	case 12:
	case 13:
	case 14:
	case 15:
	case 20:
	case 21:
	case 22:
	case 23:
	case 28:
	case 29:
	case 30:
	case 31:
	case 36:
	case 37:
	case 38:
	case 39:
	case 44:
	case 45:
	case 46:
	case 47:
	case 52:
	case 53:
	case 54:
	case 55:
	case 60:
	case 61:
	case 62:
	case 63:
		mode=effaddr>>3;
		reg1=bit6_11>>3;
		if (mode==1)
		{
			reg2=effaddr&7;
			sz_dir=sz_typ&3;
			switch(sz_dir)
			{
			case 0:
				printf("%s%s\t%d(%s),%s",mnems.movep,".w",signx(imm_data(1),16),regs.a[reg2],regs.d[reg1]);
				break;
			case 1:
				printf("%s%s\t%d(%s),%s",mnems.movep,".l",signx(imm_data(1),16),regs.a[reg2],regs.d[reg1]);
				break;
			case 2:
				printf("%s%s\t%s,%d(%s)",mnems.movep,".w",regs.d[reg1],signx(imm_data(1),16),regs.a[reg2]);
				break;
			case 3:
				printf("%s%s\t%s,%d(%s)",mnems.movep,".l",regs.d[reg1],signx(imm_data(1),16),regs.a[reg2]);
				break;
			default:
				printf("%s","no match");
				break;
			}
		}
		else
		{
			switch(sz_typ)
			{
				case 0:
					mp=mnems.btst;break;
				case 1:
					mp=mnems.bchg;break;
				case 2:
					mp=mnems.bclr;break;
				case 3:
					mp=mnems.bset;break;
			}
			printf("%s\t%s,",mp,regs.d[reg1]);
			do_eff(2,effaddr,sz_typ);
		}
		break;
	case 8:
	case 9:
	case 10:
		printf("%s%s\t#%d,",mnems.andi,sizep,imm_data(sz_typ));
		imm_eff(sz_typ,effaddr);
		break;
	case 11:
		error("bit_imm size failure");
		break;
	case 16:
	case 17:
	case 18:
		printf("%s%s\t#%d,",mnems.subi,sizep,imm_data(sz_typ));
		do_eff(4,effaddr,sz_typ);
		break;
	case 19:
		error("bit_imm size failure");
		break;
	case 24:
	case 25:
	case 26:
		printf("%s%s\t#%d,",mnems.addi,sizep,imm_data(sz_typ));
		do_eff(4,effaddr,sz_typ);
		break;
	case 27:
		error("bit_imm size failure");
		break;
	case 32:
	case 33:
	case 34:
	case 35:
		switch(sz_typ)
		{
		case 0:
			mp=mnems.btst;break;
		case 1:
			mp=mnems.bchg;break;
		case 2:
			mp=mnems.bclr;break;
		case 3:
			mp=mnems.bset;break;
		}
		printf("%s\t#%d,",mp,imm_data(0));
		do_eff(8,effaddr,sz_typ);
		break;
	case 40:
	case 41:
	case 42:
		printf("%s%s\t#%d,",mnems.eori,sizep,imm_data(sz_typ));
		imm_eff(sz_typ,effaddr);
		break;
	case 43:
		error("bit_imm size failure");
		break;
	case 48:
	case 49:
	case 50:
		printf("%s%s\t#%d,",mnems.cmpi,sizep,imm_data(sz_typ));
		do_eff(4,effaddr,sz_typ);
		break;
	case 51:
		error("bit_imm size failure");
		break;
	case 56:
	case 57:
	case 58:
	case 59:
/*		if (e46ee8==29)
		{
			d4=getinstrbits(1);
			d5=getinstrbits(3);
			d3=getinstrbits(1);
			lffe8=getinstrbits(11);
			if (lffe8==0)
			{
				if (d3==1)
				{
					printf("%s%s","moves",sizep);
					if (d4==0)
						printf("d%1d,",d5);
					else
						printf("a%1d,",d5);
					do_eff(3,effaddr,sz_typ);
				}
				else
				{
					printf("%s%s","moves",sizep);
					do_eff(3,effaddr,sz_typ);
					if (d4==0)
						printf(",d%1d",d5);
					else
						printf(",a%1d",d5);
				}
			}
			else
				printf("%s","moves    .....");
		}
		else	*/
			error("bit_imm failure");
		break;
	default:
		error("bit_imm failure");
		break;
	}
}
