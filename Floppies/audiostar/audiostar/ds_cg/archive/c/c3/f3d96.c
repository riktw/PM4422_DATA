#include <stdio.h>
#include "../../headers.h"
#include "../../emcode.h"
#include <ack/sd_class.h>

extern FILE *ostream;

empseudo()
{
	int d7,d6,d5,d4,d3,lffe0[4],lffdc,lffd8;
	int lffd0,offset,lffc8,regtype,lffc0;

	if (e9c2c==0 || nemlines>0)
	{
		d7=emlines[0].t_token;
		switch(d7)
		{
		case EM_ADF:
		case EM_CFF:
		case EM_CFI:
		case EM_CFU:
		case EM_CIF:
		case EM_CIU:
		case EM_CUF:
		case EM_DVF:
		case EM_FEF:
		case EM_FIF:
		case EM_MLF:
		case EM_NGF:
		case EM_SBF:
		case EM_ZRF:
			error("No floating point supported");
			break;
		default:
			error("No table entry for %d",d7);
			break;
		}
	}
	e9c2c=0;
	switch(e9c30)
	{
	case EM_LABEL12:
	case EM_LABEL2:
		textsegm();
		lffd0=f8e22(&stack[stackheight-1],lookahead,1);
		f752a();
		f4ee4(e9c30);
		symb_lab();
		fprintf(ostream,"%s:",e9d44);
		break;
	case 0xf2:
	case 0xf3:
	case 0xf4:
		f4ee4(e9c30);
		newlabstr();
		break;
	case -1:
		textsegm();
		trimstrtbl(0);
		f6116();
		exit(0);
	default:
		error("Unknown opcode %d",e9c30);
	case EM_PSEUDO:
		switch(emopcode)
		{
		case EM_HOL:
			holno++;
			sprintf(labstr,"hol%d",holno);
		case EM_BSS:
			emgetchknum(TYP_F5|TYP_F6);
			d5=emnum;
			d7=emgetchknum(TYP_FE-1);	/* up to TYP_FD */
			d6=emnum;
			emgetchknum(TYP_F5|TYP_F6);
			d4=emnum;
			emnum=d6;
			f52cc(d5,d7,d4);
			break;
		case EM_CON:
			switchsegm(1);
			f559a();
			f5392(emgetchknum(TYP_FE-1));
			for (;;)
			{
				d7=emgetchknum(TYP_FF|(TYP_FE-1));
				if (d7==255)
					break;
				f5392(d7);
			}
			break;
		case EM_ROM:
			switchsegm(2);
			prlabstr();
			lffdc=0;
			d3=0;
			lffd8=1;
			d7=emgetchknum(TYP_FE-1);
			while (d7!=255)
			{
				if (d7==0xf5 && lffdc<3)
				{
					lffe0[lffdc]=emnum;
					d3|=lffd8;
				}
				lffdc++;
				lffd8<<=1;
				f5392(d7);
				d7=emgetchknum(TYP_FF|(TYP_FE-1));
			}
			if (d3!=0)
			{
				lffe0[3]=d3;
				savrompars(labstr,lffe0);
			}
			labstr[0]=0;
			break;
		case EM_MES:
			emgetchknum(32);
			if (emnum==2)
			{
				emgetchknum(32);
				if (emnum!=4)
					faterr("bad word size");
				emgetchknum(32);
				if (emnum!=4)
					faterr("bad pointer size");
				if (emgetchknum(TYP_FF|(TYP_FE-1))!=255)
					faterr("too many parameters");
				break;
			}
			if (emnum==32)
			{
				e9c44[0]=0;
				ea054=0;
				ea058=0;
				emgetchknum(TYP_F5);
				symbclass=emnum;
				switch(symbclass)
				{
				case sdc_aut:
				case sdc_cst:
				case sdc_def:
				case sdc_fld:
				case sdc_moe:
				case sdc_ptr:
				case sdc_sel:
				case sdc_sub:
				case sdc_fut:
					emgetchknum(TYP_FA);
					emgetchknum(TYP_F5);
					ea054=emnum;
					emgetchknum(TYP_F5);
					ea058=emnum;
					f5002();
					break;
				case sdc_par:
					emgetchknum(TYP_FA);
					emgetchknum(TYP_F5);
					ea054=emnum;
					emgetchknum(TYP_F5);
					if (emnum>=0)
						emnum+=8;
					ea058|=emnum;
					emgetchknum(TYP_F5);
					ea058|=emnum<<16;
					f5002();
					break;
				case sdc_pro:
					emgetchknum(TYP_FA);
					f5170();
					f50ec(0x200);
					emgetchknum(TYP_F5);
					ea054=emnum;
					f5078(e9f4c);
					break;
				case sdc_bop:
					emgetchknum(TYP_F5);
					ea054=emnum;
					emgetchknum(TYP_F5);
					ea058=emnum;
					f5002();
					if (ea054==1 || ea054==8)
						bopflg=1;
					break;
				case sdc_cnf:
				case sdc_pcn:
					emgetchknum(TYP_F5);
					ea054=emnum;
					emgetchknum(TYP_F5);
					ea058=emnum;
					f5002();
					break;
				case sdc_eop:
					emgetchknum(TYP_F5);
					ea058=emnum;
					e9f48=ea058;
					if (bopflg)
					{
						symb_eop();
						bopflg=0;
					}
					break;
				case sdc_exv:
				case sdc_loc:
				case sdc_esc:
				case sdc_gsc:
				case sdc_und:
					emgetchknum(TYP_FA);
					f5170();
					emgetchknum(TYP_F5);
					ea054=emnum;
					f50ec(16);
					f5078(e9f4c);
					break;
				case sdc_arr:
				case sdc_fty:
				case sdc_set:
				case sdc_sim:
				case sdc_pft:
				case sdc_pka:
				case sdc_pst:
					emgetchknum(TYP_FA);
					emgetchknum(TYP_F5);
					ea054=emnum;
					emgetchknum(TYP_F5);
					ea058=emnum;
					ea058<<=16;
					emgetchknum(TYP_F5);
					ea058|=emnum;
					f5002();
					break;
				case sdc_enu:
				case sdc_pps:
				case sdc_rec:
				case sdc_uni:
				case sdc_prt:
					emgetchknum(TYP_FA);
					emgetchknum(TYP_F5);
					ea054=emnum;
					f5002();
					break;
				case sdc_bob:
				case sdc_cas:
				case sdc_eob:
				case sdc_eoe:
				case sdc_eor:
				case sdc_eou:
				case sdc_lob:
				case sdc_upb:
				case sdc_lan:
				case sdc_vnr:
					emgetchknum(TYP_F5);
					ea058=emnum;
					f5002();
					break;
				case sdc_eod:
					prsymballregs();
				case sdc_evp:
				case sdc_eov:
				case sdc_eps:
					f5002();
					break;
				case sdc_sta:
				case sdc_lsc:
				case sdc_nrc:
				case sdc_rsc:
					emgetchknum(TYP_FA);
					emgetchknum(TYP_F5);
					ea054=emnum;
					f50ec(12);
					f5078(e9c44);
					break;
				case sdc_lab:
					emgetchknum(TYP_F5);
					emgetchknum(TYP_LABEL12|TYP_LABEL2);
					stolabel(e9c44,(short)emnum);
					break;
				case sdc_fln:
					emgetchknum(TYP_FA);
					f50ec(TYP_F2|TYP_F3);
					ea054=stofilnam(e9d44);
					f5002();
					break;
				case sdc_pat:
					emgetchknum(TYP_FA);
					emgetchknum(TYP_F5);
					ea054=emnum;
					emgetchknum(TYP_F5);
					ea058=emnum<<16;
					f5002();
					break;
				case sdc_bod:
					sdcbodflg=1;
					emgetchknum(TYP_FA);
					emgetchknum(TYP_F5);
					ea054=emnum;
					emgetchknum(TYP_F5);
					ea058=emnum;
					f5002();
					break;
				case sdc_bit:
					emgetchknum(TYP_F5);
					ea054=emnum;
					emgetchknum(TYP_F5);
					ea058=emnum;
					ea058<<=16;
					emgetchknum(TYP_F5);
					ea058|=emnum;
					f5002();
					break;
				case sdc_lby:
				case sdc_uby:
					emgetchknum(TYP_FA);
					emgetchknum(TYP_F5);
					ea054=emnum;
					emgetchknum(TYP_F5);
					ea058=emnum;
					emnum+=8;
					f5002();
					break;
				default:
				case 32:
				case sdc_lbr:
				case 41:
				case 42:
				case 46:
				case 50:
				case sdc_src:
				case 56:
				case 57:
				case 62:
				case 63:
				case sdc_ltr:
				case 70:
				case 71:
				case 72:
				case 73:
				case 74:
				case 75:
				case 76:
				case 77:
				case 78:
				case 79:
				case sdc_reg:
				case sdc_tar:
					fprintf(stderr,
					"Warning: unknown symbol class number %d; mes 32 ignored\n",symbclass);
					while (emgetchknum(TYP_FF|(TYP_FE-1))!=255)
						;
					break;
				}
				if (emgetchknum(TYP_FF|(TYP_FE-1))!=255)
					faterr("too many arguments in symbolic debug message");
				break;
			}
			if (emnum==11)
			{
				emgetchknum(TYP_FF);
				if (e0f54==0)
					error("mes 3 not allowed here");
				procbegin(1); /* Save all perm regs */
				e0f54=0;
				break;
			}
			if (emnum==3)
			{
				if (e0f54==0)
					error("mes 3 not allowed here");
				if (emgetchknum(TYP_FF|TYP_F5)==255)
				{
					procbegin(0);
					e0f54=0;
					break;
				}
				offset=emnum;
				if (offset>=0)
					offset+=8;
				emgetchknum(TYP_F5);
				lffc8=emnum;
				emgetchknum(TYP_F5);
				regtype=emnum;
				if (regtype<0 || regtype>3)
					error("Bad type in register message");
				if (emgetchknum(TYP_FF|TYP_F5)==255)
					lffc0=0;
				else
				{
					lffc0=emnum;
					if (emgetchknum(TYP_FF|(TYP_FE-1))!=255)
						error("too many parameters");
				}
				f778a(newregpars(offset,lffc8,regtype,lffc0),regtype);
				break;
			}
			f5fea(emnum);
			break;
		case EM_EXA:
			f4ee4(emgetchknum(TYP_STRING|TYP_F2|TYP_F3));
			fprintf(ostream,".extern %s",e9d44);
			break;
		case EM_INA:
			f4ee4(emgetchknum(TYP_STRING|TYP_F2|TYP_F3));
			break;
		case EM_EXP:
			f4ee4(emgetchknum(TYP_F9));
			fprintf(ostream,".extern %s",e9d44);
			break;
		case EM_INP:
			f4ee4(emgetchknum(TYP_F9));
			break;
		case EM_PRO:
			switchsegm(0);
			procnum++;	/* for unique label generation	*/
			f4ee4(emgetchknum(TYP_F9));
			fprintf(ostream,"%s: ",e9d44);
			emgetchknum(TYP_F5|TYP_F6);
			setgap(emnum); /* gap between local base and saved regs */
			e0f54++;
			break;
		case EM_END:
			emgetchknum(TYP_FF|TYP_F5|TYP_F6);
			f752a();
			freeregplst();
			f6116();
			if (sdcbodflg)
			{
				textsegm();
				symb_eop();
				freelabs();
			}
			break;
		default:
		case EM_EXC:
			error("No tabel entry for %d",e9c30);
			break;
		}
	}
}
