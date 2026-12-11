#include "../../headers.h"

f394c(arg)
{
	int d7,d6;
	struct structx *a5;
	struct struct16 *a4;
/*394C	TST.B	FF5C(A7)*/
/*3950	LINK	A6,#FFF0*/
/*3954	MOVEM.L	A5/A4/D7/D6/D5,-(A7)*/
/*3958	MOVE.L	8(A6),D5*/
/*395C	CMP.L	9BDC,D5*/
/*3962	BNE.L	3A74*/
	if (arg==e9bdc)
	{
		for (a5=e9c24; a5!=0; a5=a5->p0000)
		{
/*3966	MOVEA.L	9C24,A5*/
/*396C	MOVE.L	A5,D0*/
/*396E	TST.L	D0*/
/*3970	BEQ.L	3A30*/
			for (d7=0; d7<e9bdc; d7++)
			{
/*3974	MOVEQ	#0,D7*/
/*3976	CMP.L	9BDC,D7*/
/*397C	BGE.S	39B8*/
/*397E	MOVE.L	D7,D0*/
/*3980	ASL.L	#2,D0*/
/*3982	LEA	9BC8,A0*/
/*3988	ADDA.L	D0,A0*/
/*398A	MOVE.L	(A0),D0*/
/*398C	ASL.L	#2,D0*/
/*398E	LEA	9BE0,A0*/
/*3994	ADDA.L	D0,A0*/
/*3996	MOVEA.L	A5,A1*/
/*3998	ADDQ.L	#4,A1*/
/*399A	MOVE.L	D7,D0*/
/*399C	ASL.L	#2,D0*/
/*399E	ADDA.L	D0,A1*/
/*39A0	MOVE.L	(A1),D0*/
/*39A2	ASL.L	#2,D0*/
/*39A4	LEA	9BE0,A1*/
/*39AA	ADDA.L	D0,A1*/
/*39AC	MOVE.L	(A1),D0*/
/*39AE	CMP.L	(A0),D0*/
/*39B0	BNE.L	3A2A*/
				if (e9be0[a5->i0004[d7]]!=e9be0[e9bc8[d7]])
					goto I3a2a;
/*39B4	ADDQ.L	#1,D7*/
/*39B6	BRA.S	3976*/
			}
			for (d7=0; d7<e9bdc; d7++)
			{
/*39B8	MOVEQ	#0,D7*/
/*39BA	CMP.L	9BDC,D7*/
/*39C0	BGE.L	3AB4*/
				for (d6=0; d7>d6; d6++)
				{
/*39C4	MOVEQ	#0,D6*/
/*39C6	CMP.L	D6,D7*/
/*39C8	BLE.S	3A26*/
/*39CA	MOVE.L	D7,D0*/
/*39CC	ASL.L	#2,D0*/
/*39CE	LEA	9BC8,A0*/
/*39D4	ADDA.L	D0,A0*/
/*39D6	MOVE.L	D6,D0*/
/*39D8	ASL.L	#2,D0*/
/*39DA	LEA	9BC8,A1*/
/*39E0	ADDA.L	D0,A1*/
/*39E2	MOVE.L	(A1),D1*/
/*39E4	MOVE.L	(A0),D0*/
/*39E6	JSR	AABC*/
/*39EC	MOVEQ	#1,D1*/
/*39EE	TST.L	D0*/
/*39F0	BEQ.S	39F4*/
/*39F2	CLR.B	D1*/
/*39F4	MOVEA.L	A5,A0*/
/*39F6	ADDQ.L	#4,A0*/
/*39F8	MOVE.L	D7,D0*/
/*39FA	ASL.L	#2,D0*/
/*39FC	ADDA.L	D0,A0*/
/*39FE	MOVEA.L	A5,A1*/
/*3A00	ADDQ.L	#4,A1*/
/*3A02	MOVE.L	D6,D0*/
/*3A04	ASL.L	#2,D0*/
/*3A06	ADDA.L	D0,A1*/
/*3A08	MOVE.L	D1,-(A7)*/
/*3A0A	MOVE.L	(A1),D1*/
/*3A0C	MOVE.L	(A0),D0*/
/*3A0E	JSR	AABC*/
/*3A14	MOVEQ	#1,D1*/
/*3A16	TST.L	D0*/
/*3A18	BEQ.S	3A1C*/
/*3A1A	CLR.B	D1*/
/*3A1C	MOVE.L	(A7)+,D0*/
/*3A1E	CMP.L	D0,D1*/
/*3A20	BNE.S	3A2A*/
					if ((a5->i0004[d6]==a5->i0004[d7])!=(e9bc8[d7]==e9bc8[d6]))
						goto I3a2a;
/*3A22	ADDQ.L	#1,D6*/
/*3A24	BRA.S	39C6*/
				}
/*3A26	ADDQ.L	#1,D7*/
/*3A28	BRA.S	39BA*/
			}
			return;
I3a2a: ;
/*3A2A	MOVEA.L	(A5),A5*/
/*3A2C	BRA.L	396C*/
		}
/*3A30	MOVE.L	#14,-(A7)*/
/*3A36	JSR	7BB4*/
/*3A3C	ADDQ.L	#4,A7*/
/*3A3E	MOVEA.L	D0,A5*/
		a5=(struct structx *)getmem(sizeof(struct structx));
/*3A40	MOVE.L	9C24,(A5)*/
		a5->p0000=e9c24;
		for (d7=0; d7<e9bdc; d7++)
		{
/*3A46	MOVEQ	#0,D7*/
/*3A48	CMP.L	9BDC,D7*/
/*3A4E	BGE.S	3A6C*/
/*3A50	MOVE.L	D7,D0*/
/*3A52	ASL.L	#2,D0*/
/*3A54	LEA	9BC8,A0*/
/*3A5A	ADDA.L	D0,A0*/
/*3A5C	MOVEA.L	A5,A1*/
/*3A5E	ADDQ.L	#4,A1*/
/*3A60	MOVE.L	D7,D0*/
/*3A62	ASL.L	#2,D0*/
/*3A64	ADDA.L	D0,A1*/
/*3A66	MOVE.L	(A0),(A1)*/
			a5->i0004[d7]=e9bc8[d7];
/*3A68	ADDQ.L	#1,D7*/
/*3A6A	BRA.S	3A48*/
		}
/*3A6C	MOVE.L	A5,9C24*/
		e9c24=a5;
/*3A72	BRA.S	3AB4*/
	}
	else
	{
/*3A74	MOVE.L	D5,D0*/
/*3A76	ASL.L	#2,D0*/
/*3A78	MOVEA.L	9BD8,A0*/
/*3A7E	ADDA.L	D0,A0*/
/*3A80	MOVEA.L	(A0),A4*/
		a4=e9bd8[arg];
		for (d7=a4->i0000-1; d7>=0; d7--)
		{
/*3A82	MOVE.L	(A4),D0*/
/*3A84	SUBQ.L	#1,D0*/
/*3A86	MOVE.L	D0,D7*/
/*3A88	TST.L	D7*/
/*3A8A	BLT.S	3AB4*/
/*3A8C	MOVEA.L	A4,A0*/
/*3A8E	ADDQ.L	#4,A0*/
/*3A90	MOVE.L	D7,D0*/
/*3A92	ASL.L	#2,D0*/
/*3A94	ADDA.L	D0,A0*/
/*3A96	MOVE.L	D5,D0*/
/*3A98	ASL.L	#2,D0*/
/*3A9A	LEA	9BC8,A1*/
/*3AA0	ADDA.L	D0,A1*/
/*3AA2	MOVE.L	(A0),(A1)*/
			e9bc8[arg]=a4->i0004[d7];
/*3AA4	MOVE.L	D5,D0*/
/*3AA6	ADDQ.L	#1,D0*/
/*3AA8	MOVE.L	D0,-(A7)*/
/*3AAA	JSR	394C*/
/*3AAE	ADDQ.L	#4,A7*/
			f394c(arg+1);	/* recursive */
/*3AB0	SUBQ.L	#1,D7*/
/*3AB2	BRA.S	3A88*/
		}
	}
/*3AB4	MOVEM.L	(A7)+,D5/D6/D7/A4/A5*/
/*3AB8	UNLK	A6*/
/*3ABA	RTS*/
}
