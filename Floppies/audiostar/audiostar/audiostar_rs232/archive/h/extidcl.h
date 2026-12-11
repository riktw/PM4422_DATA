/*	LED control	*/
extern int storeleds[NSTORES];


/*	screen and plot layout		*/
extern BIT8 areaoffset[NTRCFG][NTRACES];
extern ushort pareaoffset[NTRCFG][NTRACES];
extern BIT8 ydivisions[NTRCFG];
extern BIT16 screenheight[NTRCFG];
extern ushort plotheight[NTRCFG];
extern BIT8 mrklar[NTRCFG];
extern BIT8 pmrklar[NTRCFG];
extern BIT8 textoffset[NTXCFG][NTRACES];
extern char *modewords[NMODES];
extern char *keywords[NCKEYS];
extern char baernums[MAXMARKERS][MAXMARKERS];
extern char nbaerypos[MAXNBPLINE];
extern char baerypos[MAXBPLINE];


/*	front scanning		*/
extern char gainarray[6];
extern char sensarray[6];
extern char modearray[4];
extern char reprarray[9];
extern char stimlarray[12];
extern short masklarray[7];
extern ushort freqarray[6];
extern char typearray[3];
extern char polarray[3];
extern BIT16 tim2narray[2][6];


/*	stimulator	*/
extern BIT16 freqcarray[6];
extern BIT16 attrarray[16];
extern BIT16 attlarray[16];
extern BIT16 typecarray[3];
extern BIT16 polcarray[3];
extern char tim3larray[9][6],tim3marray[9][6];

/*	preamplifier	*/
extern char sens1carray[6],sens2carray[6];
extern char lfiltcarray[4],hfiltcarray[4];

/*	DIP-switches	*/
extern ushort analtarray[8];

/*	computer interface	*/
extern struct
{
	char devname[8];
	char version[8];
	char comment[48];
} deviceid;

extern int liml[5],limh[5];
extern char remotemsg[3];
extern char krcode[NKEYS+1];
