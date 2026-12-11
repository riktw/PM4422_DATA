#include <stdio.h>

/*Aanroep	vanuit	main():	codegen(0,lookahead,1,0x7fff,0)*/

#define	assert(s)	f932c(s,__FILE__,__LINE__)
struct struct8
{
	int i0000,i0004;
};

struct struct16
{
	int i0000,i0004[3];
};

struct struct12
{
	int i_12_1;
	short s_12;
	char c_12[6]
};

struct struct20
{
	int i0000,i0004,i0008;
	char c000c[8];
};

struct struct32
{
	int i0000,i0004,i0008,i000c,i0010,i0014,i0018,i001c;
};

struct structx
{
	struct structx *p0000;
	int i0004[1];
};

struct struct1268
{
	int i0000;
	int nstruct16_1;
	struct struct16 s16_1[20];
	int nint;
	int i[3];
	int i0158;
	struct struct8 s8[5];
	struct struct32 s32[17];
	int nstruct16_2;
	struct struct16 s16_2[20];
	int i04e8,i04ec,i04f0,i04f4;
};


extern int *f90b0();
extern char *f71e2();
extern struct struct8 f2786();
struct structx *f3868();
extern int cglevel,debug,ead6c,e24d0,e24cc,eab14,ead70,eabf4[],e58d8[];
extern int e24d8;
extern char e24e4[],e4984[];
extern struct struct8 e4de8[];
extern struct struct12 e5f20[];

extern struct struct16 eaab4[],eac28[],*e24dc;

extern struct struct32 e4998[],e49d8[],**e8298[];
extern struct struct20 e4bb8[];
codegen(arg1,arg2,arg3,arg4,arg5)
char *arg1;
int arg2,arg3; unsigned int arg4; int arg5;
{
	int d3; unsigned int d4; int d5,d6,d7;
/*	int dfffc,dfff8;*/
	char *lfff4;
	int lfff0; unsigned int lffec,lffe8;
/*	int dffe4;*/
	int lffe0,lffdc,lffd8;
	int lff70[50];
	int lff08[26];
	struct struct1268 lfa10;
/*	int dfa0c;*/
	unsigned int lfa08; int lfa04;
/*	int df9fc[2];*/
	struct struct20 *lf9f8;
	int lf9f4;
/*	int df9f0;*/
	struct struct32 **lf9ec;
	struct struct16 lf9dc,lf9cc;
	int lf9c0[3],lf9bc,lf9b8,lf9b4;
/*	int df9b0;*/
	int lf9ac,lf9a8;
	struct struct8 lf9a0;
	int lf99c,lf998,lf994,lf990,lf98c,lf978[5],lf974;
	struct struct16 *lf964[4];
	int *lf954[4],lf944[4],*lf940;
/*	int df93c;*/
	struct struct16 lf8ec[5];
	int lf8e8,lf8e4,lf8e0,lf8dc; struct structx *lf8d8,*lf8d4,*lf8d0;
/*	struct struct16 **tf8cc;*/
	char *a3;
	struct struct16 *a4;

	struct struct32 *a2;

/*007C	_codegen:TST.B	F828(A7)*/
/*0080	LINK	A6,#F8CC*/
/*0084	MOVEM.L	A5/A4/A3/A2/D7/D6/D5/D4/D3,-(A7)*/
/*0088	MOVEA.L	8(A6),A5*/
/*008C	MOVEA.L	A5,A3*/
	a3=arg1;
/*008E	MOVEQ	#0,D6*/
	d6=0;
/*0090	CLR.L	F8E0(A6)*/
	lf8e0=0;
/*0094	ADDQ.L	#1,10*/
	cglevel++;
	if (debug)
		fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"Entering codegen");
I00ce:
/*00CE	MOVEQ	#0,D0*/
/*00D0	MOVE.B	(A5)+,D0*/
/*00D2	ANDI.L	#1F,D0*/
/*00D8	MOVE.L	D0,-(A7)*/
/*00DA	BRA.L	25FE*/
	switch(*arg1++&0x1f)
	{
	default:
		assert("FALSE");
	case 0:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"NEXTEM");
		ead6c=0;
		e24d0=0;
/*013A	TST.L	10(A6)*/
/*013E	BEQ.S	14A*/
		if (arg3!=0)
		{
/*0140	JSR	7CEC*/
/*0146	MOVEQ	#0,D6*/
			f7cec();
			d6=0;
		}
/*0148	BRA.S	152*/
/*014A	SUBQ.L	#1,C(A6)*/
/*014E	BLE.L	25F4*/
		else if (--arg2<=0)
			goto I25f4;
/*0152	CMPI.L	#D,24CC	000024CC*/
/*015C	BLE.S	178*/
		if (e24cc>13)
		{
/*015E	MOVE.L	10(A6),-(A7)*/
/*0162	MOVE.L	C(A6),-(A7)*/
/*0166	PEA	AB14*/
/*016C	JSR	8E22*/
/*0172	LEA	C(A7),A7*/
/*0176	ADD.L	D0,D6*/
			d6+=f8e22(&eab14,arg2,arg3);
		}
/*0178	MOVE.L	10(A6),-(A7)*/
/*017C	JSR	71E2*/
/*0182	ADDQ.L	#4,A7*/
/*0184	MOVE.L	D0,FFF4(A6)*/
		lfff4=f71e2(arg3);
/*0188	TST.L	FFF4(A6)*/
/*018C	BNE.S	1D6*/
		if (lfff4==0)
		{
/*018E	TST.L	10(A6)*/
/*0192	BEQ.L	25F4*/
			if (arg3==0)
				goto I25f4;
/*0196	SUBQ.L	#1,A5*/
			arg1--;
			if (debug)
				fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"pseudo");
/*01CC	JSR	3D96*/
			f3d96();
/*01D2	BRA.L	CE*/
			goto I00ce;
		}
/*01D6	JSR	75BC*/
		f75bc();
/*01DC	MOVE.L	FFF4(A6),-(A7)*/
/*01E0	ADDQ.L	#1,FFF4(A6)*/
/*01E4	MOVEA.L	(A7)+,A0*/
/*01E6	MOVEQ	#0,D0*/
/*01E8	MOVE.B	(A0),D0*/
/*01EA	MOVE.L	D0,FFF0(A6)*/
		lfff0= *lfff4++;
/*01EE	TST.L	FFF0(A6)*/
/*01F2	BLE.S	1FE*/
/*01F4	CMPI.L	#1A,FFF0(A6)	FFF0*/
/*01FC	BLE.S	21A*/
		if (lfff0<=0 || lfff0>26)
			assert("n>0 && n<=MAXRULE");
/*021A	CMPI.L	#1,FFF0(A6)	FFF0*/
/*0222	BLE.L	444*/
		if (lfff0>1)
		{
/*0226	MOVE.L	#7FFF,FFEC(A6)	FFEC*/
			lffec=0x7fff;
/*022E	CLR.L	FFDC(A6)*/
			lffdc=0;
			for (d7=0; d7<lfff0; d7++)
			{
/*0232	MOVEQ	#0,D7*/
/*0234	CMP.L	FFF0(A6),D7*/
/*0238	BGE.L	2F0*/
/*023C	MOVE.L	FFF4(A6),-(A7)*/
/*0240	ADDQ.L	#1,FFF4(A6)*/
/*0244	MOVEA.L	(A7)+,A0*/
/*0246	MOVEQ	#0,D0*/
/*0248	MOVE.B	(A0),D0*/
/*024A	MOVE.L	D0,FFE0(A6)*/
				lffe0= *lfff4++;
/*024E	CMPI.L	#80,FFE0(A6)	FFE0*/
/*0256	BLT.S	27C*/
				if (lffe0>=128)
				{
/*0258	MOVE.L	FFE0(A6),D0*/
/*025C	SUBI.L	#80,D0*/
/*0262	ASL.L	#8,D0*/
/*0264	MOVE.L	D0,-(A7)*/
/*0266	MOVE.L	FFF4(A6),-(A7)*/
/*026A	ADDQ.L	#1,FFF4(A6)*/
/*026E	MOVEA.L	(A7)+,A0*/
/*0270	MOVEQ	#0,D0*/
/*0272	MOVE.B	(A0),D0*/
/*0274	MOVE.L	(A7)+,D1*/
/*0276	OR.L	D1,D0*/
/*0278	MOVE.L	D0,FFE0(A6)*/
					lffe0=((lffe0-128)<<8)|*lfff4++;
				}
/*027C	MOVE.L	FFE0(A6),-(A7)*/
/*0280	JSR	89C0*/
/*0286	ADDQ.L	#4,A7*/
/*0288	MOVE.L	D0,FFE8(A6)*/
				lffe8=f89c0(lffe0);
				if (debug)
					fprintf(stderr,"distance of pos %d is %u\n",d7,lffe8);
/*02B0	MOVE.L	FFE8(A6),D0*/
/*02B4	CMP.L	FFEC(A6),D0*/
/*02B8	BHI.S	2EA*/
				if (lffe8<=lffec)
				{
/*02BA	MOVE.L	FFE8(A6),D0*/
/*02BE	CMP.L	FFEC(A6),D0*/
/*02C2	BCC.S	2D6*/
					if (lffe8<lffec)
					{
/*02C4	TST.L	FFE8(A6)*/
/*02C8	BEQ.L	484*/
						if (lffe8==0)
							goto I0484;
/*02CC	CLR.L	FFDC(A6)*/
						lffdc=0;
/*02D0	MOVE.L	FFE8(A6),FFEC(A6)*/
						lffec=lffe8;
					}
/*02D6	MOVE.L	FFDC(A6),D0*/
/*02DA	ASL.L	#2,D0*/
/*02DC	LEA	FF70(A6),A0*/
/*02E0	ADDA.L	D0,A0*/
/*02E2	MOVE.L	FFE0(A6),(A0)*/
					lff70[lffdc]=lffe0;
/*02E6	ADDQ.L	#1,FFDC(A6)*/
					lffdc++;
				}
/*02EA	ADDQ.L	#1,D7*/
/*02EC	BRA.L	234*/
			}
/*02F0	MOVE.L	FFEC(A6),D0*/
/*02F4	CMPI.L	#7FFF,D0*/
/*02FA	BCS.S	318*/
			if (lffec>=0x7fff)
				assert("mindistance<MAXINT");
/*0318	CMPI.L	#1,FFDC(A6)	FFDC*/
/*0320	BLE.L	43C*/
			if (lffdc>1)
			{
/*0324	PEA	FA10(A6)*/
/*0328	JSR	7FE4*/
/*032E	ADDQ.L	#4,A7*/
				f7fe4(&lfa10);
/*0330	MOVE.L	14(A6),D0*/
/*0334	SUB.L	D6,D0*/
/*0336	ADDQ.L	#1,D0*/
/*0338	MOVE.L	D0,D4*/
				d4=arg4-d6+1;
				for (d7=0; d7<lffdc; d7++)
				{
/*033A	MOVEQ	#0,D7*/
/*033C	CMP.L	FFDC(A6),D7*/
/*0340	BGE.L	3C8*/
/*0344	MOVE.L	D7,D0*/
/*0346	ASL.L	#2,D0*/
/*0348	LEA	FF70(A6),A0*/
/*034C	ADDA.L	D0,A0*/
/*034E	LEA	24E4,A1*/
/*0354	ADDA.L	(A0),A1*/
/*0356	MOVE.L	#0,-(A7)*/
/*035C	MOVE.L	D4,-(A7)*/
/*035E	MOVE.L	#0,-(A7)*/
/*0364	MOVE.L	C(A6),-(A7)*/
/*0368	MOVE.L	A1,-(A7)*/
/*036A	JSR	7C*/
/*036E	LEA	14(A7),A7*/
/*0372	MOVE.L	D0,FA08(A6)*/
					lfa08=codegen(&e24e4[lff70[d7]],arg2,0,d4,0);
					if (debug)
						fprintf(stderr,"mincost %u,cost %u,pos %d\n",d4,lfa08,d7);
/*039C	MOVE.L	FA08(A6),D0*/
/*03A0	CMP.L	D4,D0*/
/*03A2	BCC.S	3B6*/
					if (lfa08<d4)
					{
/*03A4	MOVE.L	FA08(A6),D4*/
						d4=lfa08;
/*03A8	MOVE.L	D7,D0*/
/*03AA	ASL.L	#2,D0*/
/*03AC	LEA	FF70(A6),A0*/
/*03B0	MOVE.L	0(A0,D0.L),FFE0(A6)*/
						lffe0=lff70[d7];
					}
/*03B6	PEA	FA10(A6)*/
/*03BA	JSR	80CE*/
/*03C0	ADDQ.L	#4,A7*/
					f80ce(&lfa10);
/*03C2	ADDQ.L	#1,D7*/
/*03C4	BRA.L	33C*/
				}
/*03C8	MOVE.L	D4,D0*/
/*03CA	ADD.L	D6,D0*/
/*03CC	CMP.L	14(A6),D0*/
/*03D0	BLS.L	484*/
				if (d4+d6<=arg4)
					goto I0484;
/*03D4	ADD.L	D4,D6*/
				d6+=d4;
/*03D6	MOVE.L	A3,-(A7)*/
/*03D8	PEA	0*/
/*03DE	MOVE.L	(A7)+,D0*/
/*03E0	MOVE.L	(A7)+,D1*/
/*03E2	CMP.L	D1,D0*/
/*03E4	BNE.S	402*/
				if (a3==0)
					assert("origcp!=startupcode");
				if (debug)
					fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*0438	BRA.L	25F4*/
				goto I25f4;
			}
/*043C	MOVE.L	FF70(A6),FFE0(A6)*/
			lffe0=lff70[0];
/*0442	BRA.S	484*/
		}
		else
		{
/*0444	MOVE.L	FFF4(A6),-(A7)*/
/*0448	ADDQ.L	#1,FFF4(A6)*/
/*044C	MOVEA.L	(A7)+,A0*/
/*044E	MOVEQ	#0,D0*/
/*0450	MOVE.B	(A0),D0*/
/*0452	MOVE.L	D0,FFE0(A6)*/
			lffe0= *lfff4++;
/*0456	CMPI.L	#80,FFE0(A6)	FFE0*/
/*045E	BLT.S	484*/
			if (lffe0>=128)
			{
/*0460	MOVE.L	FFE0(A6),D0*/
/*0464	SUBI.L	#80,D0*/
/*046A	ASL.L	#8,D0*/
/*046C	MOVE.L	D0,-(A7)*/
/*046E	MOVE.L	FFF4(A6),-(A7)*/
/*0472	ADDQ.L	#1,FFF4(A6)*/
/*0476	MOVEA.L	(A7)+,A0*/
/*0478	MOVEQ	#0,D0*/
/*047A	MOVE.B	(A0),D0*/
/*047C	MOVE.L	(A7)+,D1*/
/*047E	OR.L	D1,D0*/
/*0480	MOVE.L	D0,FFE0(A6)*/
				lffe0=((lffe0-128)<<8)|*lfff4++;
			}
		}
I0484:
/*0484	LEA	24E4,A0*/
/*048A	ADDA.L	FFE0(A6),A0*/
/*048E	MOVEA.L	A0,A5*/
		arg1= &e24e4[lffe0];
/*0490	BRA.L	CE*/
		goto I00ce;
	case 16:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"COERC");
/*04C8	MOVE.L	#1,AD6C	0000AD6C*/
		ead6c=1;
/*04D2	MOVE.L	#1,F8E0(A6)	F8E0*/
		lf8e0=1;
/*04DA	BRA.L	CE*/
		goto I00ce;
	case 3:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"XXMATCH");
	case 2:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"XMATCH");
