f6b94(arg1,arg2)
register unsigned int arg1,arg2;
{
	register unsigned int d7;
/*6B94	TST.B	FF70(A7)*/
/*6B98	LINK	A6,#FFFC*/
/*6B9C	MOVEM.L	D7/D6/D5,-(A7)*/
/*6BA0	MOVE.L	C(A6),D6*/
/*6BA4	MOVE.L	8(A6),D5*/
	do
	{
/*6BA8	MOVE.L	D6,D1*/
/*6BAA	MOVE.L	D5,D0*/
/*6BAC	JSR	AB64@.dvu4@*/
/*6BB2	MOVE.L	D1,D7*/
		d7=arg1%arg2;
/*6BB4	MOVE.L	D6,D5*/
		arg1=arg2;
/*6BB6	MOVE.L	D7,D6*/
		arg2=d7;
/*6BB8	TST.L	D7*/
/*6BBA	BNE.S	6BA8*/
	} while (d7!=0);
/*6BBC	MOVE.L	D5,D0*/
	return(arg1);
/*6BBE	MOVEM.L	(A7)+,D5/D6/D7*/
/*6BC2	UNLK	A6*/
/*6BC4	RTS*/
/*6BC6		0000*/
}
