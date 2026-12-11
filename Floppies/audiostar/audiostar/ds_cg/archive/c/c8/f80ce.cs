struct struct8
{
	int i0000,i0004;
};

struct struct16
{
	int i0000,i0004[3];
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

extern int e24cc,e24d0,e24d4,e24d8,e24dc;
extern struct struct32 e4998[];
extern struct struct16 eaab4[];
extern int eabf4[];
extern struct struct8 eac00[];
extern struct struct16 eac28[];
extern int ead68,ead6c;

f80ce(arg)
struct struct1268 *arg;
{
/*80CE	TST.B	FF7C(A7)*/
/*80D2	LINK	A6,#0*/
/*80D6	MOVE.L	A5,-(A7)*/
/*80D8	MOVEA.L	8(A6),A5*/
/*80DC	MOVE.L	4(A5),24CC*/
	e24cc=arg->nstruct16_1;
/*80E4	MOVE.L	24CC,D0*/
/*80EA	ASL.L	#4,D0*/
/*80EC	MOVEA.L	A5,A0*/
/*80EE	ADDQ.L	#8,A0*/
/*80F0	MOVE.L	D0,-(A7)*/
/*80F2	PEA	AAB4*/
/*80F8	MOVE.L	A0,-(A7)*/
/*80FA	JSR	81BC*/
/*80FE	LEA	C(A7),A7*/
	f81bc(arg->s16_1,eaab4,e24cc*sizeof(struct struct16));
/*8102	MOVE.L	148(A5),24D0*/
	e24d0=arg->nint;
/*810A	MOVE.L	24D0,D0*/
/*8110	ASL.L	#2,D0*/
/*8112	MOVEA.L	A5,A0*/
/*8114	LEA	14C(A0),A0*/
/*8118	MOVE.L	D0,-(A7)*/
/*811A	PEA	ABF4*/
/*8120	MOVE.L	A0,-(A7)*/
/*8122	JSR	81BC*/
/*8126	LEA	C(A7),A7*/
	f81bc(arg->i,eabf4,e24d0*sizeof(int));
/*812A	MOVE.L	158(A5),24D4*/
	e24d4=arg->i0158;
/*8132	MOVEA.L	A5,A0*/
/*8134	LEA	15C(A0),A0*/
/*8138	MOVE.L	#28,-(A7)*/
/*813E	PEA	AC00*/
/*8144	MOVE.L	A0,-(A7)*/
/*8146	JSR	81BC*/
/*814A	LEA	C(A7),A7*/
	f81bc(arg->s8,eac00,5*sizeof(struct struct8));
/*814E	MOVEA.L	A5,A0*/
/*8150	LEA	184(A0),A0*/
/*8154	MOVE.L	#220,-(A7)*/
/*815A	PEA	4998*/
/*8160	MOVE.L	A0,-(A7)*/
/*8162	JSR	81BC*/
/*8166	LEA	C(A7),A7*/
	f81bc(arg->s32,e4998,17*sizeof(struct struct32));
/*816A	MOVE.L	3A4(A5),24D8*/
	e24d8=arg->nstruct16_2;
/*8172	MOVE.L	24D8,D0*/
/*8178	ASL.L	#4,D0*/
/*817A	MOVEA.L	A5,A0*/
/*817C	LEA	3A8(A0),A0*/
/*8180	MOVE.L	D0,-(A7)*/
/*8182	PEA	AC28*/
/*8188	MOVE.L	A0,-(A7)*/
/*818A	JSR	81BC*/
/*818E	LEA	C(A7),A7*/
	f81bc(arg->s16_2,eac28,e24d8*sizeof(struct struct16));
/*8192	MOVE.L	4E8(A5),24DC*/
	e24dc=arg->i04e8;
/*819A	MOVE.L	4EC(A5),AD68*/
	ead68=arg->i04ec;
/*81A2	MOVE.L	4F0(A5),AD6C*/
	ead6c=arg->i04f0;
/*81AA	MOVE.L	4F4(A5),-(A7)*/
/*81AE	JSR	7C00*/
/*81B4	ADDQ.L	#4,A7*/
	f7c00(arg->i04f4);
/*81B6	MOVEA.L	(A7)+,A5*/
/*81B8	UNLK	A6*/
/*81BA	RTS*/
}