/*0546	MOVEA.L	A5,A0*/
/*0548	SUBQ.L	#1,A0*/
/*054A	MOVEQ	#0,D0*/
/*054C	MOVE.B	(A0),D0*/
/*054E	ASR.L	#5,D0*/
/*0550	ANDI.L	#7,D0*/
/*0556	MOVE.L	D0,AD6C*/
		ead6c=(arg1[-1]>>5)&7;
		for (d7=0; d7<ead6c; d7++)
		{
/*055C	MOVEQ	#0,D7*/
/*055E	CMP.L	AD6C,D7*/
/*0564	BGE.S	5A8*/
/*0566	MOVEQ	#0,D0*/
/*0568	MOVE.B	(A5)+,D0*/
/*056A	MOVE.L	D7,D1*/
/*056C	ASL.L	#2,D1*/
/*056E	LEA	F978(A6),A0*/
/*0572	ADDA.L	D1,A0*/
/*0574	MOVE.L	D0,(A0)*/
/*0576	CMPI.L	#80,D0*/
/*057C	BLT.S	5A4*/
			if ((lf978[d7]= *arg1)>=128)
			{
/*057E	MOVE.L	D7,D0*/
/*0580	ASL.L	#2,D0*/
/*0582	LEA	F978(A6),A0*/
/*0586	ADDA.L	D0,A0*/
/*0588	MOVE.L	(A0),D0*/
/*058A	SUBI.L	#80,D0*/
/*0590	ASL.L	#8,D0*/
/*0592	MOVEQ	#0,D1*/
/*0594	MOVE.B	(A5)+,D1*/
/*0596	OR.L	D0,D1*/
/*0598	MOVE.L	D7,D0*/
/*059A	ASL.L	#2,D0*/
/*059C	LEA	F978(A6),A0*/
/*05A0	ADDA.L	D0,A0*/
/*05A2	MOVE.L	D1,(A0)*/
				lf978[d7]=((lf978[d7]-128)<<8)|*arg1++;
			}
/*05A4	ADDQ.L	#1,D7*/
/*05A6	BRA.S	55E*/
		}
/*05A8	MOVE.L	D7,D0*/
/*05AA	ASL.L	#2,D0*/
/*05AC	LEA	F978(A6),A0*/
/*05B0	ADDA.L	D0,A0*/
/*05B2	CLR.L	(A0)*/
		lf978[d7]=0;
/*05B4	BRA.L	CE*/
		goto I00ce;
	case 1:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"MATCH");
/*05EC	MOVEA.L	A5,A0*/
/*05EE	SUBQ.L	#1,A0*/
/*05F0	MOVEQ	#0,D0*/
/*05F2	MOVE.B	(A0),D0*/
/*05F4	ASR.L	#5,D0*/
/*05F6	ANDI.L	#7,D0*/
/*05FC	MOVE.L	D0,AD6C*/
		ead6c=(arg1[-1]>>5)&7;
		for (d7=0; d7<ead6c; d7++)
		{
/*0602	MOVEQ	#0,D7*/
/*0604	CMP.L	AD6C,D7*/
/*060A	BGE.S	64E*/
/*060C	MOVEQ	#0,D0*/
/*060E	MOVE.B	(A5)+,D0*/
/*0610	MOVE.L	D7,D1*/
/*0612	ASL.L	#2,D1*/
/*0614	LEA	F978(A6),A0*/
/*0618	ADDA.L	D1,A0*/
/*061A	MOVE.L	D0,(A0)*/
/*061C	CMPI.L	#80,D0*/
/*0622	BLT.S	64A*/
			if ((lf978[d7]= *arg1++)>=128)
			{
/*0624	MOVE.L	D7,D0*/
/*0626	ASL.L	#2,D0*/
/*0628	LEA	F978(A6),A0*/
/*062C	ADDA.L	D0,A0*/
/*062E	MOVE.L	(A0),D0*/
/*0630	SUBI.L	#80,D0*/
/*0636	ASL.L	#8,D0*/
/*0638	MOVEQ	#0,D1*/
/*063A	MOVE.B	(A5)+,D1*/
/*063C	OR.L	D0,D1*/
/*063E	MOVE.L	D7,D0*/
/*0640	ASL.L	#2,D0*/
/*0642	LEA	F978(A6),A0*/
/*0646	ADDA.L	D0,A0*/
/*0648	MOVE.L	D1,(A0)*/
				lf978[d7]=((lf978[d7]-128)<<8)|*arg1++;
			}
/*064A	ADDQ.L	#1,D7*/
/*064C	BRA.S	604*/
		}
/*064E	MOVE.L	D7,D0*/
/*0650	ASL.L	#2,D0*/
/*0652	LEA	F978(A6),A0*/
/*0656	ADDA.L	D0,A0*/
/*0658	CLR.L	(A0)*/
		lf978[d7]=0;
/*065A	MOVE.L	24CC,D0*/
/*0660	SUBQ.L	#1,D0*/
/*0662	ASL.L	#4,D0*/
/*0664	LEA	AAB4,A0*/
/*066A	ADDA.L	D0,A0*/
/*066C	MOVEA.L	A0,A4*/
		a4= &eaab4[e24cc-1];
/*066E	MOVEQ	#0,D7*/
		d7=0;
		for (d7=0; d7<ead6c && a4>=eaab4; a4--)
		{
/*0670	CMP.L	AD6C,D7*/
/*0676	BGE.L	778*/
/*067A	MOVE.L	A4,-(A7)*/
/*067C	PEA	AAB4*/
/*0682	MOVE.L	(A7)+,D1*/
/*0684	MOVE.L	(A7)+,D0*/
/*0686	JSR	AAD0@.cmp@*/
/*068C	TST.L	D0*/
/*068E	BLT.L	778*/
/*0692	MOVE.L	A4,-(A7)*/
/*0694	JSR	8C3E*/
/*069A	ADDQ.L	#4,A7*/
/*069C	MOVE.L	D0,F994(A6)*/
			lf994=f8c3e(a4);
			for (; d7<ead6c; d7++)
			{
/*06A0	CMP.L	AD6C,D7*/
/*06A6	BGE.S	6DA*/
/*06A8	MOVE.L	D7,D0*/
/*06AA	ASL.L	#2,D0*/
/*06AC	LEA	F978(A6),A0*/
/*06B0	ADDA.L	D0,A0*/
/*06B2	MOVE.L	(A0),-(A7)*/
/*06B4	JSR	8C1C*/
/*06BA	ADDQ.L	#4,A7*/
/*06BC	MOVE.L	D0,F990(A6)*/
				lf990=f8c1c(lf978[d7]);
/*06C0	MOVE.L	F994(A6),D0*/
/*06C4	CMP.L	F990(A6),D0*/
/*06C8	BLT.S	6DA*/
				if (lf994>=lf990)
				{
/*06CA	MOVE.L	F994(A6),D0*/
/*06CE	SUB.L	F990(A6),D0*/
/*06D2	MOVE.L	D0,F994(A6)*/
					lf994-=lf990;
/*06D6	ADDQ.L	#1,D7*/
/*06D8	BRA.S	6A0*/
				}
			}
/*06DA	CMP.L	AD6C,D7*/
/*06E0	BGE.L	76E*/
			if (d7<ead6c && lf994!=0)
			{
/*06E4	TST.L	F994(A6)*/
/*06E8	BEQ.L	76E*/
/*06EC	MOVE.L	10(A6),-(A7)*/
/*06F0	MOVE.L	C(A6),-(A7)*/
/*06F4	MOVE.L	A4,-(A7)*/
/*06F6	JSR	8E22*/
/*06FC	LEA	C(A7),A7*/
/*0700	ADD.L	D0,D6*/
				d6+=f8e22(a4,arg2,arg3);
/*0702	CMP.L	14(A6),D6*/
/*0706	BCS.S	778*/
				if (d6<arg4)
					break;
/*0708	MOVE.L	A3,-(A7)*/
/*070A	PEA	0*/
/*0710	MOVE.L	(A7)+,D0*/
/*0712	MOVE.L	(A7)+,D1*/
/*0714	CMP.L	D1,D0*/
				if (a3==0)
					assert("origcp!=startupcode");
				if (debug)
					fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*076A	BRA.L	25F4*/
				goto I25f4;
			}
/*076E	ADDA.L	#FFFFFFF0,A4*/
/*0774	BRA.L	670*/
		}
