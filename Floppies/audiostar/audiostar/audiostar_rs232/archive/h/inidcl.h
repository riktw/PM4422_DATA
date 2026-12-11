/*	LED control	*/
int storeleds[NSTORES]={STORE1LED,STORE2LED,STORE3LED,STORE4LED};


/*	screen and plot layout		*/
BIT8 areaoffset[NTRCFG][NTRACES]=		/* unit: scanline */
{
  {0,0,0,0},
  {SCRH2TAR/2,0,0,0},
  {(9*SCRH4TAR)/YDIVS4TAR,(6*SCRH4TAR)/YDIVS4TAR,(3*SCRH4TAR)/YDIVS4TAR,0}
};

ushort pareaoffset[NTRCFG][NTRACES]=		/* unit: plotter grid line */
{
  {0,0,0,0},
  {(PLOTYMUL*SCRH2TAR)/(2*PLOTYDIV),0,0,0},
  {
    (PLOTYMUL*9*SCRH4TAR)/(PLOTYDIV*YDIVS4TAR),
    (PLOTYMUL*6*SCRH4TAR)/(PLOTYDIV*YDIVS4TAR),
    (PLOTYMUL*3*SCRH4TAR)/(PLOTYDIV*YDIVS4TAR),
    0
  }
};

BIT8 ydivisions[NTRCFG]={YDIVS1TAR,YDIVS2TAR,YDIVS4TAR};
ushort screenheight[NTRCFG]={SCRH1TAR,SCRH2TAR,SCRH4TAR};
ushort plotheight[NTRCFG]={(PLOTYMUL*SCRH1TAR)/PLOTYDIV,
                           (PLOTYMUL*SCRH2TAR)/PLOTYDIV,
                           (PLOTYMUL*SCRH4TAR)/PLOTYDIV};

BIT8 mrklar[NTRCFG]={MRKLEN1,MRKLEN2,MRKLEN4};
BIT8 pmrklar[NTRCFG]={(PLOTYMUL*MRKLEN1)/PLOTYDIV,
                      (PLOTYMUL*MRKLEN2)/PLOTYDIV,
                      (PLOTYMUL*MRKLEN4)/PLOTYDIV};

BIT8 textoffset[NTXCFG][NTRACES]=
{
  {112,0,0,0},
  {80,160,0,0},
  {80,120,160,200}
};

#ifdef	GSI
char *modewords[NMODES]={"ABR","CERA","MLR","ECOCHG"};
#else
char *modewords[NMODES]={"BAER","CERA","MLR","ECOCHG"};
#endif

char *keywords[NCKEYS]=
{
  "0","1","2","3","4","5","6","7","8","9",
  "ID","-/-/-",
  "+","-",DIRSTR,
  "M-","M1","M2","M3","M4",MARKSTR,
  "A",IM1STR,IM1M2STR,STARTSTIMSTR,STARTACQSTR,TR4STR,SIMPSTR,"/n","R",
  PRINTSTR,PFEEDSTR
};

char baernums[MAXMARKERS][MAXMARKERS]=
{
  {ROMAN5,0,0,0,0},
  {ROMAN3,ROMAN5,0,0,0},
  {ROMAN1,ROMAN3,ROMAN5,0,0},
  {ROMAN1,ROMAN2,ROMAN3,ROMAN5,0},
  {ROMAN1,ROMAN2,ROMAN3,ROMAN4,ROMAN5}
};

char nbaerypos[MAXNBPLINE]=	/* rel.pos. of print lines, all but BAER */
                 {
                   0,15,15,		/* PATIENT,DATE,MODE */
                   25,20,15,15,15,	/* TRACE,PPS,SWEEP,DISPLAY,V/DIV */
                   25,15,15,15,15,15,15,/* LATENCIES,MS,latency 1 - 5 */
                   25,15,15,15,15,15,	/* AMPLITUDE,uV,amplitude 1 - 4 */
                   25,15,15,15,15,15,	/* STIM,MASK,FREQ,POL,L/R,REJ */
                   25			/* MEDELEC  AUDIOSTAR */
                 };

char baerypos[MAXBPLINE]=	/* rel.pos. of print lines, BAER */
                 {
                   30,15,15,		/* PATIENT,DATE,MODE */
                   30,20,15,15,15,	/* TRACE,PPS,SWEEP,DISPLAY,V/DIV */
                   30,15,15,15,15,15,15,/* LATENCIES,MS,latency 1 - 5 */
                   15,15,15,		/* latency 6 - 8 */
                   30,15,15,15,15,15,	/* STIM,MASK,FREQ,POL,L/R,REJ */
                   30			/* MEDELEC  AUDIOSTAR */
                 };


