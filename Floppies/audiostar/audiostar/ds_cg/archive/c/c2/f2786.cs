extern int e24cc,e24e0;

extern int eabf4[];

extern char e0780[];
extern char *e58d8[];
struct leaf
{
	int e_typ;
	int i1_2;
};
struct token
{
	int i0000,i0004,i0008;
	char t_type[4];
	int t_format;
};
struct node
{
	short s0000;
	short ex_rnode;
	short s0004;
	short s0006;
};

struct struct16 {int t_token,i0004[2],i000c;};

extern struct leaf e07c0,eac00[],e4de8[];
extern struct token tokens[];
extern struct struct16 ead68[],eaab4[],*e24d4;

char *f6740();

struct leaf f2786(node)
struct node *node;
{
	struct leaf lfff8,lfff0,lffe8;
	struct struct16 *tp;
	char *a3;
	int d7,d6,d5,d4,d3;


/*278A	LINK	A6,#H'FFCC'*/
/*278E	MOVEM.L	A5/A4/A3/D7/D6/D5/D4/D3,-(A7)*/
/*2792	MOVEA.L	H'0008'(A6),A5*/
/*2796	MOVEA.L	A5,A0*/
/*2798	ADDQ.L	#H'4',A0*/
/*279A	MOVEQ	#H'0000',D0*/
/*279C	MOVE.W	(A0),D0*/
/*279E	EXT.L	D0*/
/*27A0	LEA	H'00000780',A0*/
/*27A6	ADDA.L	D0,A0*/
/*27A8	MOVEQ	#H'0000',D0*/
/*27AA	MOVE.B	(A0),D0*/
/*27AC	MOVE.L	D0,D5*/
	d5=e0780[node->s0004];
/*27AE	MOVEQ	#H'0001',D0*/
/*27B0	AND.L	D5,D0*/
/*27B2	TST.L	D0*/
/*27B4	BEQ.S	H'00280C'*/
	if ((d5&1)!=0)
	{
/*27B6	MOVEQ	#H'0000',D0*/
/*27B8	MOVE.W	(A5),D0*/
/*27BA	EXT.L	D0*/
/*27BC	ASL.L	#H'3',D0*/
/*27BE	LEA	H'00004DE8',A0*/
/*27C4	ADDA.L	D0,A0*/
/*27C6	MOVE.L	A0,-(A7)*/
/*27C8	JSR	H'002786'!recursive!!!*/
/*27CC	ADDQ.L	#H'4',A7*/
/*27CE	MOVEA.L	D0,A0*/
/*27D0	MOVEQ	#H'0001',D0*/
/*27D2	ADDQ.L	#H'8',A0*/
/*27D4	MOVE.L	-(A0),-(A7)*/
/*27D6	SUBQ.L	#H'1',D0*/
/*27D8	BCC.S	H'0027D4'*/
/*27DA	MOVE.L	(A7)+,D0*/
/*27DC	MOVE.L	(A7)+,D1*/
/*27DE	MOVE.L	D0,H'FFF8'(A6)*/
/*27E2	MOVE.L	D1,H'FFFC'(A6)*/
		lfff8=f2786(&e4de8[node->s0000]);
/*27E6	MOVEQ	#H'0002',D0*/
/*27E8	AND.L	D5,D0*/
/*27EA	TST.L	D0*/
/*27EC	BEQ.S	H'00280C'*/
/*27EE	TST.L	H'FFF8'(A6)*/
/*27F2	BNE.S	H'00280C'*/
		if ((d5&2)!=0 && lfff8.e_typ==0)
		{
/*27F4	MOVE.L	H'000007C0',H'00009BC0'	00009BC0*/
/*27FE	MOVE.L	H'000007C4',H'00009BC4'	00009BC4*/
/*2808	BRA.L	H'003856'*/
			return(e07c0);
		}
	}
/*280C	MOVEQ	#H'0004',D0*/
/*280E	AND.L	D5,D0*/
/*2810	TST.L	D0*/
/*2812	BEQ.L	H'002870'*/
	if ((d5&4)!=0)
	{
/*2816	MOVEA.L	A5,A0*/
/*2818	ADDQ.L	#H'2',A0*/
/*281A	MOVEQ	#H'0000',D0*/
/*281C	MOVE.W	(A0),D0*/
/*281E	EXT.L	D0*/
/*2820	ASL.L	#H'3',D0*/
/*2822	LEA	H'00004DE8',A0*/
/*2828	ADDA.L	D0,A0*/
/*282A	MOVE.L	A0,-(A7)*/
/*282C	JSR	H'002786'*/
/*2830	ADDQ.L	#H'4',A7*/
/*2832	MOVEA.L	D0,A0*/
/*2834	MOVEQ	#H'0001',D0*/
/*2836	ADDQ.L	#H'8',A0*/
/*2838	MOVE.L	-(A0),-(A7)*/
/*283A	SUBQ.L	#H'1',D0*/
/*283C	BCC.S	H'002838'*/
/*283E	MOVE.L	(A7)+,D0*/
/*2840	MOVE.L	(A7)+,D1*/
/*2842	MOVE.L	D0,H'FFF0'(A6)*/
/*2846	MOVE.L	D1,H'FFF4'(A6)*/
		lfff0=f2786(&e4de8[node->ex_rnode]);
/*284A	MOVEQ	#H'0008',D0*/
/*284C	AND.L	D5,D0*/
/*284E	TST.L	D0*/
/*2850	BEQ.S	H'002870'*/
/*2852	TST.L	H'FFF0'(A6)*/
/*2856	BNE.S	H'002870'*/
		if ((d5&8)!=0 && lfff0.e_typ==0)
		{
/*2858	MOVE.L	H'000007C0',H'00009BC0'	00009BC0*/
/*2862	MOVE.L	H'000007C4',H'00009BC4'	00009BC4*/
/*286C	BRA.L	H'003856'*/
			return(e07c0);
		}
	}
/*2870	MOVE.L	#H'00000001',H'FFE8'(A6)	FFE8*/
	lffe8.e_typ=1;
/*2878	MOVEA.L	A5,A0*/
/*287A	ADDQ.L	#H'4',A0*/
/*287C	MOVEQ	#H'0000',D0*/
/*287E	MOVE.W	(A0),D0*/
/*2880	MOVE.L	D0,-(A7)*/
/*2882	BRA.L	H'003848'*/
	switch(node->s0004)
	{
	default:
			assert("FALSE");
	case 0:
/*28A2	MOVEQ	#H'0000',D0*/
/*28A4	MOVE.W	(A5),D0*/
/*28A6	EXT.L	D0*/
/*28A8	TST.L	D0*/
/*28AA	BEQ.S	H'0028C8'*/
			if (node->s0000!=0)
			{
/*28AC	MOVEQ	#H'0000',D0*/
/*28AE	MOVE.W	(A5),D0*/
/*28B0	EXT.L	D0*/
/*28B2	MOVE.L	H'000024CC',D1*/
/*28B8	SUB.L	D0,D1*/
/*28BA	ASL.L	#H'4',D1*/
/*28BC	LEA	H'0000AAB4',A0*/
/*28C2	ADDA.L	D1,A0*/
/*28C4	MOVEA.L	A0,A4*/
				tp= &eaab4[e24cc-node->s0000];
/*28C6	BRA.S	H'0028CE'*/
			}
			else
			{
/*28C8	MOVEA.L	H'000024D4',A4*/
				tp=e24d4;
			}
/*28CE	MOVEQ	#H'0014',D1*/
/*28D0	MOVE.L	(A4),D0*/
/*28D2	JSR	H'0000ABB8'*/
/*28D8	LEA	H'00004BB8',A0*/
/*28DE	ADDA.L	D0,A0*/
/*28E0	LEA	H'000C'(A0),A0*/
/*28E4	MOVEA.L	A5,A1*/
/*28E6	ADDQ.L	#H'2',A1*/
/*28E8	MOVEQ	#H'0000',D0*/
/*28EA	MOVE.W	(A1),D0*/
/*28EC	EXT.L	D0*/
/*28EE	SUBQ.L	#H'1',D0*/
/*28F0	ADDA.L	D0,A0*/
/*28F2	MOVEQ	#H'0000',D0*/
/*28F4	MOVE.B	(A0),D0*/
/*28F6	MOVE.L	D0,H'FFE8'(A6)*/
			lffe8.e_typ=tokens[tp->t_token].t_type[node->ex_rnode-1];
/*28FA	MOVE.L	H'FFE8'(A6),-(A7)*/
/*28FE	BRA.L	H'00296C'*/
			switch(lffe8.e_typ)
			{
			default:
					assert("FALSE");
			case 1:
/*291E	MOVEA.L	A4,A0*/
/*2920	ADDQ.L	#H'4',A0*/
/*2922	MOVEA.L	A5,A1*/
/*2924	ADDQ.L	#H'2',A1*/
/*2926	MOVEQ	#H'0000',D0*/
/*2928	MOVE.W	(A1),D0*/
/*292A	EXT.L	D0*/
/*292C	SUBQ.L	#H'1',D0*/
/*292E	ASL.L	#H'2',D0*/
/*2930	MOVE.L	H'00'(A0,D0.L),H'FFEC'(A6)*/
					lffe8.i1_2=tp->i0004[node->ex_rnode-1];
/*2936	BRA.S	H'00297A'*/
					break;
			case 3:
/*2938	MOVEA.L	A4,A0*/
/*293A	ADDQ.L	#H'4',A0*/
/*293C	MOVEA.L	A5,A1*/
/*293E	ADDQ.L	#H'2',A1*/
/*2940	MOVEQ	#H'0000',D0*/
/*2942	MOVE.W	(A1),D0*/
/*2944	EXT.L	D0*/
/*2946	SUBQ.L	#H'1',D0*/
/*2948	ASL.L	#H'2',D0*/
/*294A	MOVE.L	H'00'(A0,D0.L),H'FFEC'(A6)*/
					lffe8.i1_2=tp->i0004[node->ex_rnode-1];
/*2950	BRA.S	H'00297A'*/
					break;
			case 2:
/*2952	MOVEA.L	A4,A0*/
/*2954	ADDQ.L	#H'4',A0*/
/*2956	MOVEA.L	A5,A1*/
/*2958	ADDQ.L	#H'2',A1*/
/*295A	MOVEQ	#H'0000',D0*/
/*295C	MOVE.W	(A1),D0*/
/*295E	EXT.L	D0*/
/*2960	SUBQ.L	#H'1',D0*/
/*2962	ASL.L	#H'2',D0*/
/*2964	MOVE.L	H'00'(A0,D0.L),H'FFEC'(A6)*/
					lffe8.i1_2=tp->i0004[node->ex_rnode-1];
/*296A	BRA.S	H'00297A'*/
					break;
/*296C	LEA	H'000007F0',A0*/
/*2972	MOVE.L	(A7)+,D0*/
/*2974	JMP	H'0000AB0C'*/
		} /* end level 2 switch */
/*297A	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2982	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*298A	BRA.L	H'003856'*/
		return(lffe8);
	case 1:
/*298E	MOVEQ	#H'0000',D0*/
/*2990	MOVE.W	(A5),D0*/
/*2992	EXT.L	D0*/
/*2994	SUBQ.L	#H'1',D0*/
/*2996	ASL.L	#H'3',D0*/
/*2998	LEA	H'0000AC00',A0*/
/*299E	ADDA.L	D0,A0*/
/*29A0	MOVEQ	#H'0001',D0*/
/*29A2	ADDQ.L	#H'8',A0*/
/*29A4	MOVE.L	-(A0),-(A7)*/
/*29A6	SUBQ.L	#H'1',D0*/
/*29A8	BCC.S	H'0029A4'*/
/*29AA	MOVE.L	(A7)+,D0*/
/*29AC	MOVE.L	(A7)+,D1*/
/*29AE	MOVE.L	D0,H'00009BC0'*/
/*29B4	MOVE.L	D1,H'00009BC4'*/
/*29BA	BRA.L	H'003856'*/
			return(eac00[node->s0000-1]);
	case 2:
/*29BE	MOVE.L	#H'00000001',H'FFE8'(A6)	FFE8*/
			lffe8.e_typ=1;
/*29C6	MOVEA.L	A5,A0*/
/*29C8	ADDQ.L	#H'2',A0*/
/*29CA	MOVEQ	#H'0000',D0*/
/*29CC	MOVE.W	(A0),D0*/
/*29CE	EXT.L	D0*/
/*29D0	MOVEQ	#H'0010',D1*/
/*29D2	ASL.L	D1,D0*/
/*29D4	MOVEQ	#H'0000',D1*/
/*29D6	MOVE.W	(A5),D1*/
/*29D8	EXT.L	D1*/
/*29DA	ANDI.L	#H'0000FFFF',D1*/
/*29E0	OR.L	D0,D1*/
/*29E2	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=(node->ex_rnode<<16)|(node->s0000&0xffff);
/*29E6	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*29EE	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*29F6	BRA.L	H'003856'*/
			return(lffe8);
	case 36:
/*29FA	MOVE.L	#H'00000002',H'FFE8'(A6)	FFE8*/
			lffe8.e_typ=2;
/*2A02	MOVEQ	#H'0000',D0*/
/*2A04	MOVE.W	(A5),D0*/
/*2A06	EXT.L	D0*/
/*2A08	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=node->s0000;
/*2A0C	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2A14	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2A1C	BRA.L	H'003856'*/
			return(lffe8);
	case 3:
/*2A20	MOVE.L	#H'00000002',H'FFE8'(A6)	FFE8*/
			lffe8.e_typ=2;
/*2A28	MOVEQ	#H'0000',D0*/
/*2A2A	MOVE.W	(A5),D0*/
/*2A2C	EXT.L	D0*/
/*2A2E	SUBQ.L	#H'1',D0*/
/*2A30	ASL.L	#H'2',D0*/
/*2A32	LEA	H'0000ABF4',A0*/
/*2A38	MOVE.L	H'00'(A0,D0.L),H'FFEC'(A6)*/
			lffe8.i1_2=eabf4[node->s0000-1];
/*2A3E	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2A46	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2A4E	BRA.L	H'003856'*/
			return(lffe8);
	case 4:
/*2A52	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*2A5A	BNE.S	H'002A66'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*2A82	MOVE.L	#H'00000001',H'FFE8'(A6)	FFE8*/
			lffe8.e_typ=1;
/*2A8A	TST.L	H'FFFC'(A6)*/
/*2A8E	BLT.S	H'002AA0'*/
			if (lfff8.i1_2>=0)
			{
/*2A90	MOVEQ	#H'0001',D0*/
/*2A92	TST.L	H'FFF4'(A6)*/
/*2A96	BGE.S	H'002A9A'*/
/*2A98	CLR.B	D0*/
/*2A9A	MOVE.L	D0,H'FFEC'(A6)*/
				lffe8.i1_2=(lfff0.i1_2>=0);
/*2A9E	BRA.S	H'002AAE'*/
			}
			else
			{
/*2AA0	MOVEQ	#H'0001',D0*/
/*2AA2	TST.L	H'FFF4'(A6)*/
/*2AA6	BLT.S	H'002AAA'*/
/*2AA8	CLR.B	D0*/
/*2AAA	MOVE.L	D0,H'FFEC'(A6)*/
				lffe8.i1_2=(lfff0.i1_2<0);
			}
/*2AAE	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2AB6	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2ABE	BRA.L	H'003856'*/
			return(lffe8);
	case 5:
/*2AC2	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*2ACA	BNE.S	H'002AD6'*/
/*2ACC	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*2AD4	BEQ.S	H'002AF2'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*2AF2	MOVEQ	#H'00FF',D6*/
			d6= -1;
			for (d7=0; lfff0.i1_2-1>d7; d7++)
			{
/*2AF4	MOVEQ	#H'0000',D7*/
/*2AF6	MOVE.L	H'FFF4'(A6),D0*/
/*2AFA	SUBQ.L	#H'1',D0*/
/*2AFC	CMP.L	D7,D0*/
/*2AFE	BLE.S	H'002B0C'*/
/*2B00	MOVEQ	#H'0001',D0*/
/*2B02	ASL.L	D7,D0*/
/*2B04	NOT.L	D0*/
/*2B06	AND.L	D0,D6*/
				d6&= ~(1<<d7);
/*2B08	ADDQ.L	#H'1',D7*/
/*2B0A	BRA.S	H'002AF6'*/
			}
/*2B0C	MOVE.L	D6,D0*/
/*2B0E	AND.L	H'FFFC'(A6),D0*/
/*2B12	MOVE.L	D0,D4*/
			d4=d6&lfff8.i1_2;
/*2B14	TST.L	D4*/
/*2B16	BEQ.S	H'002B1C'*/
/*2B18	CMP.L	D4,D6*/
/*2B1A	BNE.S	H'002B24'*/
/*2B1C	MOVE.L	#H'00000001',-(A7)*/
/*2B22	BRA.S	H'002B2A'*/
/*2B24	MOVE.L	#H'00000000',-(A7)*/
/*2B2A	MOVE.L	(A7)+,D0*/
/*2B2C	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=(d4==0 || d4==d6);
/*2B30	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2B38	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2B40	BRA.L	H'003856'*/
			return(lffe8);
	case 6:
/*2B44	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*2B4C	BNE.S	H'002B58'*/
/*2B4E	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*2B56	BEQ.S	H'002B74'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*2B74	MOVEQ	#H'00FF',D6*/
			d6= -1;
			for (d7=0; d7<lfff0.i1_2; d7++)
			{
/*2B76	MOVEQ	#H'0000',D7*/
/*2B78	CMP.L	H'FFF4'(A6),D7*/
/*2B7C	BGE.S	H'002B8A'*/
/*2B7E	MOVEQ	#H'0001',D0*/
/*2B80	ASL.L	D7,D0*/
/*2B82	NOT.L	D0*/
/*2B84	AND.L	D0,D6*/
				d6&= ~(1<<d7);
/*2B86	ADDQ.L	#H'1',D7*/
/*2B88	BRA.S	H'002B78'*/
			}
/*2B8A	MOVE.L	D6,D0*/
/*2B8C	AND.L	H'FFFC'(A6),D0*/
/*2B90	MOVEQ	#H'0001',D1*/
/*2B92	TST.L	D0*/
/*2B94	BEQ.S	H'002B98'*/
/*2B96	CLR.B	D1*/
/*2B98	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=((d6&lfff8.i1_2)==0);
/*2B9C	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2BA4	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2BAC	BRA.L	H'003856'*/
			return(lffe8);
	case 7:
/*2BB0	MOVEA.L	A5,A0*/
/*2BB2	ADDQ.L	#H'2',A0*/
/*2BB4	MOVEQ	#H'0000',D0*/
/*2BB6	MOVE.W	(A0),D0*/
/*2BB8	EXT.L	D0*/
/*2BBA	TST.L	D0*/
/*2BBC	BLT.S	H'002BD0'*/
/*2BBE	MOVEA.L	A5,A0*/
/*2BC0	ADDQ.L	#H'2',A0*/
/*2BC2	MOVEQ	#H'0000',D0*/
/*2BC4	MOVE.W	(A0),D0*/
/*2BC6	EXT.L	D0*/
/*2BC8	CMPI.L	#H'00000003',D0*/
/*2BCE	BLT.S	H'002BEC'*/
			if (node->ex_rnode<0 || node->ex_rnode>=3)
				assert("node->ex_rnode>=0 && node->ex_rnode<MAXROM");
/*2BEC	MOVEQ	#H'0000',D0*/
/*2BEE	MOVE.W	(A5),D0*/
/*2BF0	EXT.L	D0*/
/*2BF2	ASL.L	#H'3',D0*/
/*2BF4	LEA	H'0000AC00',A0*/
/*2BFA	ADDA.L	D0,A0*/
/*2BFC	MOVEQ	#H'0001',D0*/
/*2BFE	ADDQ.L	#H'8',A0*/
/*2C00	MOVE.L	-(A0),-(A7)*/
/*2C02	SUBQ.L	#H'1',D0*/
/*2C04	BCC.S	H'002C00'*/
/*2C06	MOVE.L	(A7)+,D0*/
/*2C08	MOVE.L	(A7)+,D1*/
/*2C0A	MOVE.L	D0,H'FFF0'(A6)*/
/*2C0E	MOVE.L	D1,H'FFF4'(A6)*/
			lfff0=eac00[node->s0000];
/*2C12	CMPI.L	#H'00000003',H'FFF0'(A6)	FFF0*/
/*2C1A	BEQ.S	H'002C34'*/
			if (lfff0.e_typ!=3)
			{
/*2C1C	MOVE.L	H'000007C0',H'00009BC0'	00009BC0*/
/*2C26	MOVE.L	H'000007C4',H'00009BC4'	00009BC4*/
/*2C30	BRA.L	H'003856'*/
				return(e07c0);
			}
/*2C34	MOVE.L	H'FFF4'(A6),-(A7)*/
/*2C38	JSR	H'00006740'*/
/*2C3E	ADDQ.L	#H'4',A7*/
/*2C40	MOVEA.L	D0,A3*/
			a3=f6740(lfff0.i1_2);
/*2C42	MOVE.L	A3,D0*/
/*2C44	TST.L	D0*/
/*2C46	BNE.S	H'002C60'*/
			if (a3==0)
			{
/*2C48	MOVE.L	H'000007C0',H'00009BC0'	00009BC0*/
/*2C52	MOVE.L	H'000007C4',H'00009BC4'	00009BC4*/
/*2C5C	BRA.L	H'003856'*/
				return(e07c0);
			}
/*2C60	MOVEA.L	A5,A0*/
/*2C62	ADDQ.L	#H'2',A0*/
/*2C64	MOVEQ	#H'0000',D0*/
/*2C66	MOVE.W	(A0),D0*/
/*2C68	MOVEQ	#H'0001',D1*/
/*2C6A	ASL.L	D0,D1*/
/*2C6C	AND.L	H'0014'(A3),D1*/
/*2C70	TST.L	D1*/
/*2C72	BNE.S	H'002C8C'*/
			if (((1<<node->ex_rnode)&a3[20])==0)
			{
/*2C74	MOVE.L	H'000007C0',H'00009BC0'	00009BC0*/
/*2C7E	MOVE.L	H'000007C4',H'00009BC4'	00009BC4*/
/*2C88	BRA.L	H'003856'*/
				return(e07c0);
			}
/*2C8C	MOVEA.L	A3,A0*/
/*2C8E	ADDQ.L	#H'8',A0*/
/*2C90	MOVEA.L	A5,A1*/
/*2C92	ADDQ.L	#H'2',A1*/
/*2C94	MOVEQ	#H'0000',D0*/
/*2C96	MOVE.W	(A1),D0*/
/*2C98	EXT.L	D0*/
/*2C9A	ASL.L	#H'2',D0*/
/*2C9C	MOVE.L	H'00'(A0,D0.L),H'FFEC'(A6)*/
			lffe8.i1_2=((int *)a3)[3+node->ex_rnode];
/*2CA2	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2CAA	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2CB2	BRA.L	H'003856'*/
			return(lffe8);
	case 41:
/*2CB6	MOVEQ	#H'0000',D0*/
/*2CB8	MOVE.W	(A5),D0*/
/*2CBA	EXT.L	D0*/
/*2CBC	ASL.L	#H'3',D0*/
/*2CBE	LEA	H'0000AC00',A0*/
/*2CC4	ADDA.L	D0,A0*/
/*2CC6	MOVEQ	#H'0001',D0*/
/*2CC8	ADDQ.L	#H'8',A0*/
/*2CCA	MOVE.L	-(A0),-(A7)*/
/*2CCC	SUBQ.L	#H'1',D0*/
/*2CCE	BCC.S	H'002CCA'*/
/*2CD0	MOVE.L	(A7)+,D0*/
/*2CD2	MOVE.L	(A7)+,D1*/
/*2CD4	MOVE.L	D0,H'FFF8'(A6)*/
/*2CD8	MOVE.L	D1,H'FFFC'(A6)*/
			lfff8=eac00[node->s0000];
/*2CDC	CMPI.L	#H'00000003',H'FFF8'(A6)	FFF8*/
/*2CE4	BEQ.S	H'002CFE'*/
			if (lfff8.e_typ!=3)
			{
/*2CE6	MOVE.L	H'000007C0',H'00009BC0'	00009BC0*/
/*2CF0	MOVE.L	H'000007C4',H'00009BC4'	00009BC4*/
/*2CFA	BRA.L	H'003856'*/
				return(e07c0);
			}
/*2CFE	MOVE.L	H'FFFC'(A6),-(A7)*/
/*2D02	JSR	H'00006804'*/
/*2D08	ADDQ.L	#H'4',A7*/
			f6804(lfff8.i1_2);
/*2D0A	MOVE.L	#H'00000001',H'FFEC'(A6)	FFEC*/
			lffe8.i1_2=1;
/*2D12	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2D1A	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2D22	BRA.L	H'003856'*/
			return(lffe8);
	case 37:
/*2D26	MOVEQ	#H'0000',D0*/
/*2D28	MOVE.W	(A5),D0*/
/*2D2A	EXT.L	D0*/
/*2D2C	ASL.L	#H'4',D0*/
/*2D2E	MOVEA.L	H'0000AD68',A0*/
/*2D34	ADDA.L	D0,A0*/
/*2D36	MOVE.L	#H'0000FFFF',D0*/
/*2D3C	AND.L	H'000C'(A0),D0*/
/*2D40	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=ead68[node->s0000].i000c&0xffff;
/*2D44	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2D4C	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2D54	BRA.L	H'003856'*/
			return(lffe8);
	case 38:
/*2D58	MOVEQ	#H'0000',D0*/
/*2D5A	MOVE.W	(A5),D0*/
/*2D5C	EXT.L	D0*/
/*2D5E	ASL.L	#H'4',D0*/
/*2D60	MOVEA.L	H'0000AD68',A0*/
/*2D66	ADDA.L	D0,A0*/
/*2D68	MOVEQ	#H'0010',D0*/
/*2D6A	MOVE.L	H'000C'(A0),D1*/
/*2D6E	ASR.L	D0,D1*/
/*2D70	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=ead68[node->s0000].i000c<<16;
/*2D74	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2D7C	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2D84	BRA.L	H'003856'*/
			return(lffe8);
	case 8:
/*2D88	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*2D90	BNE.S	H'002D9C'*/
/*2D92	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*2D9A	BEQ.S	H'002DB8'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*2DB8	MOVE.L	H'FFF4'(A6),D1*/
/*2DBC	MOVE.L	H'FFFC'(A6),D0*/
/*2DC0	JSR	H'0000AABC'@.cmi4@*/
/*2DC6	MOVEQ	#H'0001',D1*/
/*2DC8	TST.L	D0*/
/*2DCA	BEQ.S	H'002DCE'*/
/*2DCC	CLR.B	D1*/
/*2DCE	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=(lfff0.i1_2==lfff8.i1_2);
/*2DD2	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2DDA	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2DE2	BRA.L	H'003856'*/
			return(lffe8);
	case 9:
/*2DE6	CMPI.L	#H'00000003',H'FFF8'(A6)	FFF8*/
/*2DEE	BNE.S	H'002DFA'*/
/*2DF0	CMPI.L	#H'00000003',H'FFF0'(A6)	FFF0*/
/*2DF8	BEQ.S	H'002E16'*/
			if (lfff8.e_typ!=3 || lfff0.e_typ!=3)
				assert("leaf1.e_typ == EV_STR && leaf2.e_typ == EV_STR");
/*2E16	MOVE.L	H'FFF4'(A6),-(A7)*/
/*2E1A	MOVE.L	H'FFFC'(A6),-(A7)*/
/*2E1E	JSR	H'0000A8A8'*/
/*2E24	ADDQ.L	#H'8',A7*/
/*2E26	MOVEQ	#H'0001',D1*/
/*2E28	TST.L	D0*/
/*2E2A	BEQ.S	H'002E2E'*/
/*2E2C	CLR.B	D1*/
/*2E2E	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=(strcmp(lfff8.i1_2,lfff0.i1_2)==0);
/*2E32	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2E3A	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2E42	BRA.L	H'003856'*/
			return(lffe8);
	case 10:
/*2E46	CMPI.L	#H'00000002',H'FFF8'(A6)	FFF8*/
/*2E4E	BNE.S	H'002E5A'*/
/*2E50	CMPI.L	#H'00000002',H'FFF0'(A6)	FFF0*/
/*2E58	BEQ.S	H'002E76'*/
			if (lfff8.e_typ!=2 || lfff0.e_typ!=2)
				assert("leaf1.e_typ == EV_REG && leaf2.e_typ == EV_REG");
/*2E76	MOVE.L	H'FFF4'(A6),D1*/
/*2E7A	MOVE.L	H'FFFC'(A6),D0*/
/*2E7E	JSR	H'0000AABC'*/
/*2E84	MOVEQ	#H'0001',D1*/
/*2E86	TST.L	D0*/
/*2E88	BEQ.S	H'002E8C'*/
/*2E8A	CLR.B	D1*/
/*2E8C	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=(lfff0.i1_2==lfff8.i1_2);
/*2E90	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2E98	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2EA0	BRA.L	H'003856'*/
			return(lffe8);
	case 11:
/*2EA4	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*2EAC	BNE.S	H'002EB8'*/
/*2EAE	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*2EB6	BEQ.S	H'002ED4'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*2ED4	MOVE.L	H'FFF4'(A6),D1*/
/*2ED8	MOVE.L	H'FFFC'(A6),D0*/
/*2EDC	JSR	H'0000AABC'*/
/*2EE2	MOVEQ	#H'0001',D1*/
/*2EE4	TST.L	D0*/
/*2EE6	BNE.S	H'002EEA'*/
/*2EE8	CLR.B	D1*/
/*2EEA	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=(lfff0.i1_2==lfff8.i1_2);
/*2EEE	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2EF6	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2EFE	BRA.L	H'003856'*/
			return(lffe8);
	case 12:
/*2F02	CMPI.L	#H'00000003',H'FFF8'(A6)	FFF8*/
/*2F0A	BNE.S	H'002F16'*/
/*2F0C	CMPI.L	#H'00000003',H'FFF0'(A6)	FFF0*/
/*2F14	BEQ.S	H'002F32'*/
			if (lfff8.e_typ!=3 || lfff0.e_typ!=3)
				assert("leaf1.e_typ == EV_STR && leaf2.e_typ == EV_STR");
/*2F32	MOVE.L	H'FFF4'(A6),-(A7)*/
/*2F36	MOVE.L	H'FFFC'(A6),-(A7)*/
/*2F3A	JSR	H'0000A8A8'*/
/*2F40	ADDQ.L	#H'8',A7*/
/*2F42	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=(strcmp(lfff8.i1_2,lfff0.i1_2)==0);
/*2F46	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2F4E	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2F56	BRA.L	H'003856'*/
			return(lffe8);
	case 13:
/*2F5A	CMPI.L	#H'00000002',H'FFF8'(A6)	FFF8*/
/*2F62	BNE.S	H'002F6E'*/
/*2F64	CMPI.L	#H'00000002',H'FFF0'(A6)	FFF0*/
/*2F6C	BEQ.S	H'002F8A'*/
			if (lfff8.e_typ!=2 || lfff0.e_typ!=2)
				assert("leaf1.e_typ == EV_REG && leaf2.e_typ == EV_REG");
/*2F8A	MOVE.L	H'FFF4'(A6),D1*/
/*2F8E	MOVE.L	H'FFFC'(A6),D0*/
/*2F92	JSR	H'0000AABC'*/
/*2F98	MOVEQ	#H'0001',D1*/
/*2F9A	TST.L	D0*/
/*2F9C	BNE.S	H'002FA0'*/
/*2F9E	CLR.B	D1*/
/*2FA0	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=(lfff8.i1_2==lfff0.i1_2);
/*2FA4	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*2FAC	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*2FB4	BRA.L	H'003856'*/
			return(lffe8);
	case 14:
/*2FB8	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*2FC0	BNE.S	H'002FCC'*/
/*2FC2	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*2FCA	BEQ.S	H'002FE8'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*2FE8	MOVE.L	H'FFF4'(A6),D1*/
/*2FEC	MOVE.L	H'FFFC'(A6),D0*/
/*2FF0	JSR	H'0000AABC'*/
/*2FF6	MOVEQ	#H'0001',D1*/
/*2FF8	TST.L	D0*/
/*2FFA	BGT.S	H'002FFE'*/
/*2FFC	CLR.B	D1*/
/*2FFE	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=(lfff8.i1_2==lfff0.i1_2);
/*3002	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*300A	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3012	BRA.L	H'003856'*/
			return(lffe8);
	case 15:
/*3016	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*301E	BNE.S	H'00302A'*/
/*3020	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*3028	BEQ.S	H'003046'*/
			if (lfff8.e_typ!=1 && lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*3046	MOVE.L	H'FFF4'(A6),D1*/
/*304A	MOVE.L	H'FFFC'(A6),D0*/
/*304E	JSR	H'0000AABC'*/
/*3054	MOVEQ	#H'0001',D1*/
/*3056	TST.L	D0*/
/*3058	BGE.S	H'00305C'*/
/*305A	CLR.B	D1*/
/*305C	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=(lfff8.i1_2==lfff0.i1_2);
/*3060	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*3068	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3070	BRA.L	H'003856'*/
			return(lffe8);
	case 16:
/*3074	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*307C	BNE.S	H'003088'*/
/*307E	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*3086	BEQ.S	H'0030A4'*/
/*3088	MOVE.L	#H'0000010E',-(A7)*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*30A4	MOVE.L	H'FFF4'(A6),D1*/
/*30A8	MOVE.L	H'FFFC'(A6),D0*/
/*30AC	JSR	H'0000AABC'*/
/*30B2	MOVEQ	#H'0001',D1*/
/*30B4	TST.L	D0*/
/*30B6	BLT.S	H'0030BA'*/
/*30B8	CLR.B	D1*/
/*30BA	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=(lfff8.i1_2==lfff0.i1_2);
/*30BE	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*30C6	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*30CE	BRA.L	H'003856'*/
			return(lffe8);
	case 17:
/*30D2	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*30DA	BNE.S	H'0030E6'*/
/*30DC	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*30E4	BEQ.S	H'003102'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*3102	MOVE.L	H'FFF4'(A6),D1*/
/*3106	MOVE.L	H'FFFC'(A6),D0*/
/*310A	JSR	H'0000AABC'*/
/*3110	MOVEQ	#H'0001',D1*/
/*3112	TST.L	D0*/
/*3114	BLE.S	H'003118'*/
/*3116	CLR.B	D1*/
/*3118	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=(lfff8.i1_2<=lfff0.i1_2);
/*311C	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*3124	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*312C	BRA.L	H'003856'*/
			return(lffe8);
	case 18:
/*3130	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*3138	BEQ.S	H'003156'*/
			if (lfff8.e_typ!=1)
				assert("leaf1.e_typ == EV_INT");
/*3156	TST.L	H'FFFC'(A6)*/
/*315A	BNE.S	H'003198'*/
			if (lfff8.i1_2==0)
			{
/*315C	MOVEA.L	A5,A0*/
/*315E	ADDQ.L	#H'2',A0*/
/*3160	MOVEQ	#H'0000',D0*/
/*3162	MOVE.W	(A0),D0*/
/*3164	EXT.L	D0*/
/*3166	ASL.L	#H'3',D0*/
/*3168	LEA	H'00004DE8',A0*/
/*316E	ADDA.L	D0,A0*/
/*3170	MOVE.L	A0,-(A7)*/
/*3172	JSR	H'002786'*/
/*3176	ADDQ.L	#H'4',A7*/
/*3178	MOVEA.L	D0,A0*/
/*317A	MOVEQ	#H'0001',D0*/
/*317C	ADDQ.L	#H'8',A0*/
/*317E	MOVE.L	-(A0),-(A7)*/
/*3180	SUBQ.L	#H'1',D0*/
/*3182	BCC.S	H'00317E'*/
/*3184	MOVE.L	(A7)+,D0*/
/*3186	MOVE.L	(A7)+,D1*/
/*3188	MOVE.L	D0,H'00009BC0'*/
/*318E	MOVE.L	D1,H'00009BC4'*/
/*3194	BRA.L	H'003856'*/
				return(f2786(&e4de8[node->ex_rnode]));
			}
/*3198	MOVE.L	H'FFF8'(A6),H'00009BC0'	9BC0*/
/*31A0	MOVE.L	H'FFFC'(A6),H'00009BC4'	9BC4*/
/*31A8	BRA.L	H'003856'*/
			return(lfff8);
	case 19:
/*31AC	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*31B4	BEQ.S	H'0031D2'*/
			if (lfff8.e_typ!=1)
				assert("leaf1.e_typ == EV_INT");
/*31D2	TST.L	H'FFFC'(A6)*/
/*31D6	BEQ.S	H'003214'*/
			if (lfff8.i1_2!=0)
			{
/*31D8	MOVEA.L	A5,A0*/
/*31DA	ADDQ.L	#H'2',A0*/
/*31DC	MOVEQ	#H'0000',D0*/
/*31DE	MOVE.W	(A0),D0*/
/*31E0	EXT.L	D0*/
/*31E2	ASL.L	#H'3',D0*/
/*31E4	LEA	H'00004DE8',A0*/
/*31EA	ADDA.L	D0,A0*/
/*31EC	MOVE.L	A0,-(A7)*/
/*31EE	JSR	H'002786'*/
/*31F2	ADDQ.L	#H'4',A7*/
/*31F4	MOVEA.L	D0,A0*/
/*31F6	MOVEQ	#H'0001',D0*/
/*31F8	ADDQ.L	#H'8',A0*/
/*31FA	MOVE.L	-(A0),-(A7)*/
/*31FC	SUBQ.L	#H'1',D0*/
/*31FE	BCC.S	H'0031FA'*/
/*3200	MOVE.L	(A7)+,D0*/
/*3202	MOVE.L	(A7)+,D1*/
/*3204	MOVE.L	D0,H'00009BC0'*/
/*320A	MOVE.L	D1,H'00009BC4'*/
/*3210	BRA.L	H'003856'*/
				return(f2786(e4de8[node->ex_rnode]));
			}
/*3214	MOVE.L	H'FFF8'(A6),H'00009BC0'	9BC0*/
/*321C	MOVE.L	H'FFFC'(A6),H'00009BC4'	9BC4*/
/*3224	BRA.L	H'003856'*/
			return(lfff8);
	case 20:
/*3228	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*3230	BNE.S	H'00323C'*/
/*3232	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*323A	BEQ.S	H'003258'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*3258	MOVE.L	H'FFF4'(A6),D0*/
/*325C	ADD.L	H'FFFC'(A6),D0*/
/*3260	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=lfff8.i1_2+lfff0.i1_2;
/*3264	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*326C	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3274	BRA.L	H'003856'*/
			return(lffe8);
	case 21:
/*3278	CMPI.L	#H'00000003',H'FFF8'(A6)	FFF8*/
/*3280	BNE.S	H'00328C'*/
/*3282	CMPI.L	#H'00000003',H'FFF0'(A6)	FFF0*/
/*328A	BEQ.S	H'0032A8'*/
			if (lfff8.e_typ!=3 || lfff0.e_typ!=3)
				assert("leaf1.e_typ == EV_STR && leaf2.e_typ == EV_STR");
/*32A8	MOVE.L	#H'00000003',H'FFE8'(A6)	FFE8*/
			lffe8.e_typ=3;
/*32B0	MOVE.L	H'FFF4'(A6),-(A7)*/
/*32B4	MOVE.L	H'FFFC'(A6),-(A7)*/
/*32B8	JSR	H'002618'*/
/*32BC	ADDQ.L	#H'8',A7*/
/*32BE	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=f2618(lfff8.i1_2,lfff0.i1_2);
/*32C2	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*32CA	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*32D2	BRA.L	H'003856'*/
			return(lffe8);
	case 22:
/*32D6	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*32DE	BNE.S	H'0032EA'*/
/*32E0	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*32E8	BEQ.S	H'003306'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*3306	MOVE.L	H'FFFC'(A6),D0*/
/*330A	SUB.L	H'FFF4'(A6),D0*/
/*330E	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=lfff8.i1_2-lfff0.i1_2;
/*3312	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*331A	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3322	BRA.L	H'003856'*/
			return(lffe8);
	case 23:
/*3326	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*332E	BNE.S	H'00333A'*/
/*3330	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*3338	BEQ.S	H'003356'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*3356	MOVE.L	H'FFF4'(A6),D1*/
/*335A	MOVE.L	H'FFFC'(A6),D0*/
/*335E	JSR	H'0000ABB8'*/
/*3364	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=lfff0.i1_2*lfff8.i1_2;
/*3368	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*3370	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3378	BRA.L	H'003856'*/
			return(lffe8);
	case 24:
/*337C	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*3384	BNE.S	H'003390'*/
/*3386	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*338E	BEQ.S	H'0033AC'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*33AC	MOVE.L	H'FFF4'(A6),D1*/
/*33B0	MOVE.L	H'FFFC'(A6),D0*/
/*33B4	JSR	H'0000AB30'*/
/*33BA	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=lfff8.i1_2/lfff0.i1_2;
/*33BE	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*33C6	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*33CE	BRA.L	H'003856'*/
			return(lffe8);
	case 25:
/*33D2	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*33DA	BNE.S	H'0033E6'*/
/*33DC	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*33E4	BEQ.S	H'003402'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*3402	MOVE.L	H'FFF4'(A6),D1*/
/*3406	MOVE.L	H'FFFC'(A6),D0*/
/*340A	JSR	H'0000AB30'*/
/*3410	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=lfff8.i1_2/lfff0.i1_2;
/*3414	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*341C	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3424	BRA.L	H'003856'*/
			return(lffe8);
	case 26:
/*3428	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*3430	BNE.S	H'00343C'*/
/*3432	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*343A	BEQ.S	H'003458'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*3458	MOVE.L	H'FFF4'(A6),D0*/
/*345C	MOVE.L	H'FFFC'(A6),D1*/
/*3460	ASL.L	D0,D1*/
/*3462	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=lfff8.i1_2<<lfff0.i1_2;
/*3466	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*346E	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3476	BRA.L	H'003856'*/
			return(lffe8);
	case 27:
/*347A	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*3482	BNE.S	H'00348E'*/
/*3484	CMPI.L	#H'00000001',H'FFF0'(A6)	FFF0*/
/*348C	BEQ.S	H'0034AA'*/
			if (lfff8.e_typ!=1 || lfff0.e_typ!=1)
				assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
/*34AA	MOVE.L	H'FFF4'(A6),D0*/
/*34AE	MOVE.L	H'FFFC'(A6),D1*/
/*34B2	ASR.L	D0,D1*/
/*34B4	MOVE.L	D1,H'FFEC'(A6)*/
			lffe8.i1_2=lfff8.i1_2>>lfff0.i1_2;
/*34B8	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*34C0	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*34C8	BRA.L	H'003856'*/
			return(lffe8);
	case 28:
/*34CC	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*34D4	BEQ.S	H'0034F2'*/
			if (lfff8.e_typ!=1)
				assert("leaf1.e_typ == EV_INT");
/*34F2	MOVEQ	#H'0001',D0*/
/*34F4	TST.L	H'FFFC'(A6)*/
/*34F8	BEQ.S	H'0034FC'*/
/*34FA	CLR.B	D0*/
/*34FC	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=(lfff8.i1_2==0);
/*3500	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*3508	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3510	BRA.L	H'003856'*/
			return(lffe8);
	case 29:
/*3514	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*351C	BEQ.S	H'00353A'*/
			if (lfff8.e_typ!=1)
				assert("leaf1.e_typ == EV_INT");
/*353A	MOVE.L	H'FFFC'(A6),D0*/
/*353E	NOT.L	D0*/
/*3540	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2= ~lfff8.i1_2;
/*3544	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*354C	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3554	BRA.L	H'003856'*/
			return(lffe8);
	case 30:
/*3558	MOVEA.L	A5,A0*/
/*355A	ADDQ.L	#H'2',A0*/
/*355C	MOVEQ	#H'0000',D0*/
/*355E	MOVE.W	(A0),D0*/
/*3560	EXT.L	D0*/
/*3562	TST.L	D0*/
/*3564	BNE.S	H'0035B2'*/
			if (node->ex_rnode==0)
			{
/*3566	MOVEQ	#H'0000',D0*/
/*3568	MOVE.W	(A5),D0*/
/*356A	EXT.L	D0*/
/*356C	MOVEQ	#H'0014',D1*/
/*356E	JSR	H'0000ABB8'*/
/*3574	LEA	H'00004BB8',A0*/
/*357A	ADDA.L	D0,A0*/
/*357C	MOVE.L	H'0004'(A0),D0*/
/*3580	ASL.L	#H'3',D0*/
/*3582	LEA	H'00004DE8',A0*/
/*3588	ADDA.L	D0,A0*/
/*358A	MOVE.L	A0,-(A7)*/
/*358C	JSR	H'002786'*/
/*3590	ADDQ.L	#H'4',A7*/
/*3592	MOVEA.L	D0,A0*/
/*3594	MOVEQ	#H'0001',D0*/
/*3596	ADDQ.L	#H'8',A0*/
/*3598	MOVE.L	-(A0),-(A7)*/
/*359A	SUBQ.L	#H'1',D0*/
/*359C	BCC.S	H'003598'*/
/*359E	MOVE.L	(A7)+,D0*/
/*35A0	MOVE.L	(A7)+,D1*/
/*35A2	MOVE.L	D0,H'00009BC0'*/
/*35A8	MOVE.L	D1,H'00009BC4'*/
/*35AE	BRA.L	H'003856'*/
				return(f2786(&e4de8[tokens[node->s0000].i0004]));
			}
/*35B2	MOVEQ	#H'0000',D0*/
/*35B4	MOVE.W	(A5),D0*/
/*35B6	EXT.L	D0*/
/*35B8	MOVEQ	#H'0014',D1*/
/*35BA	JSR	H'0000ABB8'*/
/*35C0	LEA	H'00004BB8',A0*/
/*35C6	ADDA.L	D0,A0*/
/*35C8	MOVE.L	H'0008'(A0),D0*/
/*35CC	ASL.L	#H'3',D0*/
/*35CE	LEA	H'00004DE8',A0*/
/*35D4	ADDA.L	D0,A0*/
/*35D6	MOVE.L	A0,-(A7)*/
/*35D8	JSR	H'002786'*/
/*35DC	ADDQ.L	#H'4',A7*/
/*35DE	MOVEA.L	D0,A0*/
/*35E0	MOVEQ	#H'0001',D0*/
/*35E2	ADDQ.L	#H'8',A0*/
/*35E4	MOVE.L	-(A0),-(A7)*/
/*35E6	SUBQ.L	#H'1',D0*/
/*35E8	BCC.S	H'0035E4'*/
/*35EA	MOVE.L	(A7)+,D0*/
/*35EC	MOVE.L	(A7)+,D1*/
/*35EE	MOVE.L	D0,H'00009BC0'*/
/*35F4	MOVE.L	D1,H'00009BC4'*/
/*35FA	BRA.L	H'003856'*/
			return(f2786(&e4de8[tokens[node->s0000].i0008]));
	case 31:
/*35FE	MOVE.L	#H'00000003',H'FFE8'(A6)	FFE8*/
			lfff8.e_typ=3;
/*3606	MOVEQ	#H'0000',D0*/
/*3608	MOVE.W	(A5),D0*/
/*360A	EXT.L	D0*/
/*360C	ASL.L	#H'2',D0*/
/*360E	LEA	H'000058D8',A0*/
/*3614	MOVE.L	H'00'(A0,D0.L),H'FFEC'(A6)*/
			lffe8.i1_2=(int)(e58d8[node->s0000]);
/*361A	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*3622	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*362A	BRA.L	H'003856'*/
			return(lffe8);
	case 32:
/*362E	MOVEQ	#H'0001',D0*/
/*3630	TST.L	H'FFF8'(A6)*/
/*3634	BNE.S	H'003638'*/
/*3636	CLR.B	D0*/
/*3638	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=(lfff8.e_typ!=0);
/*363C	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*3644	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*364C	BRA.L	H'003856'*/
			return(lffe8);
	case 33:
/*3650	MOVE.L	#H'00000002',H'FFE8'(A6)	FFE8*/
			lffe8.e_typ=2;
/*3658	MOVEQ	#H'0000',D0*/
/*365A	MOVE.W	(A5),D0*/
/*365C	EXT.L	D0*/
/*365E	MOVE.L	H'000024CC',D1*/
/*3664	SUB.L	D0,D1*/
/*3666	ASL.L	#H'4',D1*/
/*3668	LEA	H'0000AAB4',A0*/
/*366E	ADDA.L	D1,A0*/
/*3670	MOVEA.L	A0,A4*/
			tp= &eaab4[e24cc-node->s0000];
/*3672	CMPI.L	#H'FFFFFFFF',(A4)*/
/*3678	BEQ.S	H'003696'*/
			if (tp->t_token!= -1)
				assert("tp->t_token == -1");
/*3696	MOVE.L	H'0004'(A4),D3*/
			d3=tp->i0004[0];
/*369A	MOVE.L	D3,H'FFEC'(A6)*/
			lffe8.i1_2=d3;
/*369E	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*36A6	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*36AE	BRA.L	H'003856'*/
			return(lffe8);
	case 34:
/*36B2	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*36BA	BEQ.S	H'0036D8'*/
			if (lfff8.e_typ!=1)
				assert("leaf1.e_typ == EV_INT");
/*36D8	MOVE.L	#H'00000003',H'FFE8'(A6)	FFE8*/
			lffe8.e_typ=3;
/*36E0	MOVE.L	H'FFFC'(A6),-(A7)*/
/*36E4	JSR	H'0026C2'*/
/*36E8	ADDQ.L	#H'4',A7*/
/*36EA	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2=f26c2(lfff8.i1_2);
/*36EE	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*36F6	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*36FE	BRA.L	H'003856'*/
			return(lffe8);
	case 39:
/*3702	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*370A	BEQ.S	H'003728'*/
			if (lfff8.e_typ!=1)
				assert("leaf1.e_typ == EV_INT");
/*3728	MOVE.L	H'FFFC'(A6),-(A7)*/
/*372C	JSR	H'00007B06'*/
/*3732	ADDQ.L	#H'4',A7*/
/*3734	MOVE.L	D0,D7*/
			d7=f7b06(lfff8.i1_2);
/*3736	TST.L	D7*/
/*3738	BGE.S	H'003740'*/
			if (d7<0)
			{
/*373A	CLR.L	H'FFEC'(A6)*/
				lffe8.i1_2=0;
/*373E	BRA.S	H'003756'*/
			}
			else
			{
/*3740	TST.L	D7*/
/*3742	BNE.S	H'00374E'*/
				if (d7==0)
				{
/*3744	MOVE.L	#H'00000001',H'FFEC'(A6)	FFEC*/
					lffe8.i1_2=1;
/*374C	BRA.S	H'003756'*/
				}
				else
				{
/*374E	MOVE.L	#H'00000002',H'FFEC'(A6)	FFEC*/
					lffe8.i1_2=2;
				}
			}
/*3756	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*375E	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3766	BRA.L	H'003856'*/
			return(lffe8);
	case 40:
/*376A	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*3772	BEQ.S	H'003790'*/
			if (lfff8.e_typ!=1)
				assert("leaf1.e_typ == EV_INT");
/*3790	MOVE.L	H'FFFC'(A6),-(A7)*/
/*3794	JSR	H'00007B06'*/
/*379A	ADDQ.L	#H'4',A7*/
/*379C	MOVE.L	D0,D7*/
			d7=f7b06(lfff8.i1_2);
/*379E	TST.L	D7*/
/*37A0	BGT.S	H'0037BA'*/
			if (d7<=0)
			{
/*37A2	MOVE.L	H'000007C0',H'00009BC0'	00009BC0*/
/*37AC	MOVE.L	H'000007C4',H'00009BC4'	00009BC4*/
/*37B6	BRA.L	H'003856'*/
				return(e07c0);
			}
/*37BA	MOVE.L	#H'00000002',H'FFE8'(A6)	FFE8*/
			lffe8.e_typ=2;
/*37C2	MOVE.L	D7,H'FFEC'(A6)*/
			lffe8.i1_2=d7;
/*37C6	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*37CE	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*37D6	BRA.L	H'003856'*/
			return(lffe8);
	case 42:
/*37DA	MOVE.L	H'FFFC'(A6),D0*/
/*37DE	CMP.L	H'000024E0',D0*/
/*37E4	BNE.S	H'0037F0'*/
			if (lfff8.i1_2==e24e0)
			{
/*37E6	MOVE.L	#H'00000001',H'FFEC'(A6)	FFEC*/
				lffe8.i1_2=1;
/*37EE	BRA.S	H'0037F4'*/
			}
			else
			{
/*37F0	CLR.L	H'FFEC'(A6)*/
				lffe8.i1_2=0;
			}
/*37F4	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*37FC	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3804	BRA.S	H'003856'*/
			return(lffe8);
	case 35:
/*3806	CMPI.L	#H'00000001',H'FFF8'(A6)	FFF8*/
/*380E	BEQ.S	H'00382C'*/
			if (lfff8.e_typ!=1)
				assert("leaf1.e_typ == EV_INT");
/*382C	MOVE.L	H'FFFC'(A6),D0*/
/*3830	NEG.L	D0*/
/*3832	MOVE.L	D0,H'FFEC'(A6)*/
			lffe8.i1_2= ~lfff8.i1_2;
/*3836	MOVE.L	H'FFE8'(A6),H'00009BC0'	9BC0*/
/*383E	MOVE.L	H'FFEC'(A6),H'00009BC4'	9BC4*/
/*3846	BRA.S	H'003856'*/
			return(lffe8);
/*3848	LEA	H'00000E74',A0*/
/*384E	MOVE.L	(A7)+,D0*/
/*3850	JMP	H'0000AAE4'@.csa4@*/
	} /* end switch */
/*3856	PEA	H'00009BC0'*/
/*385C	MOVE.L	(A7)+,D0*/
/*385E	MOVEM.L	(A7)+,D3/D4/D5/D6/D7/A3/A4/A5*/
/*3862	UNLK	A6*/
/*3864	RTS*/
/*3866	*/
}