/*0778	MOVE.L	24CC,D0*/
/*077E	SUBQ.L	#1,D0*/
/*0780	ASL.L	#4,D0*/
/*0782	LEA	AAB4,A0*/
/*0788	ADDA.L	D0,A0*/
/*078A	MOVEA.L	A0,A4*/
		a4= &eaab4[e24cc-1];
		for (d7=0; d7<ead6c && a4>=eaab4; d7++,a4--)
		{
/*078C	MOVEQ	#0,D7*/
/*078E	CMP.L	AD6C,D7*/
/*0794	BGE.L	870*/
/*0798	MOVE.L	A4,-(A7)*/
/*079A	PEA	AAB4*/
/*07A0	MOVE.L	(A7)+,D1*/
/*07A2	MOVE.L	(A7)+,D0*/
/*07A4	JSR	AAD0@.cmp@*/
/*07AA	TST.L	D0*/
/*07AC	BLT.L	870*/
/*07B0	MOVE.L	A4,-(A7)*/
/*07B2	JSR	8C3E*/
/*07B8	ADDQ.L	#4,A7*/
/*07BA	MOVE.L	D0,F994(A6)*/
			lf994=f8c3e(a4);
/*07BE	MOVE.L	D7,D0*/
/*07C0	ASL.L	#2,D0*/
/*07C2	LEA	F978(A6),A0*/
/*07C6	ADDA.L	D0,A0*/
/*07C8	MOVE.L	(A0),-(A7)*/
/*07CA	JSR	8C1C*/
/*07D0	ADDQ.L	#4,A7*/
/*07D2	MOVE.L	D0,F990(A6)*/
			lf990=f8c1c(lf978[d7]);
/*07D6	MOVE.L	F990(A6),D0*/
/*07DA	CMP.L	F994(A6),D0*/
/*07DE	BEQ.L	864*/
			if (lf990!=lf994)
			{
/*07E2	MOVE.L	10(A6),-(A7)*/
/*07E6	MOVE.L	C(A6),-(A7)*/
/*07EA	MOVE.L	A4,-(A7)*/
/*07EC	JSR	8E22*/
/*07F2	LEA	C(A7),A7*/
/*07F6	ADD.L	D0,D6*/
				d6+=f8e22(a4,arg2,arg3);
/*07F8	CMP.L	14(A6),D6*/
/*07FC	BCS.S	870*/
				if (d6<arg4)
					break;
/*07FE	MOVE.L	A3,-(A7)*/
/*0800	PEA	0*/
/*0806	MOVE.L	(A7)+,D0*/
/*0808	MOVE.L	(A7)+,D1*/
/*080A	CMP.L	D1,D0*/
/*080C	BNE.S	82A*/
				if (a3==0)
					assert("origcp!=startupcode");
				if (debug)
					fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*0860	BRA.L	25F4*/
				goto I25f4;
			}
/*0864	ADDQ.L	#1,D7*/
/*0866	ADDA.L	#FFFFFFF0,A4*/
/*086C	BRA.L	78E*/
		}
		for(;;)
		{
/*0870	MOVE.L	24CC,D0*/
/*0876	SUBQ.L	#1,D0*/
/*0878	ASL.L	#4,D0*/
/*087A	LEA	AAB4,A0*/
/*0880	ADDA.L	D0,A0*/
/*0882	MOVEA.L	A0,A4*/
			a4= &eaab4[e24cc-1];
			for (d7=0,lf974=0; d7<ead6c && a4>=eaab4; d7++,a4--)
			{
/*0884	MOVEQ	#0,D7*/
/*0886	CLR.L	F974(A6)*/
/*088A	CMP.L	AD6C,D7*/
/*0890	BGE.L	AD6*/
/*0894	MOVE.L	A4,-(A7)*/
/*0896	PEA	AAB4*/
/*089C	MOVE.L	(A7)+,D1*/
/*089E	MOVE.L	(A7)+,D0*/
/*08A0	JSR	AAD0*/
/*08A6	TST.L	D0*/
/*08A8	BLT.L	AD6*/
/*08AC	MOVE.L	D7,D0*/
/*08AE	ASL.L	#2,D0*/
/*08B0	LEA	F978(A6),A0*/
/*08B4	ADDA.L	D0,A0*/
/*08B6	MOVEQ	#C,D1*/
/*08B8	MOVE.L	(A0),D0*/
/*08BA	JSR	ABB8*/
/*08C0	LEA	5F20,A0*/
/*08C6	ADDA.L	D0,A0*/
/*08C8	MOVE.L	#0,-(A7)*/
/*08CE	MOVE.L	A0,-(A7)*/
/*08D0	MOVE.L	A4,-(A7)*/
/*08D2	JSR	8218*/
/*08D8	LEA	C(A7),A7*/
/*08DC	TST.L	D0*/
/*08DE	BNE.L	ACA*/
				if (f8218(a4,&e5f20[lf978[d7]],0)!=0)
					continue;
/*08E2	MOVE.L	D7,D0*/
/*08E4	ASL.L	#2,D0*/
/*08E6	LEA	F978(A6),A0*/
/*08EA	ADDA.L	D0,A0*/
/*08EC	MOVEQ	#C,D1*/
/*08EE	MOVE.L	(A0),D0*/
/*08F0	JSR	ABB8*/
/*08F6	LEA	5F20,A0*/
/*08FC	ADDA.L	D0,A0*/
/*08FE	MOVE.L	A0,-(A7)*/
/*0900	MOVE.L	A4,-(A7)*/
/*0902	JSR	90B0*/
/*0908	ADDQ.L	#8,A7*/
/*090A	MOVE.L	D0,F940(A6)*/
				lf940=f90b0(a4,&e5f20[lf978[d7]]);
/*090E	TST.L	F940(A6)*/
/*0912	BNE.L	9D6*/
				if (lf940==0)
				{
					for (d5=0; d5<lf974; d5++)
					{
/*0916	MOVEQ	#0,D5*/
/*0918	CMP.L	F974(A6),D5*/
/*091C	BGE.S	952*/
/*091E	MOVE.L	D5,D0*/
/*0920	ASL.L	#2,D0*/
/*0922	LEA	F964(A6),A0*/
/*0926	ADDA.L	D0,A0*/
/*0928	MOVE.L	A0,F8CC(A6)*/
/*092C	LEA	AAB4,A1*/
/*0932	MOVE.L	A4,D0*/
/*0934	SUB.L	A1,D0*/
/*0936	MOVEQ	#10,D1*/
/*0938	JSR	AB30*/
/*093E	ADDQ.L	#1,D0*/
/*0940	ASL.L	#4,D0*/
/*0942	NEG.L	D0*/
/*0944	MOVEA.L	(A0),A1*/
/*0946	ADDA.L	D0,A1*/
/*0948	MOVEA.L	F8CC(A6),A0*/
/*094C	MOVE.L	A1,(A0)*/
						lf964[d5]-=(a4-eaab4)+1;
/*094E	ADDQ.L	#1,D5*/
/*0950	BRA.S	918*/
					}
/*0952	MOVE.L	10(A6),-(A7)*/
/*0956	MOVE.L	C(A6),-(A7)*/
/*095A	MOVE.L	A4,-(A7)*/
/*095C	JSR	8E22*/
/*0962	LEA	C(A7),A7*/
/*0966	ADD.L	D0,D6*/
					d6+=f8e22(a4,arg2,arg3);
/*0968	CMP.L	14(A6),D6*/
/*096C	BCS.L	AD6*/
					if (d6<arg4)
						break;
/*0970	MOVE.L	A3,-(A7)*/
/*0972	PEA	0*/
/*0978	MOVE.L	(A7)+,D0*/
/*097A	MOVE.L	(A7)+,D1*/
/*097C	CMP.L	D1,D0*/
/*097E	BNE.S	99C*/
					if (a3==0)
						assert("origp!=startupcode");
					if (debug)
						fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*09D2	BRA.L	25F4*/
					goto I25f4;
				}
/*09D6	MOVEA.L	F940(A6),A0*/
/*09DA	TST.L	4(A0)*/
/*09DE	BNE.L	A70*/
				if (lf940[1]==0)
				{
/*09E2	MOVE.L	#0,-(A7)*/
/*09E8	MOVE.L	10(A6),-(A7)*/
/*09EC	MOVE.L	C(A6),-(A7)*/
/*09F0	MOVE.L	F940(A6),-(A7)*/
/*09F4	MOVE.L	A4,-(A7)*/
/*09F6	JSR	8D14*/
/*09FC	LEA	14(A7),A7*/
/*0A00	ADD.L	D0,D6*/
					d6+=f8d14(a4,lf940,arg2,arg3,0);
/*0A02	CMP.L	14(A6),D6*/
/*0A06	BCS.L	ACA*/
					if (d6<arg4)
						continue;
/*0A0A	MOVE.L	A3,-(A7)*/
/*0A0C	PEA	0*/
/*0A12	MOVE.L	(A7)+,D0*/
/*0A14	MOVE.L	(A7)+,D1*/
/*0A16	CMP.L	D1,D0*/
/*0A18	BNE.S	A36*/
					if (a3==0)
						assert("origcp!=startupcode");
					if (debug)
						fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*0A6C	BRA.L	25F4*/
					goto I25f4;
				}
/*0A70	CMPI.L	#4,F974(A6)	F974*/
/*0A78	BLT.S	A96*/
				if (lf974>=4)
					assert("nregneeded<MAXCREG");
/*0A96	MOVE.L	F974(A6),D0*/
/*0A9A	ASL.L	#2,D0*/
/*0A9C	LEA	F964(A6),A0*/
/*0AA0	ADDA.L	D0,A0*/
/*0AA2	MOVE.L	A4,(A0)*/
				lf964[lf974]=a4;
/*0AA4	MOVE.L	F974(A6),D0*/
/*0AA8	ASL.L	#2,D0*/
/*0AAA	LEA	F954(A6),A0*/
/*0AAE	ADDA.L	D0,A0*/
/*0AB0	MOVE.L	F940(A6),(A0)*/
				lf954[lf974]=lf940;
/*0AB4	MOVE.L	F974(A6),D0*/
/*0AB8	ASL.L	#2,D0*/
/*0ABA	LEA	F944(A6),A0*/
/*0ABE	ADDA.L	D0,A0*/
/*0AC0	MOVE.L	AD70,(A0)*/
				lf944[lf974]=ead70;
/*0AC6	ADDQ.L	#1,F974(A6)*/
				lf974++;
/*0ACA	ADDQ.L	#1,D7*/
/*0ACC	ADDA.L	#FFFFFFF0,A4*/
/*0AD2	BRA.L	88A*/
			}
/*0AD6	MOVE.L	24CC,D0*/
/*0ADC	CMP.L	AD6C,D0*/
/*0AE2	BGE.L	D9A*/
			if (e24cc<ead6c)
			{
/*0AE6	MOVE.L	AD6C,D0*/
/*0AEC	SUB.L	24CC,D0*/
/*0AF2	MOVE.L	D0,F8DC(A6)*/
				lf8dc=ead6c-e24cc;
				for (d5=e24cc-1; d5>=0; d5--)
				{
/*0AF6	MOVE.L	24CC,D0*/
/*0AFC	SUBQ.L	#1,D0*/
/*0AFE	MOVE.L	D0,D5*/
/*0B00	TST.L	D5*/
/*0B02	BLT.S	B2C*/
/*0B04	MOVE.L	D5,D0*/
/*0B06	ASL.L	#4,D0*/
/*0B08	LEA	AAB4,A0*/
/*0B0E	ADDA.L	D0,A0*/
/*0B10	MOVE.L	F8DC(A6),D0*/
/*0B14	ADD.L	D5,D0*/
/*0B16	ASL.L	#4,D0*/
/*0B18	LEA	AAB4,A1*/
/*0B1E	ADDA.L	D0,A1*/
/*0B20	MOVEQ	#3,D0*/
/*0B22	MOVE.L	(A0)+,(A1)+*/
/*0B24	SUBQ.L	#1,D0*/
/*0B26	BCC.S	B22*/
					eaab4[lf8dc+d5]=eaab4[d5];
/*0B28	SUBQ.L	#1,D5*/
/*0B2A	BRA.S	B00*/
				}
				for (d5=0; d5<lf8dc; d5++)
				{
/*0B2C	MOVEQ	#0,D5*/
/*0B2E	CMP.L	F8DC(A6),D5*/
/*0B32	BGE.S	B46*/
/*0B34	MOVE.L	D5,D0*/
/*0B36	ASL.L	#4,D0*/
/*0B38	LEA	AAB4,A0*/
/*0B3E	ADDA.L	D0,A0*/
/*0B40	CLR.L	(A0)*/
					eaab4[d5].i0000=0;
/*0B42	ADDQ.L	#1,D5*/
/*0B44	BRA.S	B2E*/
				}
/*0B46	MOVE.L	24CC,D0*/
/*0B4C	ADD.L	F8DC(A6),D0*/
/*0B50	MOVE.L	D0,24CC*/
				e24cc+=lf8dc;
				for (d5=0; d5<lf974; d5++)
				{
/*0B56	MOVEQ	#0,D5*/
/*0B58	CMP.L	F974(A6),D5*/
/*0B5C	BGE.S	B80*/
/*0B5E	MOVE.L	D5,D0*/
/*0B60	ASL.L	#2,D0*/
/*0B62	LEA	F964(A6),A0*/
/*0B66	ADDA.L	D0,A0*/
/*0B68	MOVE.L	A0,F8CC(A6)*/
/*0B6C	MOVE.L	F8DC(A6),D0*/
/*0B70	ASL.L	#4,D0*/
/*0B72	MOVEA.L	(A0),A1*/
/*0B74	ADDA.L	D0,A1*/
/*0B76	MOVEA.L	F8CC(A6),A0*/
/*0B7A	MOVE.L	A1,(A0)*/
					lf964[d5]+=lf8dc;
/*0B7C	ADDQ.L	#1,D5*/
/*0B7E	BRA.S	B58*/
				}
/*0B80	MOVE.L	F8DC(A6),D0*/
/*0B84	SUBQ.L	#1,D0*/
/*0B86	ASL.L	#4,D0*/
/*0B88	LEA	AAB4,A0*/
/*0B8E	ADDA.L	D0,A0*/
/*0B90	MOVEA.L	A0,A4*/
				a4= &eaab4[lf8dc-1];
				while (d7<ead6c && a4>=eaab4)
				{
/*0B92	CMP.L	AD6C,D7*/
/*0B98	BGE.L	D9E*/
/*0B9C	MOVE.L	A4,-(A7)*/
/*0B9E	PEA	AAB4*/
/*0BA4	MOVE.L	(A7)+,D1*/
/*0BA6	MOVE.L	(A7)+,D0*/
/*0BA8	JSR	AAD0*/
/*0BAE	TST.L	D0*/
/*0BB0	BLT.L	D9E*/
/*0BB4	MOVE.L	D7,D0*/
/*0BB6	ASL.L	#2,D0*/
/*0BB8	LEA	F978(A6),A0*/
/*0BBC	ADDA.L	D0,A0*/
/*0BBE	MOVEQ	#C,D1*/
/*0BC0	MOVE.L	(A0),D0*/
/*0BC2	JSR	ABB8*/
/*0BC8	LEA	5F20,A0*/
/*0BCE	ADDA.L	D0,A0*/
/*0BD0	MOVE.L	A0,-(A7)*/
/*0BD2	MOVE.L	#0,-(A7)*/
/*0BD8	JSR	90B0*/
/*0BDE	ADDQ.L	#8,A7*/
/*0BE0	MOVE.L	D0,F940(A6)*/
					lf940=f90b0(0,&e5f20[lf978[d7]]);
/*0BE4	TST.L	F940(A6)*/
/*0BE8	BNE.L	C9A*/
					if (lf940!=0)
					{
/*0BEC	TST.L	10(A6)*/
/*0BF0	BEQ.S	C0E*/
						if (arg3!=0)
							assert("toplevel");
						for (d5=0; d5<lf974; d5++)
						{
/*0C0E	MOVEQ	#0,D5*/
/*0C10	CMP.L	F974(A6),D5*/
/*0C14	BGE.S	C2E*/
/*0C16	MOVE.L	D5,D0*/
/*0C18	ASL.L	#2,D0*/
/*0C1A	LEA	F944(A6),A0*/
/*0C1E	ADDA.L	D0,A0*/
/*0C20	MOVE.L	(A0),-(A7)*/
/*0C22	JSR	7BE8*/
/*0C28	ADDQ.L	#4,A7*/
							f7be8(lf944[d5]);
/*0C2A	ADDQ.L	#1,D5*/
/*0C2C	BRA.S	C10*/
						}
/*0C2E	MOVE.L	#8063,D6*/
						d6=0x8063;
/*0C34	MOVE.L	A3,-(A7)*/
/*0C36	PEA	0*/
/*0C3C	MOVE.L	(A7)+,D0*/
/*0C3E	MOVE.L	(A7)+,D1*/
/*0C40	CMP.L	D1,D0*/
/*0C42	BNE.S	C60*/
						if (a3==0)
							assert("origcp!=startupcode");
						if (debug)
							fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*0C96	BRA.L	25F4*/
						goto I25f4;;
					}
/*0C9A	MOVEA.L	F940(A6),A0*/
/*0C9E	TST.L	4(A0)*/
/*0CA2	BNE.L	D34*/
					if (lf940[1]==0)
					{
/*0CA6	MOVE.L	#0,-(A7)*/
/*0CAC	MOVE.L	10(A6),-(A7)*/
/*0CB0	MOVE.L	C(A6),-(A7)*/
/*0CB4	MOVE.L	F940(A6),-(A7)*/
/*0CB8	MOVE.L	A4,-(A7)*/
/*0CBA	JSR	8D14*/
/*0CC0	LEA	14(A7),A7*/
/*0CC4	ADD.L	D0,D6*/
						d6+=f8d14(a4,lf940,arg2,arg3,0);
/*0CC6	CMP.L	14(A6),D6*/
/*0CCA	BCS.L	D8E*/
						if (d6<arg4)
							continue;
/*0CCE	MOVE.L	A3,-(A7)*/
/*0CD0	PEA	0*/
/*0CD6	MOVE.L	(A7)+,D0*/
/*0CD8	MOVE.L	(A7)+,D1*/
/*0CDA	CMP.L	D1,D0*/
/*0CDC	BNE.S	CFA*/
						if (a3==0)
							assert("origcp!=startupcode");
						if (debug)
							fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*0D30	BRA.L	25F4*/
						goto I25f4;;
					}
/*0D34	CMPI.L	#4,F974(A6)	F974*/
/*0D3C	BLT.S	D5A*/
					if (lf974>=4)
						assert("nregneeded<MAXCREG");
/*0D5A	MOVE.L	F974(A6),D0*/
/*0D5E	ASL.L	#2,D0*/
/*0D60	LEA	F964(A6),A0*/
/*0D64	ADDA.L	D0,A0*/
/*0D66	MOVE.L	A4,(A0)*/
					lf964[lf974]=a4;
/*0D68	MOVE.L	F974(A6),D0*/
/*0D6C	ASL.L	#2,D0*/
/*0D6E	LEA	F954(A6),A0*/
/*0D72	ADDA.L	D0,A0*/
/*0D74	MOVE.L	F940(A6),(A0)*/
					lf954[lf974]=lf940;
/*0D78	MOVE.L	F974(A6),D0*/
/*0D7C	ASL.L	#2,D0*/
/*0D7E	LEA	F944(A6),A0*/
/*0D82	ADDA.L	D0,A0*/
/*0D84	MOVE.L	AD70,(A0)*/
					lf944[lf974]=ead70;
/*0D8A	ADDQ.L	#1,F974(A6)*/
					lf974++;
/*0D8E	ADDQ.L	#1,D7*/
					d7++;
/*0D90	ADDA.L	#FFFFFFF0,A4*/
					a4--;
/*0D96	BRA.L	B92*/
				}
			}
			else
			{
/*0D9A	CLR.L	F8DC(A6)*/
				lf8dc=0;
			}
/*0D9E	CMP.L	AD6C,D7*/
/*0DA4	BEQ.S	DC2*/
			if (d7!=ead6c)
				assert("i==tokpatlen");
/*0DC2	TST.L	F974(A6)*/
/*0DC6	BEQ.L	CE*/
			if (lf974==0)
				goto I00ce;
/*0DCA	PEA	FA10(A6)*/
/*0DCE	JSR	7FE4*/
/*0DD4	ADDQ.L	#4,A7*/
			f7fe4(&lfa10);
/*0DD6	MOVE.L	14(A6),D0*/
/*0DDA	SUB.L	D6,D0*/
/*0DDC	ADDQ.L	#1,D0*/
/*0DDE	MOVE.L	D0,D4*/
			d4=arg4-d6+1;
/*0DE0	MOVE.L	F974(A6),-(A7)*/
/*0DE4	PEA	F944(A6)*/
/*0DE8	JSR	3868*/
/*0DEE	ADDQ.L	#8,A7*/
/*0DF0	MOVE.L	D0,F8D8(A6)*/
			lf8d8=f3868(lf944,lf974);
/*0DF4	CLR.L	F8D0(A6)*/
			lf8d0=0;
			while (lf8d8!=0)
			{
/*0DF8	TST.L	F8D8(A6)*/
/*0DFC	BEQ.L	ECA*/
/*0E00	MOVEA.L	F8D8(A6),A0*/
/*0E04	MOVE.L	(A0),F8D4(A6)*/
				lf8d4=lf8d8->p0000;
				for (d7=0,lfa08=0; d7<lf974 && d4<=lfa08; d7++)
				{
/*0E08	MOVEQ	#0,D7*/
/*0E0A	CLR.L	FA08(A6)*/
/*0E0E	CMP.L	F974(A6),D7*/
/*0E12	BGE.S	E62*/
/*0E14	MOVE.L	FA08(A6),D0*/
/*0E18	CMP.L	D4,D0*/
/*0E1A	BCC.S	E62*/
/*0E1C	MOVEA.L	F8D8(A6),A0*/
/*0E20	ADDQ.L	#4,A0*/
/*0E22	MOVE.L	D7,D0*/
/*0E24	ASL.L	#2,D0*/
/*0E26	ADDA.L	D0,A0*/
/*0E28	MOVE.L	D7,D0*/
/*0E2A	ASL.L	#2,D0*/
/*0E2C	LEA	F954(A6),A1*/
/*0E30	ADDA.L	D0,A1*/
/*0E32	MOVE.L	D7,D0*/
/*0E34	ASL.L	#2,D0*/
/*0E36	MOVE.L	(A0),-(A7)*/
/*0E38	LEA	F964(A6),A0*/
/*0E3C	ADDA.L	D0,A0*/
/*0E3E	MOVE.L	#0,-(A7)*/
/*0E44	MOVE.L	C(A6),-(A7)*/
/*0E48	MOVE.L	(A1),-(A7)*/
/*0E4A	MOVE.L	(A0),-(A7)*/
/*0E4C	JSR	8D14*/
/*0E52	LEA	14(A7),A7*/
/*0E56	ADD.L	FA08(A6),D0*/
/*0E5A	MOVE.L	D0,FA08(A6)*/
					lfa08+=f8d14(lf964[d7],lf954[d7],arg2,0,lf8d8->i0004[d7]);
/*0E5E	ADDQ.L	#1,D7*/
/*0E60	BRA.S	E0E*/
				}
/*0E62	MOVE.L	FA08(A6),D0*/
/*0E66	CMP.L	D4,D0*/
/*0E68	BCC.S	E94*/
				if (lfa08<d4)
				{
/*0E6A	MOVE.L	D4,D0*/
/*0E6C	SUB.L	FA08(A6),D0*/
/*0E70	MOVE.L	#0,-(A7)*/
/*0E76	MOVE.L	D0,-(A7)*/
/*0E78	MOVE.L	#0,-(A7)*/
/*0E7E	MOVE.L	C(A6),-(A7)*/
/*0E82	MOVE.L	A5,-(A7)*/
/*0E84	JSR	7C*/
/*0E88	LEA	14(A7),A7*/
/*0E8C	ADD.L	FA08(A6),D0*/
/*0E90	MOVE.L	D0,FA08(A6)*/
					lfa08+=codegen(arg1,arg2,0,d4-lfa08,0);
				}
/*0E94	MOVE.L	FA08(A6),D0*/
/*0E98	CMP.L	D4,D0*/
/*0E9A	BCC.S	EA8*/
				if (lfa08<d4)
				{
/*0E9C	MOVE.L	FA08(A6),D4*/
					d4=lfa08;
/*0EA0	MOVE.L	F8D8(A6),F8D0(A6)*/
					lf8d0=lf8d8;
/*0EA6	BRA.S	EB4*/
				}
				else
				{
/*0EA8	MOVE.L	F8D8(A6),-(A7)*/
/*0EAC	JSR	7BE8*/
/*0EB2	ADDQ.L	#4,A7*/
					f7be8(lf8d8);
				}
/*0EB4	PEA	FA10(A6)*/
/*0EB8	JSR	80CE*/
/*0EBE	ADDQ.L	#4,A7*/
				f80ce(&lfa10);
/*0EC0	MOVE.L	F8D4(A6),F8D8(A6)*/
				lf8d8=lf8d4;
/*0EC6	BRA.L	DF8*/
			}
			for (d7=0; d7<lf974; d7++)
			{
/*0ECA	MOVEQ	#0,D7*/
/*0ECC	CMP.L	F974(A6),D7*/
/*0ED0	BGE.S	EEA*/
/*0ED2	MOVE.L	D7,D0*/
/*0ED4	ASL.L	#2,D0*/
/*0ED6	LEA	F944(A6),A0*/
/*0EDA	ADDA.L	D0,A0*/
/*0EDC	MOVE.L	(A0),-(A7)*/
/*0EDE	JSR	7BE8*/
/*0EE4	ADDQ.L	#4,A7*/
				f7be8(lf944[d7]);
/*0EE6	ADDQ.L	#1,D7*/
/*0EE8	BRA.S	ECC*/
			}
/*0EEA	MOVE.L	D4,D0*/
/*0EEC	ADD.L	D6,D0*/
/*0EEE	CMP.L	14(A6),D0*/
/*0EF2	BLS.L	10FA*/
			if (d4+d6>arg4)
			{
/*0EF6	TST.L	F8D0(A6)*/
/*0EFA	BEQ.S	F08*/
				if (lf8d0!=0)
				{
/*0EFC	MOVE.L	F8D0(A6),-(A7)*/
/*0F00	JSR	7BE8*/
/*0F06	ADDQ.L	#4,A7*/
					f7be8(lf8d0);
				}
/*0F08	MOVE.L	AD6C,D0*/
/*0F0E	CMP.L	F8DC(A6),D0*/
/*0F12	BEQ.L	1092*/
				if (ead6c!=lf8dc)
				{
/*0F16	TST.L	F8DC(A6)*/
/*0F1A	BEQ.L	100A*/
					if (lf8dc!=0)
					{
/*0F1E	MOVE.L	14(A6),D0*/
/*0F22	CMPI.L	#7FFF,D0*/
/*0F28	BCC.S	F98*/
						if (arg4<0x7fff)
						{
/*0F2A	MOVEQ	#1,D0*/
/*0F2C	ADD.L	14(A6),D0*/
/*0F30	MOVE.L	D0,D6*/
							d6=arg4+1;
/*0F32	MOVE.L	A3,-(A7)*/
/*0F34	PEA	0*/
/*0F3A	MOVE.L	(A7)+,D0*/
/*0F3C	MOVE.L	(A7)+,D1*/
/*0F3E	CMP.L	D1,D0*/
/*0F40	BNE.S	F5E*/
							if (a3==0)
								assert("origcp!=startupcode");
							if (debug)
									fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*0F94	BRA.L	25F4*/
							goto I25f4;
						}
						for (d7=0; d7<e24cc-lf8dc; d7++)
						{
/*0F98	MOVEQ	#0,D7*/
/*0F9A	MOVE.L	24CC,D0*/
/*0FA0	SUB.L	F8DC(A6),D0*/
/*0FA4	CMP.L	D7,D0*/
/*0FA6	BLE.S	FD0*/
/*0FA8	MOVE.L	F8DC(A6),D0*/
/*0FAC	ADD.L	D7,D0*/
/*0FAE	ASL.L	#4,D0*/
/*0FB0	LEA	AAB4,A0*/
/*0FB6	ADDA.L	D0,A0*/
/*0FB8	MOVE.L	D7,D0*/
/*0FBA	ASL.L	#4,D0*/
/*0FBC	LEA	AAB4,A1*/
/*0FC2	ADDA.L	D0,A1*/
/*0FC4	MOVEQ	#3,D0*/
/*0FC6	MOVE.L	(A0)+,(A1)+*/
/*0FC8	SUBQ.L	#1,D0*/
/*0FCA	BCC.S	FC6*/
							eaab4[d7]=eaab4[lf8dc+d7];
/*0FCC	ADDQ.L	#1,D7*/
/*0FCE	BRA.S	F9A*/
						}
/*0FD0	MOVE.L	24CC,D0*/
/*0FD6	SUB.L	F8DC(A6),D0*/
/*0FDA	MOVE.L	D0,24CC*/
						e24cc-=lf8dc;
/*0FE0	MOVE.L	24CC,D0*/
/*0FE6	SUBQ.L	#1,D0*/
/*0FE8	ASL.L	#4,D0*/
/*0FEA	LEA	AAB4,A0*/
/*0FF0	ADDA.L	D0,A0*/
/*0FF2	MOVE.L	10(A6),-(A7)*/
/*0FF6	MOVE.L	C(A6),-(A7)*/
/*0FFA	MOVE.L	A0,-(A7)*/
/*0FFC	JSR	8E22*/
/*1002	LEA	C(A7),A7*/
/*1006	ADD.L	D0,D6*/
						d6+=f8e22(&eaab4[e24cc-1],arg2,arg3);
/*1008	BRA.S	1024*/
					}
					else
					{
/*100A	MOVE.L	10(A6),-(A7)*/
/*100E	MOVE.L	C(A6),-(A7)*/
/*1012	PEA	AAB4*/
/*1018	JSR	8E22*/
/*101E	LEA	C(A7),A7*/
/*1022	ADD.L	D0,D6*/
						d6+=f8e22(&eaab4[0],arg2,arg3);
					}
/*1024	CMP.L	14(A6),D6*/
/*1028	BCS.L	870*/
					if (d6<arg4)
						continue;
/*102C	MOVE.L	A3,-(A7)*/
/*102E	PEA	0*/
/*1034	MOVE.L	(A7)+,D0*/
/*1036	MOVE.L	(A7)+,D1*/
/*1038	CMP.L	D1,D0*/
/*103A	BNE.S	1058*/
					if (a3==0)
						assert("origcp!=startupcode");
					if (debug)
						fprintf(0x98d4,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*108E	BRA.L	25F4*/
					goto I25f4;
				}
/*1092	ADD.L	D4,D6*/
				d4+=d6;
/*1094	MOVE.L	A3,-(A7)*/
/*1096	PEA	0*/
/*109C	MOVE.L	(A7)+,D0*/
/*109E	MOVE.L	(A7)+,D1*/
/*10A0	CMP.L	D1,D0*/
/*10A2	BNE.S	10C0*/
				if (a3==0)
					assert("origcp!=startupcode");
				if (debug)
					fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*10F6	BRA.L	25F4*/
				goto I25f4;
			}
			for (d7=0; d7<lf974; d7++)
			{
/*10FA	MOVEQ	#0,D7*/
/*10FC	CMP.L	F974(A6),D7*/
/*1100	BGE.S	1140*/
/*1102	MOVEA.L	F8D0(A6),A0*/
/*1106	ADDQ.L	#4,A0*/
/*1108	MOVE.L	D7,D0*/
/*110A	ASL.L	#2,D0*/
/*110C	ADDA.L	D0,A0*/
/*110E	MOVE.L	D7,D0*/
/*1110	ASL.L	#2,D0*/
/*1112	LEA	F954(A6),A1*/
/*1116	ADDA.L	D0,A1*/
/*1118	MOVE.L	D7,D0*/
/*111A	ASL.L	#2,D0*/
/*111C	MOVE.L	(A0),-(A7)*/
/*111E	LEA	F964(A6),A0*/
/*1122	ADDA.L	D0,A0*/
/*1124	MOVE.L	10(A6),-(A7)*/
/*1128	MOVE.L	C(A6),-(A7)*/
/*112C	MOVE.L	(A1),-(A7)*/
/*112E	MOVE.L	(A0),-(A7)*/
/*1130	JSR	8D14*/
/*1136	LEA	14(A7),A7*/
/*113A	ADD.L	D0,D6*/
					d6+=f8d14(lf964[d7],lf954[d7],arg2,arg3,lf8d0->i0004[d7]);
/*113C	ADDQ.L	#1,D7*/
/*113E	BRA.S	10FC*/
			}
/*1140	MOVE.L	F8D0(A6),-(A7)*/
/*1144	JSR	7BE8*/
			f7be8(lf8d0);
/*114A	ADDQ.L	#4,A7*/
/*114C	BRA.L	CE*/
			goto I00ce;
		}
	case 4:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"REMOVE");
