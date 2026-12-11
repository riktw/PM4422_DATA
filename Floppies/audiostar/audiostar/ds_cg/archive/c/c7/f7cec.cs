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
	int i0000,i0004,i0008;
	struct struct16 s16_000c;
	int i001c;
};

#define	qsort	fa618

int f7c90();

#define	nstrent		e1e74
#define	tokens		e4bb8
#define	rstructs	e4998

extern int nstrent,e24cc,e24d8,ea2e4[];
extern struct struct16 eaab4[],eac28[];
extern struct struct20 tokens[];
extern struct struct32 rstructs[];

f7cec()
{
	int d7;
	int *a5,*a4;
	struct struct20 *lfff0;
	struct struct32 *lffec;
	struct struct16 *a3,*a2;
	char lfdf0[500];

/*7CEC	TST.B	FD5C(A7)*/
/*7CF0	LINK	A6,#FDF0*/
/*7CF4	MOVEM.L	A5/A4/A3/A2/D7,-(A7)*/
/*7CF8	CMPI.L	#C8,1E74*/
/*7D02	BLT.L	7F40*/
	if (nstrent<200)
		return;
/*7D06	PEA	7C90*/
/*7D0A	MOVE.L	#4,-(A7)*/
/*7D10	MOVE.L	1E74,-(A7)*/
/*7D16	PEA	A2E4*/
/*7D1C	JSR	A618*/
/*7D22	LEA	10(A7),A7*/
	qsort(ea2e4,nstrent,4,f7c90);
	for (d7=0; d7<nstrent; d7++)
	{
/*7D26	MOVEQ	#0,D7*/
/*7D28	CMP.L	1E74,D7*/
/*7D2E	BGE.S	7D3E*/
/*7D30	LEA	FDF0(A6),A0*/
/*7D34	ADDA.L	D7,A0*/
/*7D36	MOVE.B	#0,(A0)*/
		lfdf0[d7]=0;
/*7D3A	ADDQ.L	#1,D7*/
/*7D3C	BRA.S	7D28*/
	}
	for (a2=eac28; a2<&eac28[e24d8]; a2++)
	{
/*7D3E	LEA	AC28,A0*/
/*7D44	MOVEA.L	A0,A2*/
/*7D46	MOVE.L	24D8,D0*/
/*7D4C	ASL.L	#4,D0*/
/*7D4E	LEA	AC28,A0*/
/*7D54	ADDA.L	D0,A0*/
/*7D56	MOVE.L	A0,D1*/
/*7D58	MOVE.L	A2,D0*/
/*7D5A	JSR	AAD0@.cmp@*/
/*7D60	TST.L	D0*/
/*7D62	BGE.S	7D7A*/
/*7D64	PEA	FDF0(A6)*/
/*7D68	MOVE.L	8(A2),-(A7)*/
/*7D6C	JSR	7F48*/
/*7D70	ADDQ.L	#8,A7*/
		f7f48(a2->i0004[1],lfdf0);
/*7D72	ADDA.L	#10,A2*/
/*7D78	BRA.S	7D46*/
	}
	for (a3=eaab4; a3<&eaab4[e24cc]; a3++)
	{
/*7D7A	LEA	AAB4,A0*/
/*7D80	MOVEA.L	A0,A3*/
/*7D82	MOVE.L	24CC,D0*/
/*7D88	ASL.L	#4,D0*/
/*7D8A	LEA	AAB4,A0*/
/*7D90	ADDA.L	D0,A0*/
/*7D92	MOVE.L	A0,D1*/
/*7D94	MOVE.L	A3,D0*/
/*7D96	JSR	AAD0*/
/*7D9C	TST.L	D0*/
/*7D9E	BGE.L	7E02*/
/*7DA2	CMPI.L	#FFFFFFFF,(A3)*/
/*7DA8	BEQ.S	7DFA*/
		if (a3->i0000==-1)
			continue;
/*7DAA	MOVEQ	#14,D1*/
/*7DAC	MOVE.L	(A3),D0*/
/*7DAE	JSR	ABB8*/
/*7DB4	LEA	4BB8,A0*/
/*7DBA	ADDA.L	D0,A0*/
/*7DBC	MOVE.L	A0,FFF0(A6)*/
		lfff0= &tokens[a3->i0000];
		for (d7=0; d7<3; d7++)
		{
/*7DC0	MOVEQ	#0,D7*/
/*7DC2	CMPI.L	#3,D7*/
/*7DC8	BGE.S	7DFA*/
/*7DCA	MOVEA.L	FFF0(A6),A0*/
/*7DCE	LEA	C(A0),A0*/
/*7DD2	ADDA.L	D7,A0*/
/*7DD4	MOVEQ	#0,D0*/
/*7DD6	MOVE.B	(A0),D0*/
/*7DD8	CMPI.L	#3,D0*/
/*7DDE	BNE.S	7DF6*/
			if (lfff0->c000c[d7]==3)
			{
/*7DE0	MOVEA.L	A3,A0*/
/*7DE2	ADDQ.L	#4,A0*/
/*7DE4	MOVE.L	D7,D0*/
/*7DE6	ASL.L	#2,D0*/
/*7DE8	ADDA.L	D0,A0*/
/*7DEA	PEA	FDF0(A6)*/
/*7DEE	MOVE.L	(A0),-(A7)*/
/*7DF0	JSR	7F48*/
/*7DF4	ADDQ.L	#8,A7*/
				f7f48(a3->i0004[d7],lfdf0);
			}
/*7DF6	ADDQ.L	#1,D7*/
/*7DF8	BRA.S	7DC2*/
		}
/*7DFA	ADDA.L	#10,A3*/
/*7E00	BRA.S	7D82*/
	}
	for (lffec=rstructs; lffec<rstructs+17; lffec++)
	{
/*7E02	LEA	4998,A0*/
/*7E08	MOVE.L	A0,FFEC(A6)*/
/*7E0C	MOVE.L	FFEC(A6),-(A7)*/
/*7E10	PEA	4BB8*/
/*7E16	MOVE.L	(A7)+,D1*/
/*7E18	MOVE.L	(A7)+,D0*/
/*7E1A	JSR	AAD0*/
/*7E20	TST.L	D0*/
/*7E22	BGE.L	7EB0*/
/*7E26	MOVEA.L	FFEC(A6),A0*/
/*7E2A	LEA	C(A0),A0*/
/*7E2E	MOVEA.L	A0,A3*/
		a3= &lffec->s16_000c;
/*7E30	CMPI.L	#FFFFFFFF,(A3)*/
/*7E36	BNE.S	7E54*/
		if (a3->i0000== -1)
		{
/*7E38	MOVE.L	#6D,-(A7)*/
/*7E3E	PEA	1ED8*/
/*7E44	PEA	1EC4@"tp->t_token != -1"@*/
/*7E4A	JSR	932C*/
/*7E50	LEA	C(A7),A7*/
			assert("tp->t_token != -1");
		}
/*7E54	MOVEQ	#14,D1*/
/*7E56	MOVE.L	(A3),D0*/
/*7E58	JSR	ABB8*/
/*7E5E	LEA	4BB8,A0*/
/*7E64	ADDA.L	D0,A0*/
/*7E66	MOVE.L	A0,FFF0(A6)*/
		lfff0= &tokens[a3->i0000];
		for (d7=0; d7<3; d7++)
		{
/*7E6A	MOVEQ	#0,D7*/
/*7E6C	CMPI.L	#3,D7*/
/*7E72	BGE.S	7EA4*/
/*7E74	MOVEA.L	FFF0(A6),A0*/
/*7E78	LEA	C(A0),A0*/
/*7E7C	ADDA.L	D7,A0*/
/*7E7E	MOVEQ	#0,D0*/
/*7E80	MOVE.B	(A0),D0*/
/*7E82	CMPI.L	#3,D0*/
/*7E88	BNE.S	7EA0*/
			if (lfff0->c000c[d7]==3)
			{
/*7E8A	MOVEA.L	A3,A0*/
/*7E8C	ADDQ.L	#4,A0*/
/*7E8E	MOVE.L	D7,D0*/
/*7E90	ASL.L	#2,D0*/
/*7E92	ADDA.L	D0,A0*/
/*7E94	PEA	FDF0(A6)*/
/*7E98	MOVE.L	(A0),-(A7)*/
/*7E9A	JSR	7F48*/
/*7E9E	ADDQ.L	#8,A7*/
				f7f48(a3->i0004[d7],lfdf0);
			}
/*7EA0	ADDQ.L	#1,D7*/
/*7EA2	BRA.S	7E6C*/
		}
/*7EA4	ADDI.L	#20,FFEC(A6)*/
/*7EAC	BRA.L	7E0C*/
	}
	for (d7=0; d7<nstrent; d7++)
	{
/*7EB0	MOVEQ	#0,D7*/
/*7EB2	CMP.L	1E74,D7*/
/*7EB8	BGE.S	7EEE*/
/*7EBA	LEA	FDF0(A6),A0*/
/*7EBE	ADDA.L	D7,A0*/
/*7EC0	MOVEQ	#0,D0*/
/*7EC2	MOVE.B	(A0),D0*/
/*7EC4	TST.L	D0*/
/*7EC6	BNE.S	7EEA*/
		if (lfdf0[d7]==0)
		{
/*7EC8	MOVE.L	D7,D0*/
/*7ECA	ASL.L	#2,D0*/
/*7ECC	LEA	A2E4,A0*/
/*7ED2	ADDA.L	D0,A0*/
/*7ED4	MOVE.L	(A0),-(A7)*/
/*7ED6	JSR	7BE8*/
/*7EDA	ADDQ.L	#4,A7*/
			f7be8(ea2e4[d7]);
/*7EDC	MOVE.L	D7,D0*/
/*7EDE	ASL.L	#2,D0*/
/*7EE0	LEA	A2E4,A0*/
/*7EE6	ADDA.L	D0,A0*/
/*7EE8	CLR.L	(A0)*/
			ea2e4[d7]=0;
		}
/*7EEA	ADDQ.L	#1,D7*/
/*7EEC	BRA.S	7EB2*/
	}
	for (a4=ea2e4,a5=ea2e4; a5<&ea2e4[nstrent]; a5++)
	{
/*7EEE	LEA	A2E4,A0*/
/*7EF4	MOVEA.L	A0,A4*/
/*7EF6	LEA	A2E4,A0*/
/*7EFC	MOVEA.L	A0,A5*/
/*7EFE	MOVE.L	1E74,D0*/
/*7F04	ASL.L	#2,D0*/
/*7F06	LEA	A2E4,A0*/
/*7F0C	ADDA.L	D0,A0*/
/*7F0E	MOVE.L	A0,D1*/
/*7F10	MOVE.L	A5,D0*/
/*7F12	JSR	AAD0*/
/*7F18	TST.L	D0*/
/*7F1A	BGE.S	7F28*/
/*7F1C	TST.L	(A5)*/
/*7F1E	BEQ.S	7F24*/
		if (*a5!=0)
		{
/*7F20	MOVE.L	(A5),(A4)*/
/*7F22	ADDQ.L	#4,A4*/
			*a4++= *a5;
		}
/*7F24	ADDQ.L	#4,A5*/
/*7F26	BRA.S	7EFE*/
	}
/*7F28	LEA	A2E4,A0*/
/*7F2E	MOVE.L	A4,D0*/
/*7F30	SUB.L	A0,D0*/
/*7F32	MOVEQ	#4,D1*/
/*7F34	JSR	AB30*/
/*7F3A	MOVE.L	D0,1E74*/
	nstrent=a4-ea2e4;
/*7F40	MOVEM.L	(A7)+,D7/A2/A3/A4/A5*/
/*7F44	UNLK	A6*/
/*7F46	RTS*/
}
