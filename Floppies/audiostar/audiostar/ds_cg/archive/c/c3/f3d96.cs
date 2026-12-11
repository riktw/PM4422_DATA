#include <stdio.h>
#include "../../headers.h"
#include "../../emcode.h"
#include <ack/sd_class.h>

extern FILE *ostream;

f3d96()
{	int d7,d6,d5,d4,d3,lffec,lffe0[1],lffdc,lffd8,lffd0,lffcc,lffc8,lffc4,lffc0;
/*3D96	TST.B	FF2C(A7)*/
/*3D9A	LINK	A6,#FFC0*/
/*3D9E	MOVEM.L	D7/D6/D5/D4/D3,-(A7)*/
/*3DA2	TST.L	9C2C*/
/*3DA8	BEQ.S	3DB2*/
/*3DAA	TST.L	24D8*/
/*3DB0	BLE.S	3DEC*/
	if (e9c2c==0 || nemlines>0)
	{
/*3DB2	MOVE.L	AC28,D7*/
		d7=eac28[0].t_token;
/*3DB8	MOVE.L	D7,-(A7)*/
/*3DBA	BRA.S	3DDE*/
		switch(d7)
		{
		case 2:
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
/*3DBC	PEA	107C@"No floating point supported"@*/
/*3DC2	JSR	922E*/
/*3DC8	ADDQ.L	#4,A7*/
				error("No floating point supported");
/*3DCA	BRA.S	3DEC*/
				break;
		default:
/*3DCC	MOVE.L	D7,-(A7)*/
/*3DCE	PEA	1098@"No table entry for %d"@*/
/*3DD4	JSR	922E*/
/*3DDA	ADDQ.L	#8,A7*/
				error("No table entry for %d",d7);
/*3DDC	BRA.S	3DEC*/
				break;
/*3DDE	LEA	10B0,A0*/
/*3DE4	MOVE.L	(A7)+,D0*/
/*3DE6	JMP	AB0C@.csb4@*/
		}
	}
/*3DEC	CLR.L	9C2C*/
	e9c2c=0;
/*3DF2	MOVE.L	9C30,-(A7)*/
/*3DF8	BRA.L	3EB4*/
	switch(e9c30)
	{
	case 0xf0:
	case 0xf1:
/*3DFC	JSR	54DA*/
			f54da();
/*3E00	MOVE.L	24CC,D0*/
/*3E06	SUBQ.L	#1,D0*/
/*3E08	ASL.L	#4,D0*/
/*3E0A	LEA	AAB4,A0*/
/*3E10	ADDA.L	D0,A0*/
/*3E12	MOVE.L	#1,-(A7)*/
/*3E18	MOVE.L	1CAC@_psize@,-(A7)*/
/*3E1E	MOVE.L	A0,-(A7)*/
/*3E20	JSR	8E22*/
/*3E26	LEA	C(A7),A7*/
/*3E2A	MOVE.L	D0,FFD0(A6)*/
			lffd0=f8e22(&stack[stackheight-1],lookahead,1);
/*3E2E	JSR	752A*/
			f752a();
/*3E34	MOVE.L	9C30,-(A7)*/
/*3E3A	JSR	4EE4*/
/*3E3E	ADDQ.L	#4,A7*/
			f4ee4(e9c30);
/*3E40	JSR	5274*/
			f5274();
/*3E44	PEA	9D44*/
/*3E4A	PEA	1128@"%s:"@*/
/*3E50	MOVE.L	A0D8,-(A7)*/
/*3E56	JSR	9418*/
/*3E5C	LEA	C(A7),A7*/
			fprintf(ostream,"%s:",e9d44);
/*3E60	BRA.L	48D0*/
			break;
	case 0xf2:
	case 0xf3:
	case 0xf4:
/*3E64	MOVE.L	9C30,-(A7)*/
/*3E6A	JSR	4EE4*/
/*3E6E	ADDQ.L	#4,A7*/
			f4ee4(e9c30);
/*3E70	JSR	5542*/
			f5542();
/*3E74	BRA.L	48D0*/
			break;
	case -1:
/*3E78	JSR	54DA*/
			f54da();
/*3E7C	MOVE.L	#0,-(A7)*/
/*3E82	JSR	7C00*/
/*3E88	ADDQ.L	#4,A7*/
			f7c00(0);
/*3E8A	JSR	6116*/
			f6116();
/*3E90	MOVE.L	#0,-(A7)*/
/*3E96	JSR	A9D0*/
/*3E9C	ADDQ.L	#4,A7*/
			exit(0);
	default:
/*3E9E	MOVE.L	9C30,-(A7)*/
/*3EA4	PEA	1130@"Unknown opcode %d"@*/
/*3EAA	JSR	922E*/
/*3EB0	ADDQ.L	#8,A7*/
			error("Unknown opcode %d",e9c30);
/*3EB2	BRA.S	3EC2*/
/*3EB4	LEA	1144,A0*/
/*3EBA	MOVE.L	(A7)+,D0*/
/*3EBC	JMP	AB0C*/
	case 0x96:
			switch(emopcode)
			{
/*3EC2	MOVE.L	9C34@_emopcode@,-(A7)*/
/*3EC8	BRA.L	48C2*/
			case EM_HOL:
/*3ECC	ADDQ.L	#1,F3C*/
					e0f3c++;
/*3ED2	MOVE.L	F3C,-(A7)*/
/*3ED8	PEA	1184@"hol%d"@*/
/*3EDE	PEA	9E44*/
/*3EE4	JSR	9460*/
/*3EEA	LEA	C(A7),A7*/
					sprintf(labstr,"hol%d",e0f3c);
			case EM_BSS:
/*3EEE	MOVE.L	#60,-(A7)*/
/*3EF4	JSR	48D8*/
/*3EF8	ADDQ.L	#4,A7*/
					emgetchknum(0x0060);
/*3EFA	MOVE.L	9C3C,D5*/
					d5=e9c3c;
/*3F00	MOVE.L	#3FFF,-(A7)*/
/*3F06	JSR	48D8*/
/*3F0A	ADDQ.L	#4,A7*/
/*3F0C	MOVE.L	D0,D7*/
					d7=emgetchknum(0x3fff);
/*3F0E	MOVE.L	9C3C,D6*/
					d6=e9c3c;
/*3F14	MOVE.L	#60,-(A7)*/
/*3F1A	JSR	48D8*/
/*3F1E	ADDQ.L	#4,A7*/
					emgetchknum(0x0060);
/*3F20	MOVE.L	9C3C,D4*/
					d4=e9c3c;
/*3F26	MOVE.L	D6,9C3C*/
					e9c3c=d6;
/*3F2C	MOVE.L	D4,-(A7)*/
/*3F2E	MOVE.L	D7,-(A7)*/
/*3F30	MOVE.L	D5,-(A7)*/
/*3F32	JSR	52CC*/
/*3F36	LEA	C(A7),A7*/
					f52cc(d5,d7,d4);
/*3F3A	BRA.L	48D0*/
					break;
			case EM_CON:
/*3F3E	MOVE.L	#1,-(A7)*/
/*3F44	JSR	54F2*/
/*3F48	ADDQ.L	#4,A7*/
					f54f2(1);
/*3F4A	JSR	559A*/
					f559a();
/*3F4E	MOVE.L	#3FFF,-(A7)*/
/*3F54	JSR	48D8*/
/*3F58	ADDQ.L	#4,A7*/
/*3F5A	MOVE.L	D0,-(A7)*/
/*3F5C	JSR	5392*/
/*3F60	ADDQ.L	#4,A7*/
					f5392(emgetchknum(0x3fff));
					for (;;)
					{
/*3F62	MOVE.L	#BFFF,-(A7)*/
/*3F68	JSR	48D8*/
/*3F6C	ADDQ.L	#4,A7*/
/*3F6E	MOVE.L	D0,D7*/
						d7=emgetchknum(0xbfff);
/*3F70	CMPI.L	#FF,D7*/
/*3F76	BEQ.L	48D0*/
						if (d7==255)
							break;
/*3F7A	MOVE.L	D7,-(A7)*/
/*3F7C	JSR	5392*/
/*3F80	ADDQ.L	#4,A7*/
						f5392(d7);
/*3F82	BRA.S	3F62*/
					}
					break;
			case EM_ROM:
/*3F84	MOVE.L	#2,-(A7)*/
/*3F8A	JSR	54F2*/
/*3F8E	ADDQ.L	#4,A7*/
					f54f2(2);
/*3F90	JSR	55F6*/
					f55f6();
/*3F94	CLR.L	FFDC(A6)*/
					lffdc=0;
/*3F98	MOVEQ	#0,D3*/
					d3=0;
/*3F9A	MOVE.L	#1,FFD8(A6)*/
					lffd8=1;
/*3FA2	MOVE.L	#3FFF,-(A7)*/
/*3FA8	JSR	48D8*/
/*3FAC	ADDQ.L	#4,A7*/
/*3FAE	MOVE.L	D0,D7*/
					d7=emgetchknum(0x3fff);
					while (d7!=255)
					{
/*3FB0	CMPI.L	#FF,D7*/
/*3FB6	BEQ.S	4004*/
/*3FB8	CMPI.L	#F5,D7*/
/*3FBE	BNE.S	3FDE*/
/*3FC0	CMPI.L	#3,FFDC(A6)*/
/*3FC8	BGE.S	3FDE*/
						if (d7==0xf5 && lffdc<3)
						{
/*3FCA	MOVE.L	FFDC(A6),D0*/
/*3FCE	ASL.L	#2,D0*/
/*3FD0	LEA	E0(A6,D0.L),A0*/
/*3FD4	MOVE.L	9C3C,(A0)*/
							lffe0[lffdc]=e9c3c;
/*3FDA	OR.L	FFD8(A6),D3*/				d3|=lffd8;
						}
/*3FDE	ADDQ.L	#1,FFDC(A6)*/
						lffdc++;
/*3FE2	MOVE.L	FFD8(A6),D0*/
/*3FE6	ASL.L	#1,D0*/
/*3FE8	MOVE.L	D0,FFD8(A6)*/
						lffd8<<=1;
/*3FEC	MOVE.L	D7,-(A7)*/
/*3FEE	JSR	5392*/
/*3FF2	ADDQ.L	#4,A7*/
						f5392(d7);
/*3FF4	MOVE.L	#BFFF,-(A7)*/
/*3FFA	JSR	48D8*/
/*3FFE	ADDQ.L	#4,A7*/
/*4000	MOVE.L	D0,D7*/
						d7=emgetchknum(0xbfff);
/*4002	BRA.S	3FB0*/
					}
/*4004	TST.L	D3*/
/*4006	BEQ.S	401E*/
					if (d3!=0)
					{
/*4008	MOVE.L	D3,FFEC(A6)*/
						lffec=d3;
/*400C	PEA	FFE0(A6)*/
/*4010	PEA	9E44*/
/*4016	JSR	66C0*/
/*401C	ADDQ.L	#8,A7*/
						f66c0(labstr,lffe0);
					}
/*401E	MOVE.B	#0,9E44*/
					labstr[0]=0;
/*4026	BRA.L	48D0*/
					break;
			case EM_MES:
/*402A	MOVE.L	#20,-(A7)*/
/*4030	JSR	48D8*/
/*4034	ADDQ.L	#4,A7*/
					emgetchknum(32);
/*4036	CMPI.L	#2,9C3C*/
/*4040	BNE.L	40B8*/
					if (e9c3c==2)
					{
/*4044	MOVE.L	#20,-(A7)*/
/*404A	JSR	48D8*/
/*404E	ADDQ.L	#4,A7*/
						emgetchknum(32);
/*4050	CMPI.L	#4,9C3C*/
/*405A	BEQ.S	406A*/
						if (e9c3c!=4)
						{
/*405C	PEA	118C@"bad word size"@*/
/*4062	JSR	92AA*/
/*4068	ADDQ.L	#4,A7*/
							f92aa("bad word size");
						}
/*406A	MOVE.L	#20,-(A7)*/
/*4070	JSR	48D8*/
/*4074	ADDQ.L	#4,A7*/
						emgetchknum(32);
/*4076	CMPI.L	#4,9C3C*/
/*4080	BEQ.S	4090*/
						if (e9c3c!=4)
						{
/*4082	PEA	119C@"bad pinter size"@*/
/*4088	JSR	92AA*/
/*408E	ADDQ.L	#4,A7*/
							f92aa("bad pointer size");
						}
/*4090	MOVE.L	#BFFF,-(A7)*/
/*4096	JSR	48D8*/
/*409A	ADDQ.L	#4,A7*/
/*409C	CMPI.L	#FF,D0*/
/*40A2	BEQ.L	48D0*/
						if (emgetchknum(0xbfff)!=255)
						{
/*40A6	PEA	11B0@"too many parameters"@*/
/*40AC	JSR	92AA*/
/*40B2	ADDQ.L	#4,A7*/
							f92aa("too many parameters");
						}
/*40B4	BRA.L	48D0*/
						break;
					}
/*40B8	CMPI.L	#20,9C3C*/
/*40C2	BNE.L	460E*/
					if (e9c3c==32)
					{
/*40C6	MOVE.B	#0,9C44*/
						e9c44[0]=0;
/*40CE	MOVE.W	#0,A054*/
						ea054=0;
/*40D6	CLR.L	A058*/
						ea058=0;
/*40DC	MOVE.L	#20,-(A7)*/
/*40E2	JSR	48D8*/
/*40E6	ADDQ.L	#4,A7*/
						emgetchknum(20);
/*40E8	MOVE.W	9C3E,A050*/
						ea050=e9c3c;
/*40F2	CLR.L	-(A7)*/
/*40F4	MOVE.W	A050,2(A7)*/
/*40FC	BRA.L	45D8*/
						switch(ea050)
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
/*4100	MOVE.L	#400,-(A7)*/
/*4106	JSR	48D8*/
/*410A	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*410C	MOVE.L	#20,-(A7)*/
/*4112	JSR	48D8*/
/*4116	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*4118	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*4122	MOVE.L	#20,-(A7)*/
/*4128	JSR	48D8*/
/*412C	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*412E	MOVE.L	9C3C,A058*/
								ea058=e9c3c;
/*4138	JSR	5002*/
								f5002();
/*413C	BRA.L	45E6*/
								break;
						case sdc_par:
/*4140	MOVE.L	#400,-(A7)*/
/*4146	JSR	48D8*/
/*414A	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*414C	MOVE.L	#20,-(A7)*/
/*4152	JSR	48D8*/
/*4156	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*4158	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*4162	MOVE.L	#20,-(A7)*/
/*4168	JSR	48D8*/
/*416C	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*416E	TST.L	9C3C*/
/*4174	BLT.S	417C*/
								if (e9c3c>=0)
								{
/*4176	ADDQ.L	#8,9C3C*/
									e9c3c+=8;
								}
/*417C	MOVE.L	A058,D0*/
/*4182	OR.L	9C3C,D0*/
/*4188	MOVE.L	D0,A058*/
								ea058|=e9c3c;
/*418E	MOVE.L	#20,-(A7)*/
/*4194	JSR	48D8*/
/*4198	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*419A	MOVEQ	#10,D0*/
/*419C	MOVE.L	9C3C,D1*/
/*41A2	ASL.L	D0,D1*/
/*41A4	OR.L	A058,D1*/
/*41AA	MOVE.L	D1,A058*/
								ea058|=e9c3c<<16;
/*41B0	JSR	5002*/
								f5002();
/*41B4	BRA.L	45E6*/
								break;
						case sdc_pro:
/*41B8	MOVE.L	#400,-(A7)*/
/*41BE	JSR	48D8*/
/*41C2	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*41C4	JSR	5170*/
								f5170();
/*41C8	MOVE.L	#200,-(A7)*/
/*41CE	JSR	50EC*/
/*41D2	ADDQ.L	#4,A7*/
								f50ec(0x200);
/*41D4	MOVE.L	#20,-(A7)*/
/*41DA	JSR	48D8*/
/*41DE	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*41E0	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*41EA	PEA	9F4C*/
/*41F0	JSR	5078*/
/*41F4	ADDQ.L	#4,A7*/
								f5078(e9f4c);
/*41F6	BRA.L	45E6*/
								break;
						case sdc_bop:
/*41FA	MOVE.L	#20,-(A7)*/
/*4200	JSR	48D8*/
/*4204	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*4206	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*4210	MOVE.L	#20,-(A7)*/
/*4216	JSR	48D8*/
/*421A	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*421C	MOVE.L	9C3C,A058*/
								ea058=e9c3c;
/*4226	JSR	5002*/
								f5002();
/*422A	MOVEQ	#1,D0*/
/*422C	CMP.W	A054,D0*/
/*4232	BEQ.S	4240*/
/*4234	MOVEQ	#8,D0*/
/*4236	CMP.W	A054,D0*/
/*423C	BNE.L	45E6*/
								if (ea054==1 || ea054==8)
								{
/*4240	MOVE.W	#1,F38*/
									e0f38=1;
								}
/*4248	BRA.L	45E6*/
								break;
						case sdc_cnf:
						case sdc_pcn:
/*424C	MOVE.L	#20,-(A7)*/
/*4252	JSR	48D8*/
/*4256	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*4258	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*4262	MOVE.L	#20,-(A7)*/
/*4268	JSR	48D8*/
/*426C	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*426E	MOVE.L	9C3C,A058*/
								ea058=e9c3c;
/*4278	JSR	5002*/
								f5002();
/*427C	BRA.L	45E6*/
								break;
						case sdc_eop:
/*4280	MOVE.L	#20,-(A7)*/
/*4286	JSR	48D8*/
/*428A	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*428C	MOVE.L	9C3C,A058*/
								ea058=e9c3c;
/*4296	MOVE.L	A058,9F48*/
								e9f48=ea058;
/*42A0	TST.W	F38*/
/*42A6	BEQ.L	45E6*/
								if (e0f38!=0)
								{
/*42AA	JSR	51AC*/
									f51ac();
/*42AE	MOVE.W	#0,F38*/
									e0f38=0;
								}
/*42B6	BRA.L	45E6*/
								break;
						case sdc_exv:
						case sdc_loc:
						case sdc_esc:
						case sdc_gsc:
						case sdc_und:
/*42BA	MOVE.L	#400,-(A7)*/
/*42C0	JSR	48D8*/
/*42C4	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*42C6	JSR	5170*/
								f5170();
/*42CA	MOVE.L	#20,-(A7)*/
/*42D0	JSR	48D8*/
/*42D4	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*42D6	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*42E0	MOVE.L	#10,-(A7)*/
/*42E6	JSR	50EC*/
/*42EA	ADDQ.L	#4,A7*/
								f50ec(16);
/*42EC	PEA	9F4C*/
/*42F2	JSR	5078*/
/*42F6	ADDQ.L	#4,A7*/
								f5078(e9f4c);
/*42F8	BRA.L	45E6*/
								break;
						case sdc_arr:
						case sdc_fty:
						case sdc_set:
						case sdc_sim:
						case sdc_pft:
						case sdc_pka:
						case sdc_pst:
/*42FC	MOVE.L	#400,-(A7)*/
/*4302	JSR	48D8*/
/*4306	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*4308	MOVE.L	#20,-(A7)*/
/*430E	JSR	48D8*/
/*4312	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*4314	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*431E	MOVE.L	#20,-(A7)*/
/*4324	JSR	48D8*/
/*4328	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*432A	MOVE.L	9C3C,A058*/
								ea058=e9c3c;
/*4334	MOVEQ	#10,D0*/
/*4336	MOVE.L	A058,D1*/
/*433C	ASL.L	D0,D1*/
/*433E	MOVE.L	D1,A058*/
								ea058<<=16;
/*4344	MOVE.L	#20,-(A7)*/
/*434A	JSR	48D8*/
/*434E	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*4350	MOVE.L	A058,D0*/
/*4356	OR.L	9C3C,D0*/
/*435C	MOVE.L	D0,A058*/
								ea058|=e9c3c;
/*4362	JSR	5002*/
								f5002();
/*4366	BRA.L	45E6*/
								break;
						case sdc_enu:
						case sdc_pps:
						case sdc_rec:
						case sdc_uni:
						case sdc_prt:
/*436A	MOVE.L	#400,-(A7)*/
/*4370	JSR	48D8*/
/*4374	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*4376	MOVE.L	#20,-(A7)*/
/*437C	JSR	48D8*/
/*4380	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*4382	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*438C	JSR	5002*/
								f5002();
/*4390	BRA.L	45E6*/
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
/*4394	MOVE.L	#20,-(A7)*/
/*439A	JSR	48D8*/
/*439E	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*43A0	MOVE.L	9C3C,A058*/
								ea058=e9c3c;
/*43AA	JSR	5002*/
								f5002();
/*43AE	BRA.L	45E6*/
								break;
						case sdc_eod:
/*43B2	JSR	795C*/
								f795c();
						case sdc_evp:
						case sdc_eov:
						case sdc_eps:
/*43B8	JSR	5002*/
								f5002();
/*43BC	BRA.L	45E6*/
								break;
						case sdc_sta:
						case sdc_lsc:
						case sdc_nrc:
						case sdc_rsc:
/*43C0	MOVE.L	#400,-(A7)*/
/*43C6	JSR	48D8*/
/*43CA	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*43CC	MOVE.L	#20,-(A7)*/
/*43D2	JSR	48D8*/
/*43D6	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*43D8	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*43E2	MOVE.L	#C,-(A7)*/
/*43E8	JSR	50EC*/
/*43EC	ADDQ.L	#4,A7*/
								f50ec(12);
/*43EE	PEA	9C44*/
/*43F4	JSR	5078*/
/*43F8	ADDQ.L	#4,A7*/
								f5078(e9c44);
/*43FA	BRA.L	45E6*/
								break;
						case sdc_lab:
/*43FE	MOVE.L	#400,-(A7)*/
/*4404	JSR	48D8*/
/*4408	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*440A	MOVE.L	#3,-(A7)*/
/*4410	JSR	48D8*/
/*4414	ADDQ.L	#4,A7*/
								emgetchknum(3);
/*4416	MOVEQ	#10,D0*/
/*4418	MOVE.L	9C3C,D1*/
/*441E	ASL.L	D0,D1*/
/*4420	MOVEQ	#10,D0*/
/*4422	ASR.L	D0,D1*/
/*4424	EXT.L	D1*/
/*4426	MOVE.L	D1,-(A7)*/
/*4428	PEA	9C44*/
/*442E	JSR	6880*/
/*4434	ADDQ.L	#8,A7*/
								f6880(e9c44,(short)e9c3c);
/*4436	BRA.L	45E6*/
								break;
						case sdc_fln:
/*443A	MOVE.L	#400,-(A7)*/
/*4440	JSR	48D8*/
/*4444	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*4446	MOVE.L	#C,-(A7)*/
/*444C	JSR	50EC*/
/*4450	ADDQ.L	#4,A7*/
								f50ec(12);
/*4452	PEA	9D44*/
/*4458	JSR	6780*/
/*445E	ADDQ.L	#4,A7*/
/*4460	MOVE.W	D0,A054*/
								ea054=f6780(e9d44);
/*4466	JSR	5002*/
								f5002();
/*446A	BRA.L	45E6*/
								break;
						case sdc_pat:
/*446E	MOVE.L	#400,-(A7)*/
/*4474	JSR	48D8*/
/*4478	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*447A	MOVE.L	#20,-(A7)*/
/*4480	JSR	48D8*/
/*4484	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*4486	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*4490	MOVE.L	#20,-(A7)*/
/*4496	JSR	48D8*/
/*449A	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*449C	MOVEQ	#10,D0*/
/*449E	MOVE.L	9C3C,D1*/
/*44A4	ASL.L	D0,D1*/
/*44A6	MOVE.L	D1,A058*/
								ea058=e9c3c<<16;
/*44AC	JSR	5002*/
								f5002();
/*44B0	BRA.L	45E6*/
								break;
						case sdc_bod:
/*44B4	MOVE.W	#1,F34*/
								e0f34=1;
/*44BC	MOVE.L	#400,-(A7)*/
/*44C2	JSR	48D8*/
/*44C6	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*44C8	MOVE.L	#20,-(A7)*/
/*44CE	JSR	48D8*/
/*44D2	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*44D4	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*44DE	MOVE.L	#20,-(A7)*/
/*44E4	JSR	48D8*/
/*44E8	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*44EA	MOVE.L	9C3C,A058*/
								ea058=e9c3c;
/*44F4	JSR	5002*/
								f5002();
/*44F8	BRA.L	45E6*/
								break;
						case sdc_bit:
/*44FC	MOVE.L	#20,-(A7)*/
/*4502	JSR	48D8*/
/*4506	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*4508	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*4512	MOVE.L	#20,-(A7)*/
/*4518	JSR	48D8*/
/*451C	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*451E	MOVE.L	9C3C,A058*/
								ea058=e9c3c;
/*4528	MOVEQ	#10,D0*/
/*452A	MOVE.L	A058,D1*/
/*4530	ASL.L	D0,D1*/
/*4532	MOVE.L	D1,A058*/
								ea058<<=16;
/*4538	MOVE.L	#20,-(A7)*/
/*453E	JSR	48D8*/
/*4542	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*4544	MOVE.L	A058,D0*/
/*454A	OR.L	9C3C,D0*/
/*4550	MOVE.L	D0,A058*/
								ea058|=e9c3c;
/*4556	JSR	5002*/
								f5002();
/*455A	BRA.L	45E6*/
								break;
						case sdc_lby:
						case sdc_uby:
/*455E	MOVE.L	#400,-(A7)*/
/*4564	JSR	48D8*/
/*4568	ADDQ.L	#4,A7*/
								emgetchknum(0x400);
/*456A	MOVE.L	#20,-(A7)*/
/*4570	JSR	48D8*/
/*4574	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*4576	MOVE.W	9C3E,A054*/
								ea054=e9c3c;
/*4580	MOVE.L	#20,-(A7)*/
/*4586	JSR	48D8*/
/*458A	ADDQ.L	#4,A7*/
								emgetchknum(0x20);
/*458C	MOVE.L	9C3C,A058*/
								ea058=e9c3c;
/*4596	ADDQ.L	#8,9C3C*/
								e9c3c+=8;
/*459C	JSR	5002*/
								f5002();
/*45A0	BRA.S	45E6*/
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
/*45A2	CLR.L	-(A7)*/
/*45A4	MOVE.W	A050,2(A7)*/
/*45AC	PEA	11C4@"Warning: unknown symbol class number %d; mes*/
/*45B2	PEA	98D4*/
/*45B8	JSR	9418*/
/*45BE	LEA	C(A7),A7*/
								fprintf(stderr,
								"Warning: unknown symbol class number %d; mes 32 ignored\n",ea050);
/*45C2	MOVE.L	#BFFF,-(A7)*/
/*45C8	JSR	48D8*/
/*45CC	ADDQ.L	#4,A7*/
/*45CE	CMPI.L	#FF,D0*/
/*45D4	BNE.S	45C2*/
								while (emgetchknum(0xbfff)!=255)
									;
/*45D6	BRA.S	45E6*/
								break;
/*45D8	LEA	1200,A0*/
/*45DE	MOVE.L	(A7)+,D0*/
/*45E0	JMP	AAE4*/
						} /* end switch */
/*45E6	MOVE.L	#BFFF,-(A7)*/
/*45EC	JSR	48D8*/
/*45F0	ADDQ.L	#4,A7*/
/*45F2	CMPI.L	#FF,D0*/
/*45F8	BEQ.L	48D0*/
						if (emgetchknum(0xbfff)!=255)
						{
/*45FC	PEA	1350@"too many arguments in symbolic debug message"@*/
/*4602	JSR	92AA*/
/*4608	ADDQ.L	#4,A7*/
							f92aa("too many arguments in symbolic debug message");
						}
/*460A	BRA.L	48D0*/
						break;
					}
/*460E	CMPI.L	#B,9C3C*/
/*4618	BNE.S	4654*/
					if (e9c3c==11)
					{
/*461A	MOVE.L	#8000,-(A7)*/
/*4620	JSR	48D8*/
/*4624	ADDQ.L	#4,A7*/
						emgetchknum(0x8000);
/*4626	TST.L	F54*/
/*462C	BNE.S	463C*/
						if (e0f54==0)
						{
/*462E	PEA	1380@"mes*/
/*4634	JSR	922E*/
/*463A	ADDQ.L	#4,A7*/
							error("mes 2 not allowed here");
						}
/*463C	MOVE.L	#1,-(A7)*/
/*4642	JSR	79E8*/
/*4648	ADDQ.L	#4,A7*/
						f79e8(1);
/*464A	CLR.L	F54*/
						e0f54=0;
/*4650	BRA.L	48D0*/
						break;
					}
/*4654	CMPI.L	#3,9C3C*/
/*465E	BNE.L	476C*/
					if (e9c3c==3)
					{
/*4662	TST.L	F54*/
/*4668	BNE.S	4678*/
						if (e0f54==0)
						{
/*466A	PEA	1398@"mes*/
/*4670	JSR	922E*/
/*4676	ADDQ.L	#4,A7*/
							error("mes 3 not allowed here");
						}
/*4678	MOVE.L	#8020,-(A7)*/
/*467E	JSR	48D8*/
/*4682	ADDQ.L	#4,A7*/
/*4684	CMPI.L	#FF,D0*/
/*468A	BNE.S	46A4*/
						if (emgetchknum(0x8020)==255)
						{
/*468C	MOVE.L	#0,-(A7)*/
/*4692	JSR	79E8*/
/*4698	ADDQ.L	#4,A7*/
							f79e8(0);
/*469A	CLR.L	F54*/
							e0f54=0;
/*46A0	BRA.L	48D0*/
							break;
						}
/*46A4	MOVE.L	9C3C,FFCC(A6)*/
						lffcc=e9c3c;
/*46AC	TST.L	FFCC(A6)*/
/*46B0	BLT.S	46B6*/
						if (lffcc>=0)
						{
/*46B2	ADDQ.L	#8,FFCC(A6)*/
							lffcc+=8;
						}
/*46B6	MOVE.L	#20,-(A7)*/
/*46BC	JSR	48D8*/
/*46C0	ADDQ.L	#4,A7*/
						emgetchknum(0x20);
/*46C2	MOVE.L	9C3C,FFC8(A6)*/
						lffc8=e9c3c;
/*46CA	MOVE.L	#20,-(A7)*/
/*46D0	JSR	48D8*/
/*46D4	ADDQ.L	#4,A7*/
						emgetchknum(0x20);
/*46D6	MOVE.L	9C3C,FFC4(A6)*/
						lffc4=e9c3c;
/*46DE	TST.L	FFC4(A6)*/
/*46E2	BLT.S	46EE*/
/*46E4	CMPI.L	#3,FFC4(A6)*/
/*46EC	BLE.S	46FC*/
						if (lffc4<0 || lffc4>3)
						{
/*46EE	PEA	13B0@"Bad type in register message"@*/
/*46F4	JSR	92AA*/
/*46FA	ADDQ.L	#4,A7*/
							error("Bad type in register message");
						}
/*46FC	MOVE.L	#8020,-(A7)*/
/*4702	JSR	48D8*/
/*4706	ADDQ.L	#4,A7*/
/*4708	CMPI.L	#FF,D0*/
/*470E	BNE.S	4716*/
						if (emgetchknum(0x8020)==255)
						{
/*4710	CLR.L	FFC0(A6)*/
							lffc0=0;
/*4714	BRA.S	4740*/
						}
						else
						{
/*4716	MOVE.L	9C3C,FFC0(A6)*/
							lffc0=e9c3c;
/*471E	MOVE.L	#BFFF,-(A7)*/
/*4724	JSR	48D8*/
/*4728	ADDQ.L	#4,A7*/
/*472A	CMPI.L	#FF,D0*/
/*4730	BEQ.S	4740*/
							if (emgetchknum(0xbfff)!=255)
							{
/*4732	PEA	13D0@"too many parameters"@*/
/*4738	JSR	92AA*/
/*473E	ADDQ.L	#4,A7*/
								error("too many parameters");
							}
						}
/*4740	MOVE.L	FFC4(A6),-(A7)*/
/*4744	MOVE.L	FFC0(A6),-(A7)*/
/*4748	MOVE.L	FFC4(A6),-(A7)*/
/*474C	MOVE.L	FFC8(A6),-(A7)*/
/*4750	MOVE.L	FFCC(A6),-(A7)*/
/*4754	JSR	7740*/
/*475A	LEA	10(A7),A7*/
/*475E	MOVE.L	D0,-(A7)*/
/*4760	JSR	778A*/
/*4766	ADDQ.L	#8,A7*/
						f778a(f7740(lffcc,lffc8,lffc4,lffc0),lffc4);
/*4768	BRA.L	48D0*/
						break;
					}
/*476C	MOVE.L	9C3C,-(A7)*/
/*4772	JSR	5FEA*/
/*4776	ADDQ.L	#4,A7*/
					f5fea(e9c3c);
/*4778	BRA.L	48D0*/
					break;
			case EM_EXA:
/*477C	MOVE.L	#1C,-(A7)*/
/*4782	JSR	48D8*/
/*4786	ADDQ.L	#4,A7*/
/*4788	MOVE.L	D0,-(A7)*/
/*478A	JSR	4EE4*/
/*478E	ADDQ.L	#4,A7*/
					f4ee4(emgetchknum(0x1c));
/*4790	PEA	9D44*/
/*4796	PEA	13E4@".extern %s"@*/
/*479C	MOVE.L	A0D8,-(A7)*/
/*47A2	JSR	9418*/
/*47A8	LEA	C(A7),A7*/
					fprintf(ostream,".extern %s",e9d44);
/*47AC	BRA.L	48D0*/
					break;
			case EM_INA:
/*47B0	MOVE.L	#1C,-(A7)*/
/*47B6	JSR	48D8*/
/*47BA	ADDQ.L	#4,A7*/
/*47BC	MOVE.L	D0,-(A7)*/
/*47BE	JSR	4EE4*/
/*47C2	ADDQ.L	#4,A7*/
					f4ee4(emgetchknum(0x1c));
/*47C4	BRA.L	48D0*/
					break;
			case EM_EXP:
/*47C8	MOVE.L	#200,-(A7)*/
/*47CE	JSR	48D8*/
/*47D2	ADDQ.L	#4,A7*/
/*47D4	MOVE.L	D0,-(A7)*/
/*47D6	JSR	4EE4*/
/*47DA	ADDQ.L	#4,A7*/
					f4ee4(emgetchknum(0x200));
/*47DC	PEA	9D44*/
/*47E2	PEA	13F0@".extern %s"@*/
/*47E8	MOVE.L	A0D8,-(A7)*/
/*47EE	JSR	9418*/
/*47F4	LEA	C(A7),A7*/
					fprintf(ostream,".extern %s",e9d44);
/*47F8	BRA.L	48D0*/
					break;
			case EM_INP:
/*47FC	MOVE.L	#200,-(A7)*/
/*4802	JSR	48D8*/
/*4806	ADDQ.L	#4,A7*/
/*4808	MOVE.L	D0,-(A7)*/
/*480A	JSR	4EE4*/
/*480E	ADDQ.L	#4,A7*/
					f4ee4(emgetchknum(0x200));
/*4810	BRA.L	48D0*/
					break;
			case EM_PRO:
/*4814	MOVE.L	#0,-(A7)*/
/*481A	JSR	54F2*/
/*481E	ADDQ.L	#4,A7*/
					f54f2(0);
/*4820	ADDQ.L	#1,F40*/
					e0f40++;
/*4826	MOVE.L	#200,-(A7)*/
/*482C	JSR	48D8*/
/*4830	ADDQ.L	#4,A7*/
/*4832	MOVE.L	D0,-(A7)*/
/*4834	JSR	4EE4*/
/*4838	ADDQ.L	#4,A7*/
					f4ee4(emgetchknum(0x200));
/*483A	PEA	9D44*/
/*4840	PEA	13FC@"%s:"@*/
/*4846	MOVE.L	A0D8,-(A7)*/
/*484C	JSR	9418*/
/*4852	LEA	C(A7),A7*/
					fprintf(ostream,"%s: ",e9d44);
/*4856	MOVE.L	#60,-(A7)*/
/*485C	JSR	48D8*/
/*4860	ADDQ.L	#4,A7*/
					emgetchknum(0x60);
/*4862	MOVE.L	9C3C,-(A7)*/
/*4868	JSR	5A94*/
/*486C	ADDQ.L	#4,A7*/
					f5a94(e9c3c);
/*486E	ADDQ.L	#1,F54*/
					e0f54++;
/*4874	BRA.S	48D0*/
					break;
			case EM_END:
/*4876	MOVE.L	#8060,-(A7)*/
/*487C	JSR	48D8*/
/*4880	ADDQ.L	#4,A7*/
					emgetchknum(0x8060);
/*4882	JSR	752A*/
					f752a();
/*4888	JSR	7B3E*/
					f7b3e();
/*488E	JSR	6116*/
					f6116();
/*4894	TST.W	F34*/
/*489A	BEQ.S	48D0*/
					if (e0f34!=0)
					{
/*489C	JSR	54DA*/
						f54da();
/*48A0	JSR	51AC*/
						f51ac();
/*48A4	JSR	6930*/
						f6930();
					}
/*48AA	BRA.S	48D0*/
					break;
			default:
			case EM_EXC:
/*48AC	MOVE.L	9C30,-(A7)*/
/*48B2	PEA	1404@"No table entry for %d"@*/
/*48B8	JSR	922E*/
/*48BE	ADDQ.L	#8,A7*/
					error("No tabel entry for %d",e9c30);
/*48C0	BRA.S	48D0*/
					break;
/*48C2	LEA	141C,A0*/
/*48C8	MOVE.L	(A7)+,D0*/
/*48CA	JMP	AAE4*/
			} /* end switch 2 */
	} /* end switch 1 */
/*48D0	MOVEM.L	(A7)+,D3/D4/D5/D6/D7*/
/*48D4	UNLK	A6*/
/*48D6	RTS*/
}