/*1184	MOVEA.L	A5,A0*/
/*1186	SUBQ.L	#1,A0*/
/*1188	MOVEQ	#,D0*/
/*118A	MOVE.B	(A0),D0*/
/*118C	ANDI.L	#20,D0*/
/*1192	TST.L	D0*/
/*1194	BEQ.S	11E0*/
		if ((arg1[-1]&0x20)!=0)
		{
/*1196	MOVEQ	#,D0*/
/*1198	MOVE.B	(A5)+,D0*/
/*119A	MOVE.L	D0,FA04(A6)*/
			lfa04= *arg1++;
/*119E	CMPI.L	#80,FA04(A6)	FA04*/
/*11A6	BLT.S	11BE*/
			if (lfa04>=128)
			{
/*11A8	MOVE.L	FA04(A6),D0*/
/*11AC	SUBI.L	#80,D0*/
/*11B2	ASL.L	#8,D0*/
/*11B4	MOVEQ	#,D1*/
/*11B6	MOVE.B	(A5)+,D1*/
/*11B8	OR.L	D0,D1*/
/*11BA	MOVE.L	D1,FA04(A6)*/
				lfa04=((lfa04-128)<<8)|*arg1++;
			}
/*11BE	MOVEQ	#,D0*/
/*11C0	MOVE.B	(A5)+,D0*/
/*11C2	MOVE.L	D0,D3*/
			d3= *arg1++;
/*11C4	CMPI.L	#80,D3*/
/*11CA	BLT.S	120A*/
			if (d3>=128)
			{
/*11CC	MOVE.L	D3,D0*/
/*11CE	SUBI.L	#80,D0*/
/*11D4	ASL.L	#8,D0*/
/*11D6	MOVEQ	#,D1*/
/*11D8	MOVE.B	(A5)+,D1*/
/*11DA	OR.L	D0,D1*/
/*11DC	MOVE.L	D1,D3*/
/*11DE	BRA.S	120A*/
				d3=((d3-128)<<8)|*arg1++;
			}
		}
		else
		{
/*11E0	MOVEQ	#,D0*/
/*11E2	MOVE.B	(A5)+,D0*/
/*11E4	MOVE.L	D0,FA04(A6)*/
			lfa04= *arg1++;
/*11E8	CMPI.L	#80,FA04(A6)	FA04*/
/*11F0	BLT.S	1208*/
			if (lfa04>=128)
			{
/*11F2	MOVE.L	FA04(A6),D0*/
/*11F6	SUBI.L	#80,D0*/
/*11FC	ASL.L	#8,D0*/
/*11FE	MOVEQ	#,D1*/
/*1200	MOVE.B	(A5)+,D1*/
/*1202	OR.L	D0,D1*/
/*1204	MOVE.L	D1,FA04(A6)*/
				lfa04=((lfa04-128)<<8)|*arg1++;
			}
/*1208	MOVEQ	#,D3*/
			d3=0;
		}
/*120A	MOVE.L	24CC,D0*/
/*1210	SUB.L	AD6C,D0*/
/*1216	SUBQ.L	#1,D0*/
/*1218	ASL.L	#4,D0*/
/*121A	LEA	AAB4,A0*/
/*1220	ADDA.L	D0,A0*/
/*1222	MOVEA.L	A0,A4*/
		for (a4= &eaab4[e24cc-ead6c-1]; a4>=eaab4; a4--)
		{
/*1224	MOVE.L	A4,-(A7)*/
/*1226	PEA	AAB4*/
/*122C	MOVE.L	(A7)+,D1*/
/*122E	MOVE.L	(A7)+,D0*/
/*1230	JSR	AAD0*/
/*1236	TST.L	D0*/
/*1238	BLT.L	12F2*/
/*123C	MOVEQ	#C,D1*/
/*123E	MOVE.L	FA04(A6),D0*/
/*1242	JSR	ABB8*/
/*1248	LEA	5F20,A0*/
/*124E	ADDA.L	D0,A0*/
/*1250	MOVE.L	D3,-(A7)*/
/*1252	MOVE.L	A0,-(A7)*/
/*1254	MOVE.L	A4,-(A7)*/
/*1256	JSR	8218*/
/*125C	LEA	C(A7),A7*/
/*1260	TST.L	D0*/
/*1262	BEQ.L	12E8*/
			if (f8218(a4,&e5f20[lfa04],d3)!=0)
			{
/*1266	MOVE.L	10(A6),-(A7)*/
/*126A	MOVE.L	C(A6),-(A7)*/
/*126E	MOVE.L	A4,-(A7)*/
/*1270	JSR	8E22*/
/*1276	LEA	C(A7),A7*/
/*127A	ADD.L	D0,D6*/
				d6+=f8e22(a4,arg2,arg3);
/*127C	CMP.L	14(A6),D6*/
/*1280	BCS.S	12F2*/
				if (d6<arg4)
					break;
/*1282	MOVE.L	A3,-(A7)*/
/*1284	PEA	*/
/*128A	MOVE.L	(A7)+,D0*/
/*128C	MOVE.L	(A7)+,D1*/
/*128E	CMP.L	D1,D0*/
/*1290	BNE.S	12AE*/
				if (a3==0)
					assert("origcp!=startupcode");
				if (debug)
					fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*12E4	BRA.L	25F4*/
				goto I25f4;
			}
/*12E8	ADDA.L	#FFFFFFF0,A4*/
/*12EE	BRA.L	1224*/
		}
		for (a2=e49d8; a2<e49d8+24; a2++)
		{
/*12F2	LEA	49D8,A0*/
/*12F8	MOVEA.L	A0,A2*/
/*12FA	MOVE.L	A2,-(A7)*/
/*12FC	PEA	4BB8*/
/*1302	MOVE.L	(A7)+,D1*/
/*1304	MOVE.L	(A7)+,D0*/
/*1306	JSR	AAD0*/
/*130C	TST.L	D0*/
/*130E	BGE.L	CE*/
/*1312	MOVEQ	#C,D1*/
/*1314	MOVE.L	FA04(A6),D0*/
/*1318	JSR	ABB8*/
/*131E	LEA	5F20,A0*/
/*1324	ADDA.L	D0,A0*/
/*1326	MOVEA.L	A2,A1*/
/*1328	LEA	C(A1),A1*/
/*132C	MOVE.L	D3,-(A7)*/
/*132E	MOVE.L	A0,-(A7)*/
/*1330	MOVE.L	A1,-(A7)*/
/*1332	JSR	8218*/
/*1338	LEA	C(A7),A7*/
/*133C	TST.L	D0*/
/*133E	BEQ.S	1344*/
			if (f8218(&a2->i000c,&e5f20[lfa04],d3))
			{
/*1340	CLR.L	C(A2)*/
				a2->i000c=0;
			}
/*1344	ADDA.L	#20,A2*/
/*134A	BRA.S	12FA*/
		}
		goto I00ce;
	case 18:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"RREMOVE");
