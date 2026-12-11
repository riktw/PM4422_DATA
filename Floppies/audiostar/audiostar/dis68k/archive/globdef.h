#ifdef MAIN

char sizestr[][3]={".b",".w",".l"};
char szstr[][3]={".w",".l"};

#ifdef PMDS_II
#define	NSYSCALL	62
char *scallnm[]=
{
	"indir","exit","fork","read","write","open",
	"close","wait","creat","link","unlink",
	"unknown","chdir","time","mknod","chmod",
	"chown","break","stat","seek","getpid",
	"mount","umount","setuid","getuid","stime",
	"ptrace","alarm","fstat","pause","utime",
	"unknown","unknown","access","nice","ftime",
	"sync","kill","unknown","unknown","unknown",
	"dup","pipe","times","prof","unknown",
	"setgid","getgid","sig","unknown","unknown",
	"acct","unknown","lock","ioctl","unknown",
	"unknown","unknown","unknown","exece","umask",
	"chroot"
};
#endif PMDS_II

#else MAIN

extern char sizestr[][3];
extern char szstr[][3];

#ifdef PMDS_II
#define	NSYSCALL	62
extern char *scallnm[];
#endif PMDS_II

#endif MAIN
struct mnem
{
	char *abcd,*add,*adda,*addi,*addq,*addx,
	*and,*andi,*asl,*asr,
	*bcc[16],
	*bchg,*bclr,*bra,*bset,*bsr,*btst,
	*chk,*clr,*cmp,*cmpa,*cmpi,*cmpm,
	*dbcc[16],
	*divs,*divu,
	*eor,*eori,*exg,*ext,*jmp,*jsr,*lea,*link,
	*lsl,*lsr,
	*move,*movea,*movem,*movep,*moveq,
	*muls,*mulu,
	*nbcd,*neg,*negx,*nop,*not,*or,*ori,*pea,*reset,*rol,*ror,
	*roxl,*roxr,*rte,*rtr,*rts,
	*sbcd,
	*scc,*scs,*seq,*sf,*sge,*sgt,*shi,*sle,
	*sls,*slt,*smi,*sne,*spl,*st,*svc,*svs,
	*stop,*sub,*suba,*subi,*subq,*subx,*swap,*tas,*trap,*trapv,
	*tst,*unlk
};

struct reg
{
	char *a[8];
	char *d[8];
	char *usp,*ccr,*sr;
};

#ifdef MAIN
struct mnem mnems=
{
	"abcd","add","add","add","add","addx",
	"and","and","asl","asr",
	"bt","bf","bhi","bls","bcc","bcs","bne","beq",
	"bvc","bvs","bpl","bmi","bge","blt","bgt","ble",
	"bchg","bclr","bra","bset","bsr","btst",
	"chk","clr","cmp","cmp","cmp","cmpm",
	"dbt","dbf","dbhi","dbls","dbcc","dbcs","dbne","dbeq",
	"dbvc","dbvs","dbpl","dbmi","dbge","dblt","dbgt","dble",
	"divs","divu",
	"eor","eor","exg","ext","jmp","jsr","lea","link",
	"lsl","lsr",
	"move","move","movem","movep","move.l",
	"muls","mulu",
	"nbcd","neg","negx","nop","not","or","or","pea","reset","rol","ror",
	"roxl","roxr","rte","rtr","rts",
	"sbcd",
	"st","sf","shi","sls","scc","scs","sne","seq",
	"svc","svs","spl","smi","sge","slt","sgt","sle",
	"stop","sub","sub","sub","sub","subx","swap","tas","trap","trapv",
	"tst","unlk"
};

struct reg regs=
{
	"a0","a1","a2","a3","a4","a5","a6","sp",
	"d0","d1","d2","d3","d4","d5","d6","d7",
	"usp","ccr","sr"
};

#else MAIN
extern struct mnem mnems;
extern struct reg regs;
#endif MAIN