/*	front scanning		*/
char gainarray[6]={1,5,10,20,50,100};
char sensarray[6]={50,20,10,5,2,1};				/* uV/DIV */
char modearray[4]={BAER,CERA,MLR,ECOCHG};
char reprarray[9]={0,1,2,5,10,20,40,50,100};			/* pps */
char stimlarray[12]={0,10,20,30,40,50,60,70,80,90,100,110};	/* dB */
short masklarray[7]={-150,-40,-30,-20,-10,0,10};		/* dB */
char typearray[3]={SHORTTONE,CLICK,LONGTONE};
ushort freqarray[6]={500,1000,2000,3000,4000,8000};		/* Hz */
char polarray[3]={ALTPOL,POSPOL,NEGPOL};


/*	DIP-switches	*/
ushort analtarray[8]={10,20,100,300,500,1000,1000,1000};	/* ms */


/*	stimulator	*/
BIT16 typecarray[3]={STONE,STONE,LTONE};
BIT16 freqcarray[6]={FREQ500,FREQ1K,FREQ2K,FREQ3K,FREQ4K,FREQ8K};
BIT16 polcarray[3]={STIMPOS,STIMPOS,STIMNEG};
BIT16 attrarray[16]={R_150DB,R_140DB,R_130DB,R_120DB,R_110DB,R_100DB,R_90DB,
                     R_80DB,R_70DB,R_60DB,R_50DB,R_40DB,R_30DB,R_20DB,R_10DB,
                     R0DB};
BIT16 attlarray[16]={L_150DB,L_140DB,L_130DB,L_120DB,L_110DB,L_100DB,L_90DB,
                     L_80DB,L_70DB,L_60DB,L_50DB,L_40DB,L_30DB,L_20DB,L_10DB,
                     L0DB};

BIT16 tim2narray[2][6]=
{
  {32,65,130,195,260,520},
  {2,4,8,12,16,32}
};

char tim3marray[9][6]=
{
  {255,255,255,255,255,255},	/* ext */
  {130,130,130,130,130,130},	/* 1 pps */
  {130,130,130,130,130,130},	/* 2 pps */
  {51,104,209,156,209,209},	/* 5 pps */
  {25,51,104,156,209,209},	/* 10 pps */
  {0,25,51,77,104,209},		/* 20 pps */
  {0,12,25,38,51,104},		/* 40 pps */
  {4,9,19,29,39,79},		/* 50 pps */
  {0,4,9,14,19,39}		/* 100 pps */
};

char tim3larray[9][6]=
{
  {255,255,255,255,255,255},	/* ext */
  {3,7,15,23,31,63},		/* 1 pps */
  {1,3,7,11,15,31},		/* 2 pps */
  {1,1,1,3,3,7},		/* 5 pps */
  {1,1,1,1,1,3},		/* 10 pps */
  {25,1,1,1,1,1},		/* 20 pps */
  {12,1,1,1,1,1},		/* 40 pps */
  {1,1,1,1,1,1},		/* 50 pps */
  {4,1,1,1,1,1}			/* 100 pps */
};


/*	preamplifier	*/
char sens1carray[6]={SENS150,SENS120,SENS110,SENS15,SENS12,SENS11};
char sens2carray[6]={SENS250,SENS220,SENS210,SENS25,SENS22,SENS21};
char lfiltcarray[4]={LFLT1,LFLT30,LFLT200,LFLT200};
char hfiltcarray[4]={HFLT30,HFLT300,HFLT3K,HFLT3K};

/*	computer interface	*/
#define	dquote(s)	"s"
struct
{
	char devname[8];
	char version[8];
	char comment[48];
} deviceid=
{
#ifdef GSI
	"GSI50   ",
#else
	"AUDSTAR ",
#endif
	VERSION,
#ifdef ITFDEB
	"\rThis is a version for interface debugging    \r\n"
#else
	"\r                                               "
#endif ITFDEB
};

int liml[5]=
{
  -42,-11,-11,-11,-11   /* limits of arrays */
};

int limh[5]=
{
  8,511,511,511,511
};

char *remotemsg[3]=
{
  "",
  "REMOTE",
  ""
};

char krcode[NKEYS+1]=	/* key recoding: interface codes to internal	*/
{
  255,			/* 0 not used	*/
  8,9,10,11,4,0,1,2,3,7,
  6,13,16,17,18,19,20,21,22,23,
  24,26,25,27,33,34,36,37,39,40,
  41,43,45,44
};