/*1380	MOVEQ	#,D0*/
/*1382	MOVE.B	(A5)+,D0*/
/*1384	MOVE.L	D0,D3*/
		d3= *arg1++;
/*1386	CMPI.L	#80,D3*/
/*138C	BLT.S	13A0*/
		if (d3>=128)
		{
/*138E	MOVE.L	D3,D0*/
/*1390	SUBI.L	#80,D0*/
/*1396	ASL.L	#8,D0*/
/*1398	MOVEQ	#,D1*/
/*139A	MOVE.B	(A5)+,D1*/
/*139C	OR.L	D0,D1*/
/*139E	MOVE.L	D1,D3*/
			d3=((d3-128)<<8)|*arg1++;
		}
/*13A0	MOVE.L	D3,D0*/
/*13A2	ASL.L	#3,D0*/
/*13A4	LEA	4DE8,A0*/
/*13AA	ADDA.L	D0,A0*/
/*13AC	MOVE.L	A0,-(A7)*/
/*13AE	JSR	2786*/
/*13B4	ADDQ.L	#4,A7*/
/*13B6	MOVEA.L	D0,A0*/
/*13B8	MOVEQ	#1,D0*/
/*13BA	ADDQ.L	#8,A0*/
/*13BC	MOVE.L	-(A0),-(A7)*/
/*13BE	SUBQ.L	#1,D0*/
/*13C0	BCC.S	13BC*/
/*13C2	MOVE.L	(A7)+,D0*/
/*13C4	MOVE.L	(A7)+,D1*/
/*13C6	MOVE.L	D0,F9A0(A6)*/
/*13CA	MOVE.L	D1,F9A4(A6)*/
		lf9a0=f2786(&e4de8[d3]);
/*13CE	CMPI.L	#2,F9A0(A6)	F9A0*/
/*13D6	BEQ.S	13F4*/
		if (lf9a0.i0000!=2)
			assert("result.e_typ==EV_REG");
/*13F4	MOVE.L	24CC,D0*/
/*13FA	SUB.L	AD6C,D0*/
/*1400	SUBQ.L	#1,D0*/
/*1402	ASL.L	#4,D0*/
/*1404	LEA	AAB4,A0*/
/*140A	ADDA.L	D0,A0*/
/*140C	MOVEA.L	A0,A4*/
		for (a4= &eaab4[e24cc-ead6c-1]; a4>=eaab4; a4--)
		{
/*140E	MOVE.L	A4,-(A7)*/
/*1410	PEA	AAB4*/
/*1416	MOVE.L	(A7)+,D1*/
/*1418	MOVE.L	(A7)+,D0*/
/*141A	JSR	AAD0*/
/*1420	TST.L	D0*/
/*1422	BLT.L	CE*/
/*1426	CMPI.L	#FFFFFFFF,(A4)*/
/*142C	BNE.S	143A*/
			if (a4->i0000== -1)
			{
/*142E	MOVE.L	F9A4(A6),D0*/
/*1432	CMP.L	4(A4),D0*/
/*1436	BEQ.S	148E*/
				if (lf9a0.i0004==a4->i0004[0])
					goto I148e;
/*1438	BRA.S	1486*/
			}
			else
			{
/*143A	MOVEQ	#14,D1*/
/*143C	MOVE.L	(A4),D0*/
/*143E	JSR	ABB8*/
/*1444	LEA	4BB8,A0*/
/*144A	ADDA.L	D0,A0*/
/*144C	MOVE.L	A0,F9F8(A6)*/
				lf9f8= &e4bb8[a4->i0000];
				for (d7=0; d7<3; d7++)
				{
/*1450	MOVEQ	#,D7*/
/*1452	CMPI.L	#3,D7*/
/*1458	BGE.S	1486*/
/*145A	MOVEA.L	F9F8(A6),A0*/
/*145E	LEA	C(A0),A0*/
/*1462	ADDA.L	D7,A0*/
/*1464	MOVEQ	#,D0*/
/*1466	MOVE.B	(A0),D0*/
/*1468	CMPI.L	#2,D0*/
/*146E	BNE.S	1482*/
					if (lf9f8->c000c[d7]==2)
					{
/*1470	MOVEA.L	A4,A0*/
/*1472	ADDQ.L	#4,A0*/
/*1474	MOVE.L	D7,D0*/
/*1476	ASL.L	#2,D0*/
/*1478	ADDA.L	D0,A0*/
/*147A	MOVE.L	F9A4(A6),D0*/
/*147E	CMP.L	(A0),D0*/
/*1480	BEQ.S	148E*/
						if (a4->i0004[d7]==lf9a0.i0004)
							goto I148e;
					}
/*1482	ADDQ.L	#1,D7*/
/*1484	BRA.S	1452*/
				}
			}
/*1486	ADDA.L	#FFFFFFF0,A4*/
/*148C	BRA.S	140E*/
		}
		goto I00ce;
I148e:
/*148E	MOVE.L	10(A6),-(A7)*/
/*1492	MOVE.L	C(A6),-(A7)*/
/*1496	MOVE.L	A4,-(A7)*/
/*1498	JSR	8E22*/
/*149E	LEA	C(A7),A7*/
/*14A2	ADD.L	D0,D6*/
		d6+=f8e22(a4,arg2,arg3);
/*14A4	CMP.L	14(A6),D6*/
/*14A8	BCS.L	CE*/
		if (d6<arg4)
			goto I00ce;
/*14AC	MOVE.L	A3,-(A7)*/
/*14AE	PEA	*/
/*14B4	MOVE.L	(A7)+,D0*/
/*14B6	MOVE.L	(A7)+,D1*/
/*14B8	CMP.L	D1,D0*/
/*14BA	BNE.S	14D8*/
		if (a3==0)
			assert("origcp!=startupcode");
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*150E	BRA.L	25F4*/
		goto I25f4;
	case 5:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"DEALLOCATE");
/*1546	MOVEQ	#,D0*/
/*1548	MOVE.B	(A5)+,D0*/
/*154A	MOVE.L	D0,F9F4(A6)*/
		lf9f4= *arg1++;
/*154E	CMPI.L	#80,F9F4(A6)	F9F4*/
/*1556	BLT.S	156E*/
		if (lf9f4>=128)
		{
/*1558	MOVE.L	F9F4(A6),D0*/
/*155C	SUBI.L	#80,D0*/
/*1562	ASL.L	#8,D0*/
/*1564	MOVEQ	#,D1*/
/*1566	MOVE.B	(A5)+,D1*/
/*1568	OR.L	D0,D1*/
/*156A	MOVE.L	D1,F9F4(A6)*/
			lf9f4=((lf9f4-128)<<8)|*arg1++;
		}
/*156E	PEA	F9DC(A6)*/
/*1572	MOVE.L	F9F4(A6),-(A7)*/
/*1576	JSR	831E*/
/*157C	ADDQ.L	#8,A7*/
		f831e(lf9f4,&lf9dc);
/*157E	CMPI.L	#FFFFFFFF,F9DC(A6)	F9DC*/
/*1586	BNE.S	15A6*/
		if (lf9dc.i0000==-1)
		{
/*1588	MOVE.L	#1,-(A7)*/
/*158E	MOVE.L	#FFFFFFFF,-(A7)*/
/*1594	MOVE.L	F9E0(A6),-(A7)*/
/*1598	JSR	7368*/
/*159E	LEA	C(A7),A7*/
			f7368(lf9dc.i0004[0],-1,1);
/*15A2	BRA.L	CE*/
			goto I00ce;
		}
/*15A6	MOVEQ	#14,D1*/
/*15A8	MOVE.L	F9DC(A6),D0*/
/*15AC	JSR	ABB8*/
/*15B2	LEA	4BB8,A0*/
/*15B8	ADDA.L	D0,A0*/
/*15BA	MOVE.L	A0,F9F8(A6)*/
		lf9f8= &e4bb8[lf9dc.i0000];
		for (d7=0; d7<3; d7++)
		{
/*15BE	MOVEQ	#,D7*/
/*15C0	CMPI.L	#3,D7*/
/*15C6	BGE.L	CE*/
/*15CA	MOVEA.L	F9F8(A6),A0*/
/*15CE	LEA	C(A0),A0*/
/*15D2	ADDA.L	D7,A0*/
/*15D4	MOVEQ	#,D0*/
/*15D6	MOVE.B	(A0),D0*/
/*15D8	CMPI.L	#2,D0*/
/*15DE	BNE.S	1602*/
			if (lf9f8->c000c[d7]==2)
			{
/*15E0	MOVE.L	D7,D0*/
/*15E2	ASL.L	#2,D0*/
/*15E4	LEA	F9E0(A6),A0*/
/*15E8	ADDA.L	D0,A0*/
/*15EA	MOVE.L	#1,-(A7)*/
/*15F0	MOVE.L	#FFFFFFFF,-(A7)*/
/*15F6	MOVE.L	(A0),-(A7)*/
/*15F8	JSR	7368*/
/*15FE	LEA	C(A7),A7*/
				f7368(lf9dc.i0004[d7],-1,1);
			}
/*1602	ADDQ.L	#1,D7*/
/*1604	BRA.S	15C0*/
		}
		goto I00ce;
	case 6:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"REALLOCATE");
		for (a2=e4998; a2<e4998+17; a2++)
		{
/*163A	LEA	4998,A0*/
/*1640	MOVEA.L	A0,A2*/
/*1642	MOVE.L	A2,-(A7)*/
/*1644	PEA	4BB8*/
/*164A	MOVE.L	(A7)+,D1*/
/*164C	MOVE.L	(A7)+,D0*/
/*164E	JSR	AAD0*/
/*1654	TST.L	D0*/
/*1656	BGE.L	CE*/
/*165A	TST.L	1C(A2)*/
/*165E	BEQ.S	1678*/
			if (a2->i001c!=0)
			{
/*1660	MOVEA.L	A2,A0*/
/*1662	ADDQ.L	#8,A0*/
/*1664	MOVE.L	A0,F8CC(A6)*/
/*1668	MOVE.L	(A0),D0*/
/*166A	SUB.L	1C(A2),D0*/
/*166E	MOVEA.L	F8CC(A6),A0*/
/*1672	MOVE.L	D0,(A0)*/
				a2->i0008-=a2->i001c;
/*1674	CLR.L	1C(A2)*/
				a2->i001c=0;
			}
/*1678	ADDA.L	#20,A2*/
/*167E	BRA.S	1642*/
		}
		goto I00ce;
	case 7:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"ALLOCATE");
/*16B4	MOVEA.L	A5,A0*/
/*16B6	SUBQ.L	#1,A0*/
/*16B8	MOVEQ	#,D0*/
/*16BA	MOVE.B	(A0),D0*/
/*16BC	ANDI.L	#20,D0*/
/*16C2	TST.L	D0*/
/*16C4	BEQ.S	1718*/
		if ((arg1[-1]&0x20)!=0)
		{
/*16C6	MOVEQ	#,D0*/
/*16C8	MOVE.B	(A5)+,D0*/
/*16CA	MOVE.L	D0,F9B8(A6)*/
			lf9b8= *arg1++;
/*16CE	CMPI.L	#80,F9B8(A6)	F9B8*/
/*16D6	BLT.S	16EE*/
			if (lf9b8>=128)
			{
/*16D8	MOVE.L	F9B8(A6),D0*/
/*16DC	SUBI.L	#80,D0*/
/*16E2	ASL.L	#8,D0*/
/*16E4	MOVEQ	#,D1*/
/*16E6	MOVE.B	(A5)+,D1*/
/*16E8	OR.L	D0,D1*/
/*16EA	MOVE.L	D1,F9B8(A6)*/
				lf9b8=((lf9b8-128)<<8)|*arg1++;
			}
/*16EE	MOVEQ	#,D0*/
/*16F0	MOVE.B	(A5)+,D0*/
/*16F2	MOVE.L	D0,F9F4(A6)*/
			lf9f4= *arg1++;
/*16F6	CMPI.L	#80,F9F4(A6)	F9F4*/
/*16FE	BLT.S	1744*/
			if (lf9f4>=128)
			{
/*1700	MOVE.L	F9F4(A6),D0*/
/*1704	SUBI.L	#80,D0*/
/*170A	ASL.L	#8,D0*/
/*170C	MOVEQ	#,D1*/
/*170E	MOVE.B	(A5)+,D1*/
/*1710	OR.L	D0,D1*/
/*1712	MOVE.L	D1,F9F4(A6)*/
				lf9f4=((lf9f4-128)<<8)|*arg1++;
			}
/*1716	BRA.S	1744*/
		}
		else
		{
/*1718	MOVEQ	#,D0*/
/*171A	MOVE.B	(A5)+,D0*/
/*171C	MOVE.L	D0,F9B8(A6)*/
			lf9b8= *arg1++;
/*1720	CMPI.L	#80,F9B8(A6)	F9B8*/
/*1728	BLT.S	1740*/
			if (lf9b8>=128)
			{
/*172A	MOVE.L	F9B8(A6),D0*/
/*172E	SUBI.L	#80,D0*/
/*1734	ASL.L	#8,D0*/
/*1736	MOVEQ	#,D1*/
/*1738	MOVE.B	(A5)+,D1*/
/*173A	OR.L	D0,D1*/
/*173C	MOVE.L	D1,F9B8(A6)*/
				lf9b8=((lf9b8-128)<<8)|*arg1++;
			}
/*1740	CLR.L	F9F4(A6)*/
			lf9f4=0;
		}
/*1744	PEA	F9DC(A6)*/
/*1748	MOVE.L	F9F4(A6),-(A7)*/
/*174C	JSR	831E*/
/*1752	ADDQ.L	#8,A7*/
		f831e(lf9f4,&lf9dc);
