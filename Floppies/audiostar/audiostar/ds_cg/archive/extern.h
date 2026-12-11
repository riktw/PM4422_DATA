extern int cglevel,debug,tokpatlen,nallreg,stackheight;
extern int allocregs[];
extern int nemlines,e9c2c,e9c30,emopcode,eofflg;
extern int floattype;
extern int nneedreg;
extern int e9be0[NREGS];
extern int e9c38,emnum,e9c40;
extern int e9f44,e9f48;
extern int nstrent;
extern int procnum,e9f44;
extern int regnr,ea0d0;
extern int e7bd4[];
extern int typenregs[NREGTYPES],*typeregidxp[NREGTYPES];
extern int lookahead;
extern int part_size;
extern int e9bc8[MAXCREG];
extern int holno;
extern int ea058;
extern int gap;
extern int e0f54;
extern int part_data;
extern unsigned int e82bc,e82c0,e82c4,e82c8;
extern int ea04c;
extern int cursegm;

extern unsigned short sdcbodflg;
extern unsigned short bopflg;
extern short argtypmask[14];
extern unsigned short symbclass;
extern unsigned short ea054;
extern short lfnrnum;
extern short fnrnum;

extern char rules[],e4984[];
extern char e9a84[];
extern char e0780[];
extern char *stradrs[];
extern char e2214[];
extern char e9c44[];
extern char e9d44[];
extern char *emmnemos[];
extern char e696c[];
extern char *codestrings[];
extern char labstr[];
extern char *progname;
extern char e9f4c[];
extern char *segnames[4];
extern char *label;
extern char outbuf[];

extern struct leaf ematts[5];
extern struct struct8 *e8310[];
extern struct struct8 ead74[5],ead9c[4]; /* only ref'ed thru driving table */

extern struct node nodes[];

extern struct token tokens[];

extern struct rstruct rstructs[],**e8298[];

extern struct struct12 e5f20[65];

extern struct struct16 e8184[];
extern int **e9bd8;
extern int *ead70;

extern struct tokatt *e24d4;
extern struct tokatt *e24dc;
extern struct tokatt stack[MAXFSTACK];
extern struct tokatt emlines[MAXEMLINES];
extern struct tokatt *ead68;

extern struct move moves[];

extern struct romplelem *romphead;

extern struct in e622c[];

extern struct structx *reglsthead;

extern struct struct24 e7fd4[];
extern struct regplelem *regphead;

extern struct reg savregs[NREG];

extern struct strnlelem *fnrhead,*labhead;
