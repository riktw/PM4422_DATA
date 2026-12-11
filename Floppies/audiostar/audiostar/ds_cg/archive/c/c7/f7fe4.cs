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

extern int e1e74,e24cc,e24d0,e24d4,e24d8,e24dc;
extern struct struct32 e4998[];
extern struct struct16 eaab4[];
extern int eabf4[];
extern struct struct8 eac00[];
extern struct struct16 eac28[];
extern int ead68,ead6c;

f7fe4(arg)
struct struct1268 *arg;
{
/*7FE4	TST.B	FF7C(A7)*/
/*7FE8	LINK	A6,#0*/
/*7FEC	MOVE.L	A5,-(A7)*/
/*7FEE	MOVEA.L	8(A6),A5*/
/*7FF2	MOVE.L	24CC,4(A5)*/
	arg->nstruct16_1=e24cc;
/*7FFA	MOVE.L	24CC,D0*/
/*8000	ASL.L	#4,D0*/
/*8002	MOVEA.L	A5,A0*/
/*8004	ADDQ.L	#8,A0*/
/*8006	MOVE.L	D0,-(A7)*/
/*8008	MOVE.L	A0,-(A7)*/
/*800A	PEA	AAB4*/
/*8010	JSR	81BC*/
/*8014	LEA	C(A7),A7*/
	f81bc(eaab4,arg->s16_1,e24cc*sizeof(struct struct16));
/*8018	MOVE.L	24D0,148(A5)*/
	arg->nint=e24d0;
/*8020	MOVE.L	24D0,D0*/
/*8026	ASL.L	#2,D0*/
/*8028	MOVEA.L	A5,A0*/
/*802A	LEA	14C(A0),A0*/
/*802E	MOVE.L	D0,-(A7)*/
/*8030	MOVE.L	A0,-(A7)*/
/*8032	PEA	ABF4*/
/*8038	JSR	81BC*/
/*803C	LEA	C(A7),A7*/
	f81bc(eabf4,arg->i,e24d0*sizeof(int));
/*8040	MOVE.L	24D4,158(A5)*/
	arg->i0158=e24d4;
/*8048	MOVEA.L	A5,A0*/
/*804A	LEA	15C(A0),A0*/
/*804E	MOVE.L	#28,-(A7)*/
/*8054	MOVE.L	A0,-(A7)*/
/*8056	PEA	AC00*/
/*805C	JSR	81BC*/
/*8060	LEA	C(A7),A7*/
	f81bc(eac00,arg->s8,5*sizeof(struct struct8));
/*8064	MOVEA.L	A5,A0*/
/*8066	LEA	184(A0),A0*/
/*806A	MOVE.L	#220,-(A7)*/
/*8070	MOVE.L	A0,-(A7)*/
/*8072	PEA	4998*/
/*8078	JSR	81BC*/
/*807C	LEA	C(A7),A7*/
	f81bc(e4998,arg->s32,17*sizeof(struct struct32));
/*8080	MOVE.L	24D8,3A4(A5)*/
	arg->nstruct16_2=e24d8;
/*8088	MOVE.L	24D8,D0*/
/*808E	ASL.L	#4,D0*/
/*8090	MOVEA.L	A5,A0*/
/*8092	LEA	3A8(A0),A0*/
/*8096	MOVE.L	D0,-(A7)*/
/*8098	MOVE.L	A0,-(A7)*/
/*809A	PEA	AC28*/
/*80A0	JSR	81BC*/
/*80A4	LEA	C(A7),A7*/
	f81bc(eac28,arg->s16_2,e24d8*sizeof(struct struct16));
/*80A8	MOVE.L	24DC,4E8(A5)*/
	arg->i04e8=e24dc;
/*80B0	MOVE.L	AD68,4EC(A5)*/
	arg->i04ec=ead68;
/*80B8	MOVE.L	AD6C,4F0(A5)*/
	arg->i04f0=ead6c;
/*80C0	MOVE.L	1E74,4F4(A5)*/
	arg->i04f4=e1e74;
/*80C8	MOVEA.L	(A7)+,A5*/
/*80CA	UNLK	A6*/
/*80CC	RTS*/
}