/*1754	TST.L	18(A6)*/
/*1758	BNE.L	1BB6*/
		if (arg5==0)
		{
			do
			{
/*175C	CLR.L	F9B4(A6)*/
				lf9b4=0;
/*1760	CLR.L	FFDC(A6)*/
				lffdc=0;
				for (lf9ec=e8298[lf9b8]; (a2= *lf9ec)!=0; lf9ec++)
				{
/*1764	MOVE.L	F9B8(A6),D0*/
/*1768	ASL.L	#2,D0*/
/*176A	LEA	8298,A0*/
/*1770	MOVE.L	(A0,D0.L),F9EC(A6)*/
/*1776	MOVEA.L	F9EC(A6),A0*/
/*177A	MOVEA.L	F9EC(A6),A1*/
/*177E	MOVEA.L	(A1),A2*/
/*1780	TST.L	(A0)*/
/*1782	BEQ.L	17EC*/
/*1786	LEA	4998,A0*/
/*178C	MOVE.L	A2,D0*/
/*178E	SUB.L	A0,D0*/
/*1790	MOVEQ	#20,D1*/
/*1792	JSR	AB30*/
/*1798	MOVE.L	D0,-(A7)*/
/*179A	JSR	73DE*/
/*17A0	ADDQ.L	#4,A7*/
/*17A2	TST.L	D0*/
/*17A4	BNE.S	17E6*/
					if (f73de(a2-e4998)!=0)
						continue;
/*17A6	LEA	4998,A0*/
/*17AC	MOVE.L	A2,D0*/
/*17AE	SUB.L	A0,D0*/
/*17B0	MOVEQ	#20,D1*/
/*17B2	JSR	AB30*/
/*17B8	MOVE.L	FFDC(A6),D1*/
/*17BC	ASL.L	#2,D1*/
/*17BE	LEA	FF70(A6),A0*/
/*17C2	ADDA.L	D1,A0*/
/*17C4	MOVE.L	D0,(A0)*/
					lff70[lffdc]=a2-e4998;
/*17C6	ADDQ.L	#1,FFDC(A6)*/
					lffdc++;
/*17CA	MOVEA.L	A2,A0*/
/*17CC	LEA	C(A0),A0*/
/*17D0	PEA	F9DC(A6)*/
/*17D4	MOVE.L	A0,-(A7)*/
/*17D6	JSR	8894*/
/*17DC	ADDQ.L	#8,A7*/
/*17DE	TST.L	D0*/
/*17E0	BEQ.S	17E6*/
					if (f8894(&a2->i000c,&lf9dc)==0)
						continue;
/*17E2	ADDQ.L	#1,F9B4(A6)*/
					lf9b4++;
/*17E6	ADDQ.L	#4,F9EC(A6)*/
/*17EA	BRA.S	1776*/
				}
/*17EC	TST.L	FFDC(A6)*/
/*17F0	BNE.L	190A*/
				if (lffdc==0)
				{
/*17F4	MOVE.L	AD6C,D0*/
/*17FA	CMP.L	24CC,D0*/
/*1800	BLT.L	1884*/
					if (ead6c>=e24cc)
					{
/*1804	TST.L	10(A6)*/
/*1808	BNE.S	1876*/
						if (arg3==0)
						{
/*180A	MOVE.L	#8063,D6*/
							d6=0x8063;
/*1810	MOVE.L	A3,-(A7)*/
/*1812	PEA	*/
/*1818	MOVE.L	(A7)+,D0*/
/*181A	MOVE.L	(A7)+,D1*/
/*181C	CMP.L	D1,D0*/
/*181E	BNE.S	183C*/
							if (a3==0)
								assert("origcp!=startupcode");
							if (debug)
								fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*1872	BRA.L	25F4*/
							goto I25f4;
						}
/*1876	PEA	4F8*/
/*187C	JSR	92AA*/
/*1882	ADDQ.L	#4,A7*/
						f92aa("No regs available");
					}
/*1884	MOVE.L	10(A6),-(A7)*/
/*1888	MOVE.L	C(A6),-(A7)*/
/*188C	PEA	AAB4*/
/*1892	JSR	8E22*/
/*1898	LEA	C(A7),A7*/
/*189C	ADD.L	D0,D6*/
					d6+=f8e22(eaab4,arg2,arg3);
/*189E	CMP.L	14(A6),D6*/
/*18A2	BCS.S	190A*/
					if (d6>=arg4)
					{
/*18A4	MOVE.L	A3,-(A7)*/
/*18A6	PEA	*/
/*18AC	MOVE.L	(A7)+,D0*/
/*18AE	MOVE.L	(A7)+,D1*/
/*18B0	CMP.L	D1,D0*/
/*18B2	BNE.S	18D0*/
						if (a3==0)
							assert("origcp!=startupcode");
						if (debug)
							fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*1906	BRA.L	25F4*/
						goto I25f4;
					}
				}
/*190A	TST.L	FFDC(A6)*/
/*190E	BEQ.L	175C*/
			} while (lffdc==0);
/*1912	TST.L	F9B4(A6)*/
/*1916	BNE.S	1942*/
			if (lf9b4==0)
			{
/*1918	MOVE.L	FFDC(A6),FFD8(A6)*/
				lffd8=lffdc;
				for (d7=0; d7<lffdc; d7++)
				{
/*191E	MOVEQ	#0,D7*/
/*1920	CMP.L	FFDC(A6),D7*/
/*1924	BGE.L	19F6*/
/*1928	MOVE.L	D7,D0*/
/*192A	ASL.L	#2,D0*/
/*192C	LEA	FF70(A6),A0*/
/*1930	ADDA.L	D0,A0*/
/*1932	MOVE.L	D7,D0*/
/*1934	ASL.L	#2,D0*/
/*1936	LEA	FF08(A6),A1*/
/*193A	ADDA.L	D0,A1*/
/*193C	MOVE.L	(A0),(A1)*/
					lff08[d7]=lff70[d7];
/*193E	ADDQ.L	#1,D7*/
/*1940	BRA.S	1920*/
				}
			}
/*1942	LEA	F9CC(A6),A0*/
/*1946	LEA	F9DC(A6),A1*/
/*194A	MOVEQ	#3,D0*/
/*194C	MOVE.L	(A1)+,(A0)+*/
/*194E	SUBQ.L	#1,D0*/
/*1950	BCC.S	194C*/
			lf9cc=lf9dc;
/*1952	CLR.L	FFD8(A6)*/
			lffd8=0;
			for (d7=0; d7<lffdc; d7++)
			{
/*1956	MOVEQ	#,D7*/
/*1958	CMP.L	FFDC(A6),D7*/
/*195C	BGE.L	19F6*/
/*1960	MOVE.L	D7,D0*/
/*1962	ASL.L	#2,D0*/
/*1964	LEA	FF70(A6),A0*/
/*1968	ADDA.L	D0,A0*/
/*196A	MOVE.L	(A0),D0*/
/*196C	ASL.L	#5,D0*/
/*196E	LEA	4998,A0*/
/*1974	ADDA.L	D0,A0*/
/*1976	LEA	C(A0),A0*/
/*197A	PEA	F9CC(A6)*/
/*197E	MOVE.L	A0,-(A7)*/
/*1980	JSR	8894*/
/*1986	ADDQ.L	#8,A7*/
/*1988	TST.L	D0*/
/*198A	BEQ.L	19F0*/
				if (f8894(&e4998[lff70[d7]].i000c,&lf9cc)==0)
					continue;
/*198E	MOVE.L	D7,D0*/
/*1990	ASL.L	#2,D0*/
/*1992	LEA	FF70(A6),A0*/
/*1996	ADDA.L	D0,A0*/
/*1998	MOVE.L	FFD8(A6),D0*/
/*199C	ASL.L	#2,D0*/
/*199E	LEA	FF08(A6),A1*/
/*19A2	ADDA.L	D0,A1*/
/*19A4	MOVE.L	(A0),(A1)*/
				lff08[lffd8]=lff70[d7];
/*19A6	ADDQ.L	#1,FFD8(A6)*/
				lffd8++;
				for (d5=0; d5<lffd8-1; d5++)
				{
/*19AA	MOVEQ	#,D5*/
/*19AC	MOVE.L	FFD8(A6),D0*/
/*19B0	SUBQ.L	#1,D0*/
/*19B2	CMP.L	D5,D0*/
/*19B4	BLE.S	19F0*/
/*19B6	MOVE.L	D5,D0*/
/*19B8	ASL.L	#2,D0*/
/*19BA	LEA	FF08(A6),A0*/
/*19BE	ADDA.L	D0,A0*/
/*19C0	LEA	4984,A1*/
/*19C6	ADDA.L	(A0),A1*/
/*19C8	MOVEQ	#,D0*/
/*19CA	MOVE.B	(A1),D0*/
/*19CC	MOVE.L	D7,D1*/
/*19CE	ASL.L	#2,D1*/
/*19D0	LEA	FF70(A6),A0*/
/*19D4	ADDA.L	D1,A0*/
/*19D6	LEA	4984,A1*/
/*19DC	ADDA.L	(A0),A1*/
/*19DE	MOVEQ	#,D1*/
/*19E0	MOVE.B	(A1),D1*/
/*19E2	CMP.L	D0,D1*/
/*19E4	BNE.S	19EC*/
					if (e4984[lff08[d5]]==e4984[lff70[d7]])
					{
/*19E6	SUBQ.L	#1,FFD8(A6)*/
						lffd8--;
/*19EA	BRA.S	19F0*/
						break;
					}
/*19EC	ADDQ.L	#1,D5*/
/*19EE	BRA.S	19AC*/
				}
/*19F0	ADDQ.L	#1,D7*/
/*19F2	BRA.L	1958*/
			}
/*19F6	MOVE.L	#FFFFFFFF,F9BC(A6)	F9BC*/
			lf9bc= -1;
			for (d7=1; d7<3; d7++)
			{
/*19FE	MOVEQ	#1,D7*/
/*1A00	CMPI.L	#3,D7*/
/*1A06	BGE.S	1A18*/
/*1A08	MOVE.L	D7,D0*/
/*1A0A	ASL.L	#2,D0*/
/*1A0C	LEA	F9C0(A6),A0*/
/*1A10	ADDA.L	D0,A0*/
/*1A12	CLR.L	(A0)*/
				lf9c0[d7]=0;
/*1A14	ADDQ.L	#1,D7*/
/*1A16	BRA.S	1A00*/
			}
/*1A18	CMPI.L	#1,FFD8(A6)	FFD8*/
/*1A20	BNE.S	1A2C*/
			if (lffd8==1)
			{
/*1A22	MOVE.L	FF08(A6),F9AC(A6)*/
				lf9ac=lff08[0];
/*1A28	BRA.L	1C40*/
			}
			else
			{
/*1A2C	PEA	FA10(A6)*/
/*1A30	JSR	7FE4*/
/*1A36	ADDQ.L	#4,A7*/
				f7fe4(&lfa10);
/*1A38	MOVE.L	14(A6),D0*/
/*1A3C	SUB.L	D6,D0*/
/*1A3E	ADDQ.L	#1,D0*/
/*1A40	MOVE.L	D0,D4*/
				d4=arg4-d6+1;
				for (d5=0; d5<lffd8; d5++)
				{
/*1A42	MOVEQ	#,D5*/
/*1A44	CMP.L	FFD8(A6),D5*/
/*1A48	BGE.L	1B3E*/
/*1A4C	MOVE.L	D5,D0*/
/*1A4E	ASL.L	#2,D0*/
/*1A50	LEA	FF08(A6),A0*/
/*1A54	ADDA.L	D0,A0*/
/*1A56	MOVE.L	#,-(A7)*/
/*1A5C	MOVE.L	#1,-(A7)*/
/*1A62	MOVE.L	(A0),-(A7)*/
/*1A64	JSR	7368*/
/*1A6A	LEA	C(A7),A7*/
					f7368(lff08[d5],1,0);
/*1A6E	MOVE.L	D5,D0*/
/*1A70	ASL.L	#2,D0*/
/*1A72	LEA	FF08(A6),A0*/
/*1A76	MOVE.L	(A0,D0.L),F9C0(A6)*/
					lf9c0[0]=lff08[d5];
/*1A7C	MOVE.L	D5,D0*/
/*1A7E	ASL.L	#2,D0*/
/*1A80	LEA	FF08(A6),A0*/
/*1A84	ADDA.L	D0,A0*/
/*1A86	MOVE.L	24D0,D0*/
/*1A8C	ASL.L	#2,D0*/
/*1A8E	LEA	ABF4,A1*/
/*1A94	ADDA.L	D0,A1*/
/*1A96	MOVE.L	(A0),(A1)*/
					eabf4[e24d0]=lff08[d5];
/*1A98	ADDQ.L	#1,24D0*/
					e24d0++;
/*1A9E	TST.L	F9DC(A6)*/
/*1AA2	BEQ.S	1AC8*/
					if (lf9dc.i0000!=0)
					{
/*1AA4	MOVE.L	D4,-(A7)*/
/*1AA6	MOVE.L	#,-(A7)*/
/*1AAC	MOVE.L	C(A6),-(A7)*/
/*1AB0	PEA	F9BC(A6)*/
/*1AB4	PEA	F9DC(A6)*/
/*1AB8	JSR	6BC8*/
/*1ABE	LEA	14(A7),A7*/
/*1AC2	MOVE.L	D0,FA08(A6)*/
						lfa08=f6bc8(&lf9dc,&lf9bc,arg2,0,d4);
/*1AC6	BRA.S	1AE0*/
					}
					else
					{
/*1AC8	CLR.L	FA08(A6)*/
						lfa08=0;
/*1ACC	MOVE.L	D5,D0*/
/*1ACE	ASL.L	#2,D0*/
/*1AD0	LEA	FF08(A6),A0*/
/*1AD4	ADDA.L	D0,A0*/
/*1AD6	MOVE.L	(A0),-(A7)*/
/*1AD8	JSR	7406*/
/*1ADE	ADDQ.L	#4,A7*/
						f7406(lff08[d5]);
					}
/*1AE0	MOVE.L	FA08(A6),D0*/
/*1AE4	CMP.L	D4,D0*/
/*1AE6	BCC.S	1B12*/
					if (lfa08<d4)
					{
/*1AE8	MOVE.L	D4,D0*/
/*1AEA	SUB.L	FA08(A6),D0*/
/*1AEE	MOVE.L	#,-(A7)*/
/*1AF4	MOVE.L	D0,-(A7)*/
/*1AF6	MOVE.L	#,-(A7)*/
/*1AFC	MOVE.L	C(A6),-(A7)*/
/*1B00	MOVE.L	A5,-(A7)*/
/*1B02	JSR	7C*/
/*1B06	LEA	14(A7),A7*/
/*1B0A	ADD.L	FA08(A6),D0*/
/*1B0E	MOVE.L	D0,FA08(A6)*/
						lfa08+=f007c(arg1,arg2,0,d4-lfa08,0);
					}
/*1B12	MOVE.L	FA08(A6),D0*/
/*1B16	CMP.L	D4,D0*/
/*1B18	BCC.S	1B2C*/
					if (lfa08<d4)
					{
/*1B1A	MOVE.L	FA08(A6),D4*/
						d4=lfa08;
/*1B1E	MOVE.L	D5,D0*/
/*1B20	ASL.L	#2,D0*/
/*1B22	LEA	FF08(A6),A0*/
/*1B26	MOVE.L	(A0,D0.L),F9AC(A6)*/
						lf9ac=lff08[d5];
					}
/*1B2C	PEA	FA10(A6)*/
/*1B30	JSR	80CE*/
/*1B36	ADDQ.L	#4,A7*/
					f80ce(&lfa10);
/*1B38	ADDQ.L	#1,D5*/
/*1B3A	BRA.L	1A44*/
				}
/*1B3E	MOVE.L	D4,D0*/
/*1B40	ADD.L	D6,D0*/
/*1B42	CMP.L	14(A6),D0*/
/*1B46	BLS.L	1C40*/
				if (d4+d6>arg4)
				{
/*1B4A	MOVE.L	#8063,D6*/
					d6=0x8063;
					if (a3==0)
						assert("origcp!=startupcode");
					if (debug)
						fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*1BB2	BRA.L	25F4*/
					goto I25f4;
				}
			}
		}
		else
		{
/*1BB6	MOVE.L	18(A6),F9AC(A6)*/
			lf9ac=arg5;
/*1BBC	MOVE.L	F9AC(A6),-(A7)*/
/*1BC0	JSR	73DE*/
/*1BC6	ADDQ.L	#4,A7*/
/*1BC8	TST.L	D0*/
/*1BCA	BEQ.S	1C38*/
			if (f73de(lf9ac)!=0)
			{
/*1BCC	MOVE.L	#8063,D6*/
				d6=0x8063;
				if (a3==0)
					assert("origcp!=startupcode");
				if (debug)
					fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*1C34	BRA.L	25F4*/
				goto I25f4;
			}
/*1C38	MOVE.L	#FFFFFFFF,F9BC(A6)	F9BC*/
			lf9bc= -1;
		}
/*1C40	MOVE.L	#,-(A7)*/
/*1C46	MOVE.L	#1,-(A7)*/
/*1C4C	MOVE.L	F9AC(A6),-(A7)*/
/*1C50	JSR	7368*/
/*1C56	LEA	C(A7),A7*/
		f7368(lf9ac,1,0);
