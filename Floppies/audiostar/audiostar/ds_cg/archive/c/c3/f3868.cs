#include "../../headers.h"

struct structx *f3868(arg1,arg2)
struct struct16 *arg1[];
{
	int d7,d6,d5;
/*3868	TST.B	FF68(A7)*/
/*386C	LINK	A6,#FFF4*/
/*3870	MOVEM.L	D7/D6/D5,-(A7)*/
/*3874	MOVEQ	#0,D5*/
	d5=0;
	for (d7=0; d7<17; d7++)
	{
/*3876	MOVEQ	#0,D7*/
/*3878	CMPI.L	#11,D7*/
/*387E	BGE.L	391C*/
/*3882	MOVE.L	D7,D0*/
/*3884	ASL.L	#2,D0*/
/*3886	LEA	9BE0,A0*/
/*388C	ADDA.L	D0,A0*/
/*388E	MOVE.L	D5,(A0)*/
		e9be0[d7]=d5;
/*3890	ADDQ.L	#1,D5*/
		d5++;
/*3892	MOVE.L	D7,-(A7)*/
/*3894	JSR	73DE*/
/*389A	ADDQ.L	#4,A7*/
/*389C	TST.L	D0*/
/*389E	BNE.L	3916*/
		if (f73de(d7)!=0)
			continue;
		for (d6=0; d7>d6; d6++)
		{
/*38A2	MOVEQ	#0,D6*/
/*38A4	CMP.L	D6,D7*/
/*38A6	BLE.L	3916*/
/*38AA	LEA	4984,A0*/
/*38B0	ADDA.L	D7,A0*/
/*38B2	MOVEQ	#0,D0*/
/*38B4	MOVE.B	(A0),D0*/
/*38B6	LEA	4984,A0*/
/*38BC	ADDA.L	D6,A0*/
/*38BE	MOVEQ	#0,D1*/
/*38C0	MOVE.B	(A0),D1*/
/*38C2	CMP.L	D0,D1*/
/*38C4	BNE.S	3912*/
		if (e4984[d7]!=e4984[d6])
			continue;
/*38C6	MOVE.L	D6,D0*/
/*38C8	ASL.L	#5,D0*/
/*38CA	LEA	4998,A0*/
/*38D0	ADDA.L	D0,A0*/
/*38D2	LEA	C(A0),A0*/
/*38D6	MOVE.L	D7,D0*/
/*38D8	ASL.L	#5,D0*/
/*38DA	LEA	4998,A1*/
/*38E0	ADDA.L	D0,A1*/
/*38E2	LEA	C(A1),A1*/
/*38E6	MOVE.L	A0,-(A7)*/
/*38E8	MOVE.L	A1,-(A7)*/
/*38EA	JSR	8894*/
/*38F0	ADDQ.L	#8,A7*/
/*38F2	TST.L	D0*/
/*38F4	BEQ.S	3912*/
		if (f8894(&rstructs[d7].r_contents,&rstructs[d6].r_contents)==0)
			continue;
/*38F6	MOVE.L	D6,D0*/
/*38F8	ASL.L	#2,D0*/
/*38FA	LEA	9BE0,A0*/
/*3900	ADDA.L	D0,A0*/
/*3902	MOVE.L	D7,D0*/
/*3904	ASL.L	#2,D0*/
/*3906	LEA	9BE0,A1*/
/*390C	ADDA.L	D0,A1*/
/*390E	MOVE.L	(A0),(A1)*/
		e9be0[d7]=e9be0[d6];
/*3910	BRA.S	3916*/
		break;
/*3912	ADDQ.L	#1,D6*/
/*3914	BRA.S	38A4*/
		}
/*3916	ADDQ.L	#1,D7*/
/*3918	BRA.L	3878*/
	}
/*391C	MOVE.L	C(A6),9BDC*/
	e9bdc=arg2;
/*3924	MOVE.L	8(A6),9BD8*/
	e9bd8=arg1;
/*392C	CLR.L	9C24*/
	e9c24=0;
/*3932	MOVE.L	#0,-(A7)*/
/*3938	JSR	394C*/
/*393C	ADDQ.L	#4,A7*/
	f394c(0);
/*393E	MOVE.L	9C24,D0*/
	return(e9c24);
/*3944	MOVEM.L	(A7)+,D5/D6/D7*/
/*3948	UNLK	A6*/
/*394A	RTS*/
}