/*1C5A	MOVE.L	F9AC(A6),F9C0(A6)*/
		lf9c0[0]=lf9ac;
/*1C60	TST.L	F9DC(A6)*/
/*1C64	BEQ.L	1CF6*/
		if (lf9dc.i0000!=0)
		{
/*1C68	MOVE.L	#7FFF,-(A7)*/
/*1C6E	MOVE.L	10(A6),-(A7)*/
/*1C72	MOVE.L	C(A6),-(A7)*/
/*1C76	PEA	F9BC(A6)*/
/*1C7A	PEA	F9DC(A6)*/
/*1C7E	JSR	6BC8*/
/*1C84	LEA	14(A7),A7*/
/*1C88	ADD.L	D0,D6*/
			d6+=f6bc8(&lf9dc,&lf9bc,arg2,arg3,0x7fff);
/*1C8A	CMP.L	14(A6),D6*/
/*1C8E	BCS.S	1D02*/
			if (d6>=arg4)
			{
				if (a3==0)
					assert("origcp!=startupcode");
				if (debug)
					fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
				goto I25f4;
/*1CF2	BRA.L	25F4*/
			}
		}
		else
		{
/*1CF6	MOVE.L	F9AC(A6),-(A7)*/
/*1CFA	JSR	7406*/
/*1D00	ADDQ.L	#4,A7*/
			f7406(lf9ac);
		}
/*1D02	MOVE.L	24D0,D0*/
/*1D08	ASL.L	#2,D0*/
/*1D0A	LEA	ABF4,A0*/
/*1D10	ADDA.L	D0,A0*/
/*1D12	MOVE.L	F9AC(A6),(A0)*/
		eabf4[e24d0]=lf9ac;
/*1D16	ADDQ.L	#1,24D0*/
		e24d0++;
/*1D1C	BRA.L	CE*/
		goto I00ce;
	case 8:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"LOUTPUT");
/*1D54	MOVEQ	#,D0*/
/*1D56	MOVE.B	(A5)+,D0*/
/*1D58	MOVE.L	D0,F9A8(A6)*/
		lf9a8= *arg1;
/*1D5C	CMPI.L	#80,F9A8(A6)	F9A8*/
/*1D64	BLT.S	1D7C*/
		if (lf9a8>=128)
		{
/*1D66	MOVE.L	F9A8(A6),D0*/
/*1D6A	SUBI.L	#80,D0*/
/*1D70	ASL.L	#8,D0*/
/*1D72	MOVEQ	#,D1*/
/*1D74	MOVE.B	(A5)+,D1*/
/*1D76	OR.L	D0,D1*/
/*1D78	MOVE.L	D1,F9A8(A6)*/
			lf9a8=((lf9a8-128)<<8)|*arg1++;
		}
/*1D7C	MOVEQ	#,D0*/
/*1D7E	MOVE.B	(A5)+,D0*/
/*1D80	MOVE.L	D0,D3*/
	d3= *arg1++;
/*1D82	CMPI.L	#80,D3*/
/*1D88	BLT.S	1D9C*/
		if (d3>=128)
		{
/*1D8A	MOVE.L	D3,D0*/
/*1D8C	SUBI.L	#80,D0*/
/*1D92	ASL.L	#8,D0*/
/*1D94	MOVEQ	#,D1*/
/*1D96	MOVE.B	(A5)+,D1*/
/*1D98	OR.L	D0,D1*/
/*1D9A	MOVE.L	D1,D3*/
			d3=((d3-128)<<8)|*arg1++;
		}
/*1D9C	TST.L	10(A6)*/
/*1DA0	BEQ.L	CE*/
		if (arg3==0)
			goto I00ce;
/*1DA4	MOVE.L	F9A8(A6),D0*/
/*1DA8	ASL.L	#2,D0*/
/*1DAA	LEA	58D8,A0*/
/*1DB0	ADDA.L	D0,A0*/
/*1DB2	MOVE.L	(A0),-(A7)*/
/*1DB4	JSR	6148*/
/*1DBA	ADDQ.L	#4,A7*/
		f6148(e58d8[lf9a8]);
/*1DBC	MOVE.L	D3,-(A7)*/
/*1DBE	JSR	643C*/
/*1DC4	ADDQ.L	#4,A7*/
		f643c(d3);
/*1DC6	BRA.L	CE*/
	goto I00ce;
	case 9:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"ROUTPUT");
/*1DFE	MOVEA.L	A5,A0*/
/*1E00	SUBQ.L	#1,A0*/
/*1E02	MOVEQ	#0,D0*/
/*1E04	MOVE.B	(A0),D0*/
/*1E06	ASR.L	#5,D0*/
/*1E08	ANDI.L	#7,D0*/
/*1E0E	MOVE.L	D0,D7*/
		d7=(arg1[-1]>>5)&0x7;
		do
		{
/*1E10	MOVEQ	#0,D0*/
/*1E12	MOVE.B	(A5)+,D0*/
/*1E14	MOVE.L	D0,F9A8(A6)*/
			lf9a8= *arg1++;
/*1E18	CMPI.L	#80,F9A8(A6)	F9A8*/
/*1E20	BLT.S	1E38*/
			if (lf9a8>=128)
			{
/*1E22	MOVE.L	F9A8(A6),D0*/
/*1E26	SUBI.L	#80,D0*/
/*1E2C	ASL.L	#8,D0*/
/*1E2E	MOVEQ	#0,D1*/
/*1E30	MOVE.B	(A5)+,D1*/
/*1E32	OR.L	D0,D1*/
/*1E34	MOVE.L	D1,F9A8(A6)*/
				lf9a8=((lf9a8-128)<<8)|*arg1++;
			}
/*1E38	TST.L	10(A6)*/
/*1E3C	BEQ.S	1E5C*/
			if (arg3!=0)
			{
/*1E3E	MOVE.L	F9A8(A6),D0*/
/*1E42	ASL.L	#2,D0*/
/*1E44	LEA	58D8,A0*/
/*1E4A	ADDA.L	D0,A0*/
/*1E4C	MOVE.L	(A0),-(A7)*/
/*1E4E	JSR	6148*/
/*1E54	ADDQ.L	#4,A7*/
				f6148(e58d8[lf9a8]);
/*1E56	JSR	6516*/
				f6516();
			}
/*1E5C	MOVE.L	D7,-(A7)*/
/*1E5E	SUBQ.L	#1,D7*/
/*1E60	MOVE.L	(A7)+,D0*/
/*1E62	TST.L	D0*/
/*1E64	BNE.S	1E10*/
		} while (d7--!=0);
/*1E66	BRA.L	CE*/
		goto I00ce;
	case 10:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"MOVE");
/*1E9E	MOVEQ	#0,D0*/
/*1EA0	MOVE.B	(A5)+,D0*/
/*1EA2	MOVE.L	D0,F9F4(A6)*/
		lf9f4= *arg1++;
/*1EA6	CMPI.L	#80,F9F4(A6)	F9F4*/
/*1EAE	BLT.S	1EC6*/
		if (lf9f4>=128)
		{
/*1EB0	MOVE.L	F9F4(A6),D0*/
/*1EB4	SUBI.L	#80,D0*/
/*1EBA	ASL.L	#8,D0*/
/*1EBC	MOVEQ	#0,D1*/
/*1EBE	MOVE.B	(A5)+,D1*/
/*1EC0	OR.L	D0,D1*/
/*1EC2	MOVE.L	D1,F9F4(A6)*/
			lf9f4=((lf9f4-128)<<8)|*arg1++;
		}
/*1EC6	PEA	F9DC(A6)*/
/*1ECA	MOVE.L	F9F4(A6),-(A7)*/
/*1ECE	JSR	831E*/
/*1ED4	ADDQ.L	#8,A7*/
		f831e(lf9f4,&lf9dc);
/*1ED6	MOVEQ	#0,D0*/
/*1ED8	MOVE.B	(A5)+,D0*/
/*1EDA	MOVE.L	D0,F9F4(A6)*/
		lf9f4= *arg1++;
/*1EDE	CMPI.L	#80,F9F4(A6)	F9F4*/
/*1EE6	BLT.S	1EFE*/
		if (lf9f4>=128)
		{
/*1EE8	MOVE.L	F9F4(A6),D0*/
/*1EEC	SUBI.L	#80,D0*/
/*1EF2	ASL.L	#8,D0*/
/*1EF4	MOVEQ	#0,D1*/
/*1EF6	MOVE.B	(A5)+,D1*/
/*1EF8	OR.L	D0,D1*/
/*1EFA	MOVE.L	D1,F9F4(A6)*/
			lf9f4=((lf9f4-128)<<8)|*arg1++;
		}
/*1EFE	PEA	F9BC(A6)*/
/*1F02	MOVE.L	F9F4(A6),-(A7)*/
/*1F06	JSR	831E*/
/*1F0C	ADDQ.L	#8,A7*/
		f831e(lf9f4,&lf9bc);
/*1F0E	MOVE.L	14(A6),D0*/
/*1F12	SUB.L	D6,D0*/
/*1F14	ADDQ.L	#1,D0*/
/*1F16	MOVE.L	D0,-(A7)*/
/*1F18	MOVE.L	10(A6),-(A7)*/
/*1F1C	MOVE.L	C(A6),-(A7)*/
/*1F20	PEA	F9BC(A6)*/
/*1F24	PEA	F9DC(A6)*/
/*1F28	JSR	6BC8*/
/*1F2E	LEA	14(A7),A7*/
/*1F32	ADD.L	D0,D6*/
		d6+=f6bc8(&lf9dc,&lf9bc,arg2,arg3,arg4-d6+1);
/*1F34	CMP.L	14(A6),D6*/
/*1F38	BCS.L	CE*/
		if (d6<arg4)
			goto I00ce;
/*1F3C	MOVE.L	A3,-(A7)*/
/*1F3E	PEA	0*/
/*1F44	MOVE.L	(A7)+,D0*/
/*1F46	MOVE.L	(A7)+,D1*/
/*1F48	CMP.L	D1,D0*/
/*1F4A	BNE.S	1F68*/
		if (a3==0)
			assert("origcp!=startupcode");
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
/*1F9E	BRA.L	25F4*/
		goto I25f4;
	case 11:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"ERASE");
/*1FD6	MOVEQ	#0,D0*/
/*1FD8	MOVE.B	(A5)+,D0*/
/*1FDA	MOVE.L	D0,D3*/
		d3= *arg1++;
/*1FDC	CMPI.L	#80,D3*/
/*1FE2	BLT.S	1FF6*/
		if (d3>=128)
		{
/*1FE4	MOVE.L	D3,D0*/
/*1FE6	SUBI.L	#80,D0*/
/*1FEC	ASL.L	#8,D0*/
/*1FEE	MOVEQ	#0,D1*/
/*1FF0	MOVE.B	(A5)+,D1*/
/*1FF2	OR.L	D0,D1*/
/*1FF4	MOVE.L	D1,D3*/
			d3=((d3-128)<<8)|*arg1++;
		}
/*1FF6	MOVE.L	D3,D0*/
/*1FF8	ASL.L	#3,D0*/
/*1FFA	LEA	4DE8,A0*/
/*2000	ADDA.L	D0,A0*/
/*2002	MOVE.L	A0,-(A7)*/
/*2004	JSR	2786*/
/*200A	ADDQ.L	#4,A7*/
/*200C	MOVEA.L	D0,A0*/
/*200E	MOVEQ	#1,D0*/
/*2010	ADDQ.L	#8,A0*/
/*2012	MOVE.L	-(A0),-(A7)*/
/*2014	SUBQ.L	#1,D0*/
/*2016	BCC.S	2012*/
/*2018	MOVE.L	(A7)+,D0*/
/*201A	MOVE.L	(A7)+,D1*/
/*201C	MOVE.L	D0,F9A0(A6)*/
/*2020	MOVE.L	D1,F9A4(A6)*/
		lf9a0=f2786(&e4de8[d3]);
/*2024	CMPI.L	#2,F9A0(A6)	F9A0*/
/*202C	BEQ.S	204A*/
		if (lf9a0.i0000!=2)
			assert("result.e_typ==EV_REG");
/*204A	MOVE.L	F9A4(A6),-(A7)*/
/*204E	JSR	7406*/
/*2054	ADDQ.L	#4,A7*/
		f7406(lf9a0.i0004);
/*2056	BRA.L	CE*/
		goto I00ce;
	case 12:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"TOKREPLACE");
/*208E	MOVE.L	AD6C,D0*/
/*2094	CMP.L	24CC,D0*/
/*209A	BLE.S	20B8*/
		if (ead6c>e24cc)
			assert("stackheight>=tokpatlen");
/*20B8	MOVEA.L	A5,A0*/
/*20BA	SUBQ.L	#1,A0*/
/*20BC	MOVEQ	#0,D0*/
/*20BE	MOVE.B	(A0),D0*/
/*20C0	ASR.L	#5,D0*/
/*20C2	ANDI.L	#7,D0*/
/*20C8	MOVE.L	D0,F98C(A6)*/
		lf98c=(arg1[-1]>>5)&0x7;
		for (d7=0; d7<lf98c; d7++)
		{
/*20CC	MOVEQ	#0,D7*/
/*20CE	CMP.L	F98C(A6),D7*/
/*20D2	BGE.S	2132*/
/*20D4	MOVEQ	#0,D0*/
/*20D6	MOVE.B	(A5)+,D0*/
/*20D8	MOVE.L	D0,F9F4(A6)*/
			lf9f4= *arg1++;
/*20DC	CMPI.L	#80,F9F4(A6)	F9F4*/
/*20E4	BLT.S	20FC*/
			if (lf9f4>=128)
			{
/*20E6	MOVE.L	F9F4(A6),D0*/
/*20EA	SUBI.L	#80,D0*/
/*20F0	ASL.L	#8,D0*/
/*20F2	MOVEQ	#0,D1*/
/*20F4	MOVE.B	(A5)+,D1*/
/*20F6	OR.L	D0,D1*/
/*20F8	MOVE.L	D1,F9F4(A6)*/
				lf9f4=((lf9f4-128)<<8)|*arg1++;
			}
/*20FC	MOVE.L	D7,D0*/
/*20FE	ASL.L	#4,D0*/
/*2100	LEA	F8EC(A6),A0*/
/*2104	ADDA.L	D0,A0*/
/*2106	MOVE.L	A0,-(A7)*/
/*2108	MOVE.L	F9F4(A6),-(A7)*/
/*210C	JSR	831E*/
/*2112	ADDQ.L	#8,A7*/
			f831e(lf9f4,&lf8ec[d7]);
/*2114	MOVE.L	D7,D0*/
/*2116	ASL.L	#4,D0*/
/*2118	LEA	F8EC(A6),A0*/
/*211C	ADDA.L	D0,A0*/
/*211E	MOVE.L	#1,-(A7)*/
/*2124	MOVE.L	A0,-(A7)*/
/*2126	JSR	8C84*/
/*212C	ADDQ.L	#8,A7*/
			f8c84(&lf8ec[d7],1);
/*212E	ADDQ.L	#1,D7*/
/*2130	BRA.S	20CE*/
		}
		for (d7=0; d7<ead6c; d7++)
		{
/*2132	MOVEQ	#0,D7*/
/*2134	CMP.L	AD6C,D7*/
/*213A	BGE.S	216E*/
/*213C	TST.L	F8E0(A6)*/
/*2140	BNE.S	2164*/
			if (lf8e0==0)
			{
/*2142	MOVE.L	24CC,D0*/
/*2148	SUBQ.L	#1,D0*/
/*214A	ASL.L	#4,D0*/
/*214C	LEA	AAB4,A0*/
/*2152	ADDA.L	D0,A0*/
/*2154	MOVE.L	#FFFFFFFF,-(A7)*/
/*215A	MOVE.L	A0,-(A7)*/
/*215C	JSR	8C84*/
/*2162	ADDQ.L	#8,A7*/
				f8c84(&eaab4[e24cc-1],-1);
/*2164	SUBQ.L	#1,24CC*/
				e24cc--;
			}
/*216A	ADDQ.L	#1,D7*/
/*216C	BRA.S	2134*/
		}
		for (d7=0; d7<lf98c; d7++)
		{
/*216E	MOVEQ	#0,D7*/
/*2170	CMP.L	F98C(A6),D7*/
/*2174	BGE.S	21CA*/
/*2176	CMPI.L	#14,24CC	000024CC*/
/*2180	BLT.S	219E*/
			if (e24cc>=20)
				assert("stackheight<MAXFSTACK");
/*219E	MOVE.L	D7,D0*/
/*21A0	ASL.L	#4,D0*/
/*21A2	LEA	F8EC(A6),A0*/
/*21A6	ADDA.L	D0,A0*/
/*21A8	MOVE.L	24CC,D0*/
/*21AE	ASL.L	#4,D0*/
/*21B0	LEA	AAB4,A1*/
/*21B6	ADDA.L	D0,A1*/
/*21B8	MOVEQ	#3,D0*/
/*21BA	MOVE.L	(A0)+,(A1)+*/
/*21BC	SUBQ.L	#1,D0*/
/*21BE	BCC.S	21BA*/
			eaab4[e24cc]=lf8ec[d7];
/*21C0	ADDQ.L	#1,24CC*/
			e24cc++;
/*21C6	ADDQ.L	#1,D7*/
/*21C8	BRA.S	2170*/
		}
		for (d7=0; d7<e24d0; d7++)
		{
/*21CA	MOVEQ	#0,D7*/
/*21CC	CMP.L	24D0,D7*/
/*21D2	BGE.L	CE*/
/*21D6	MOVE.L	D7,D0*/
/*21D8	ASL.L	#2,D0*/
/*21DA	LEA	ABF4,A0*/
/*21E0	ADDA.L	D0,A0*/
/*21E2	MOVE.L	#0,-(A7)*/
/*21E8	MOVE.L	#FFFFFFFF,-(A7)*/
/*21EE	MOVE.L	(A0),-(A7)*/
/*21F0	JSR	7368*/
/*21F6	LEA	C(A7),A7*/
			f7368(eabf4[d7],-1,0);
/*21FA	ADDQ.L	#1,D7*/
/*21FC	BRA.S	21CC*/
		}
		goto I00ce;
	case 13:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"EMREPLACE");
/*2232	MOVEA.L	A5,A0*/
/*2234	SUBQ.L	#1,A0*/
/*2236	MOVEQ	#0,D0*/
/*2238	MOVE.B	(A0),D0*/
/*223A	ASR.L	#5,D0*/
/*223C	ANDI.L	#7,D0*/
/*2242	MOVE.L	D0,F8E8(A6)*/
		lf8e8=(arg1[-1]>>5)&0x7;
/*2246	LEA	AC28,A0*/
/*224C	MOVE.L	24DC,D0*/
/*2252	SUB.L	A0,D0*/
/*2254	MOVEQ	#10,D1*/
/*2256	JSR	AB30*/
/*225C	MOVE.L	D0,D5*/
		d5=e24dc-eac28;
/*225E	CMP.L	F8E8(A6),D5*/
/*2262	BGE.L	22F2*/
		if (d5<lf8e8)
		{
/*2266	MOVE.L	F8E8(A6),D0*/
/*226A	ADD.L	24D8,D0*/
/*2270	SUB.L	D5,D0*/
/*2272	CMPI.L	#14,D0*/
/*2278	BLT.S	2296*/
			if (lf8e8+e24d8-d5>=20)
				assert("nemlines+emrepplen-j<MAXEMLINES");
			for (d7=e24d8; d7>=0; d7--)
			{
/*2296	MOVE.L	24D8,D7*/
/*229C	TST.L	D7*/
/*229E	BLT.S	22CA*/
/*22A0	MOVE.L	D7,D0*/
/*22A2	ASL.L	#4,D0*/
/*22A4	LEA	AC28,A0*/
/*22AA	ADDA.L	D0,A0*/
/*22AC	MOVE.L	F8E8(A6),D0*/
/*22B0	ADD.L	D7,D0*/
/*22B2	SUB.L	D5,D0*/
/*22B4	ASL.L	#4,D0*/
/*22B6	LEA	AC28,A1*/
/*22BC	ADDA.L	D0,A1*/
/*22BE	MOVEQ	#3,D0*/
/*22C0	MOVE.L	(A0)+,(A1)+*/
/*22C2	SUBQ.L	#1,D0*/
/*22C4	BCC.S	22C0*/
				eac28[lf8e8+d7-d5]=eac28[d7];
/*22C6	SUBQ.L	#1,D7*/
/*22C8	BRA.S	229C*/
			}
/*22CA	MOVE.L	F8E8(A6),D0*/
/*22CE	SUB.L	D5,D0*/
/*22D0	ADD.L	24D8,D0*/
/*22D6	MOVE.L	D0,24D8*/
			e24d8+=lf8e8-d5;
/*22DC	MOVE.L	F8E8(A6),D0*/
/*22E0	SUB.L	D5,D0*/
/*22E2	ASL.L	#4,D0*/
/*22E4	MOVEA.L	24DC,A0*/
/*22EA	ADDA.L	D0,A0*/
/*22EC	MOVE.L	A0,24DC*/
			e24dc+=lf8e8-d5;
		}
/*22F2	MOVE.L	F8E8(A6),D0*/
/*22F6	ASL.L	#4,D0*/
/*22F8	NEG.L	D0*/
/*22FA	MOVEA.L	24DC,A0*/
/*2300	ADDA.L	D0,A0*/
/*2302	MOVE.L	A0,24DC*/
		e24dc-=lf8e8;
		for (d7=0; d7<lf8e8; d7++)
		{
/*2308	MOVEQ	#0,D7*/
/*230A	CMP.L	F8E8(A6),D7*/
/*230E	BGE.L	2460*/
/*2312	MOVEQ	#0,D0*/
/*2314	MOVE.B	(A5)+,D0*/
/*2316	MOVE.L	D0,F8E4(A6)*/
			lf8e4= *arg1++;
/*231A	CMPI.L	#80,F8E4(A6)	F8E4*/
/*2322	BLT.S	233A*/
			if (lf8e4>=128)
			{
/*2324	MOVE.L	F8E4(A6),D0*/
/*2328	SUBI.L	#80,D0*/
/*232E	ASL.L	#8,D0*/
/*2330	MOVEQ	#0,D1*/
/*2332	MOVE.B	(A5)+,D1*/
/*2334	OR.L	D0,D1*/
/*2336	MOVE.L	D1,F8E4(A6)*/
				lf8e4=((lf8e4-128)<<8)|*arg1++;
			}
/*233A	MOVEQ	#0,D0*/
/*233C	MOVE.B	(A5)+,D0*/
/*233E	MOVE.L	D0,D3*/
			d3= *arg1++;
/*2340	CMPI.L	#80,D3*/
/*2346	BLT.S	235A*/
			if (d3>=128)
			{
/*2348	MOVE.L	D3,D0*/
/*234A	SUBI.L	#80,D0*/
/*2350	ASL.L	#8,D0*/
/*2352	MOVEQ	#0,D1*/
/*2354	MOVE.B	(A5)+,D1*/
/*2356	OR.L	D0,D1*/
/*2358	MOVE.L	D1,D3*/
				d3=((d3-128)<<8)|*arg1++;
			}
/*235A	MOVE.L	D7,D0*/
/*235C	ASL.L	#4,D0*/
/*235E	MOVEA.L	24DC,A0*/
/*2364	ADDA.L	D0,A0*/
/*2366	MOVE.L	F8E4(A6),(A0)*/
			e24dc[d7].i0000=lf8e4;
/*236A	MOVE.L	D3,D0*/
/*236C	ASL.L	#3,D0*/
/*236E	LEA	4DE8,A0*/
/*2374	ADDA.L	D0,A0*/
/*2376	MOVE.L	A0,-(A7)*/
/*2378	JSR	2786*/
/*237E	ADDQ.L	#4,A7*/
/*2380	MOVEA.L	D0,A0*/
/*2382	MOVEQ	#1,D0*/
/*2384	ADDQ.L	#8,A0*/
/*2386	MOVE.L	-(A0),-(A7)*/
/*2388	SUBQ.L	#1,D0*/
/*238A	BCC.S	2386*/
/*238C	MOVE.L	(A7)+,D0*/
/*238E	MOVE.L	(A7)+,D1*/
/*2390	MOVE.L	D0,F9A0(A6)*/
/*2394	MOVE.L	D1,F9A4(A6)*/
			lf9a0=f2786(&e4de8[d3]);
/*2398	MOVE.L	F9A0(A6),-(A7)*/
/*239C	BRA.L	244C*/
			switch(lf9a0.i0000)
			{
			default:
				assert("FALSE");
			case 0:
/*23BC	MOVE.L	D7,D0*/
/*23BE	ASL.L	#4,D0*/
/*23C0	MOVEA.L	24DC,A0*/
/*23C6	ADDA.L	D0,A0*/
/*23C8	CLR.L	4(A0)*/
				e24dc[d7].i0004[0]=0;
/*23CC	MOVE.L	D7,D0*/
/*23CE	ASL.L	#4,D0*/
/*23D0	MOVEA.L	24DC,A0*/
/*23D6	ADDA.L	D0,A0*/
/*23D8	CLR.L	8(A0)*/
				e24dc[d7].i0004[1]=0;
/*23DC	BRA.L	245A*/
				break;
			case 1:
/*23E0	MOVE.L	D7,D0*/
/*23E2	ASL.L	#4,D0*/
/*23E4	MOVEA.L	24DC,A0*/
/*23EA	ADDA.L	D0,A0*/
/*23EC	MOVE.L	#1,4(A0)	0004*/
				e24dc[d7].i0004[0]=1;
/*23F4	MOVE.L	F9A4(A6),-(A7)*/
/*23F8	JSR	26C2*/
/*23FE	ADDQ.L	#4,A7*/
/*2400	MOVE.L	D7,D1*/
/*2402	ASL.L	#4,D1*/
/*2404	MOVEA.L	24DC,A0*/
/*240A	ADDA.L	D1,A0*/
/*240C	MOVE.L	D0,8(A0)*/
				e24dc[d7].i0004[1]=f26c2(lf9a0.i0004);
/*2410	MOVE.L	D7,D0*/
/*2412	ASL.L	#4,D0*/
/*2414	MOVEA.L	24DC,A0*/
/*241A	ADDA.L	D0,A0*/
/*241C	MOVE.L	F9A4(A6),C(A0)*/
				e24dc[d7].i0004[2]=lf9a0.i0004;
/*2422	BRA.S	245A*/
				break;
			case 3:
/*2424	MOVE.L	D7,D0*/
/*2426	ASL.L	#4,D0*/
/*2428	MOVEA.L	24DC,A0*/
/*242E	ADDA.L	D0,A0*/
/*2430	MOVE.L	#2,4(A0)	0004*/
				e24dc[d7].i0004[0]=2;
/*2438	MOVE.L	D7,D0*/
/*243A	ASL.L	#4,D0*/
/*243C	MOVEA.L	24DC,A0*/
/*2442	ADDA.L	D0,A0*/
/*2444	MOVE.L	F9A4(A6),8(A0)*/
				e24dc[d7].i0004[1]=lf9a0.i0004;
/*244A	BRA.S	245A*/
				break;
/*244C	LEA	14,A0*/
/*2452	MOVE.L	(A7)+,D0*/
/*2454	JMP	AB0C*/
			}
/*245A	ADDQ.L	#1,D7*/
/*245C	BRA.L	230A*/
		}
/*2460	TST.L	10(A6)*/
/*2464	BNE.L	CE*/
		if (arg3==0)
		{
/*2468	MOVE.L	C(A6),D0*/
/*246C	ADD.L	F8E8(A6),D0*/
/*2470	MOVE.L	D0,C(A6)*/
			arg2+=lf8e8;
		}
/*2474	BRA.L	CE*/
		goto I00ce;
	case 14:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"COST");
/*24AC	MOVEQ	#0,D0*/
/*24AE	MOVE.B	(A5)+,D0*/
/*24B0	MOVE.L	D0,F998(A6)*/
		lf998= *arg1++;
/*24B4	CMPI.L	#80,F998(A6)	F998*/
/*24BC	BLT.S	24D4*/
		if (lf998>=128)
		{
/*24BE	MOVE.L	F998(A6),D0*/
/*24C2	SUBI.L	#80,D0*/
/*24C8	ASL.L	#8,D0*/
/*24CA	MOVEQ	#0,D1*/
/*24CC	MOVE.B	(A5)+,D1*/
/*24CE	OR.L	D0,D1*/
/*24D0	MOVE.L	D1,F998(A6)*/
			lf998=((lf998-128)<<8)|*arg1++;
		}
/*24D4	MOVEQ	#0,D0*/
/*24D6	MOVE.B	(A5)+,D0*/
/*24D8	MOVE.L	D0,F99C(A6)*/
		lf99c= *arg1++;
/*24DC	CMPI.L	#80,F99C(A6)	F99C*/
/*24E4	BLT.S	24FC*/
		if (lf99c>=128)
		{
/*24E6	MOVE.L	F99C(A6),D0*/
/*24EA	SUBI.L	#80,D0*/
/*24F0	ASL.L	#8,D0*/
/*24F2	MOVEQ	#0,D1*/
/*24F4	MOVE.B	(A5)+,D1*/
/*24F6	OR.L	D0,D1*/
/*24F8	MOVE.L	D1,F99C(A6)*/
			lf99c=((lf99c-128)<<8)|*arg1++;
		}
/*24FC	MOVE.L	F99C(A6),-(A7)*/
/*2500	MOVE.L	F998(A6),-(A7)*/
/*2504	JSR	8B44*/
/*250A	ADDQ.L	#8,A7*/
/*250C	ADD.L	D0,D6*/
		d6+=f8b44(lf998,lf99c);
/*250E	CMP.L	14(A6),D6*/
/*2512	BCS.L	CE*/
		if (d6<arg4)
			goto I00ce;
/*2516	MOVE.L	A3,-(A7)*/
/*2518	PEA	0*/
/*251E	MOVE.L	(A7)+,D0*/
/*2520	MOVE.L	(A7)+,D1*/
/*2522	CMP.L	D1,D0*/
/*2524	BNE.S	2542*/
		if (a3==0)
			assert("origcp!=startupcode");
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"BROKE");
		goto I25f4;
	case 17:
/*257C	TST.L	10(A6)*/
/*2580	BEQ.L	CE*/
		if (arg3!=0)
		{
/*2584	JSR	54DA*/
			f54da();
/*258A	JSR	5E8C*/
			f5e8c();
		}
/*2590	BRA.L	CE*/
		goto I00ce;
	case 15:
		if (debug)
			fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,"RETURN");
/*25C8	MOVE.L	A3,-(A7)*/
/*25CA	PEA	0*/
/*25D0	MOVE.L	(A7)+,D0*/
/*25D2	MOVE.L	(A7)+,D1*/
/*25D4	CMP.L	D1,D0*/
/*25D6	BNE.S	25F4*/
		if (a3==0)
			assert("origcp!=startupcode");
I25f4:
/*25F4	SUBQ.L	#1,10*/
		cglevel--;
/*25FA	MOVE.L	D6,-(A7)*/
/*25FC	BRA.S	260C*/
		return(d6);
/*25FE	LEA	34,A0*/
/*2604	MOVE.L	(A7)+,D0*/
/*2606	JMP	AAE4@.csa4@*/
/*260C	MOVE.L	(A7)+,D0*/
/*260E	MOVEM.L	(A7)+,D3/D4/D5/D6/D7/A2/A3/A4/A5*/
/*2612	UNLK	A6*/
/*2614	RTS*/
/*2616	*/
	}
}
