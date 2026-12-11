#ifndef assinclude		/* no typedefs in assembler include */
/*	typedefs	*/

typedef char			BIT8;
typedef unsigned short		BIT16;
typedef unsigned short		ushort;
typedef unsigned int		uint;

#endif

/*	system parameters	*/
#define	NCHANNELS		2	/* # of input channels */
#define	NSTORES			4	/* # averager stores */
#define	NTRACES			4	/* max. # traces on screen */
#define	NMODES			4	/* # acquisition modes */
#define	MAXAROPRND		4	/* max. # source operands in trace */
					/* arith. cmd */
#define NTRCFG			3	/* # trace configurations on screen */
					/* (1,2,4-trace) */
#define NTXCFG			3	/* # text configurations on screen */
#define	CLK68000		8	/* 68000 clock freq. (MHz) */
#define	CLK6800			((CLK68000 * 1000)/10)
					/* 6800 Enable clock (kHz) */
#define	TCLICK			100	/* Click duration (us)		*/
#define	S_ATTACK		2000	/* Short tone attack time (us)	*/
#define	S_SUSTAIN		2000	/* Short tone sustain time (us)	*/
#define	L_ATTACK		25000	/* Long tone attack time (us)	*/
#define	L_SUSTAIN		40000	/* Long tone sustain time (us)	*/

/*	general		*/
#define OFF			0
#define ON			1
#define FALSE			0
#define TRUE			1
#define	NEGATIVE		0
#define	POSITIVE		1
#define	LOSTORE			0
#define HISTORE			1

/*	front scanning		*/
#define	BUFLEN			40	/* length of cyclic input buffer */
					/* (must be multiple of 4) */
#define	REPDEL			10	/* auto-repeat delay for cursor keys*/

/*     (input.type)	*/
#define PARAMSETTING		0
#define MISCELCOMMAND		1
#define KEYPRESSED		2

/*	keys and switches	*/
#define	NKEYS			34	/* number of keys		*/
#define NCKEYS			32	/* number of command keys	*/
#define NUMKEY0			0
#define NUMKEY1			1
#define NUMKEY2			2
#define NUMKEY3			3
#define NUMKEY4			4
#define NUMKEY5			5
#define NUMKEY6			6
#define NUMKEY7			7
#define NUMKEY8			8
#define NUMKEY9			9
#define PNKEY			10
#define DTKEY			11
#define ADDITIONKEY		12
#define SUBTRACTIONKEY		13
#define DIRECTIONKEY		14
#define ERASEKEY		15
#define STORE1KEY		16
#define STORE2KEY		17
#define STORE3KEY		18
#define STORE4KEY		19
#define MARKERKEY		20
#define ANALKEY			21
#define DIRAVKEY		22
#define	ALTAVKEY		23
#define STIMKEY			24
#define RUNSTOPKEY		25
#define TRACE4KEY		26
#define SUPERIMPKEY		27
#define	NORMALIZEKEY		28
#define RESTOREKEY		29
#define PRINTOUTKEY		30
#define PFEEDKEY		31
#define ACQMODESWITCH		32
#define SENS1SWITCH		33
#define SENS2SWITCH		34
#define INPUTCHANNELSWITCH	35
#define REPRATESWITCH		36
#define STIMLEVELSWITCH		37
#define MASKLEVELSWITCH 	38
#define FREQUENCYSWITCH		39
#define STIMTYPESWITCH		40
#define STIMCHANNELSWITCH	41
#define STIMPOLARITYSWITCH	42
#define DSPLAYGAINSWITCH	43
#define LEFTCURSORKEY		44
#define RIGHTCURSORKEY		45
#define OVERLOADREJSWITCH	46
#define INPUTAVSWITCH		47


/*     (acqstate)	*/
#define STOP			0
#define STIM			1
#define RUN			2

/*	(mainstate)	*/
#define ACQUISITION		0
#define ANALYSIS		1


/*   (recognized)	*/
#define NONEYET			0
#define ERASTART		1
#define NUMSTART		2
#define PNSTART			3
#define DTSTART			4
#define ARITHSOURCE		5
#define ARITHOPERATOR		6
#define ARITHDIRECTION		7
#define CMDERROR		8
#define	DSYNSTART		9
#define	DSYN			10
#define	DSYN2			11

#define CANCERACMD		12
#define ERASTOCMD		13
#define ERAMRKSCMD		14
#define SLSETMRKCMD		15
#define ARITHCMD		16
#define PNCMD			17
#define DTCMD			18
#define	ERRORRESET		19
#define	DSYNCMD			20

/*	DSPLAYmode	*/
#define INPUTDSPLAY		0
#define AVDSPLAY		1

/*	display	*/
#define GRAPHICXMAX		255

/*	inputmode	*/
#define SINGLE			0
#define DUAL			1

/*	fillmode	*/
#define SINGLEFILL		0
#define DUALFILL		1
#define ALTFILL			2

/*	avmode		*/
#define DIRECT			0
#define ALTERNATE		1

/*	trigger source	*/
#define	INTERNAL		0
#define	EXTERNAL		1

/*	mode		*/
#define	BAER			0
#define	CERA			1
#define	MLR			2
#define	ECOCHG			3

/* polarity switch setting */
#define POSPOL			1
#define	NEGPOL			2
#define	ALTPOL			0
#define	VARPOL			3	/* polarity undefined for tone	*/

#define	POLBIT			15

/* stimulation type */
#define CLICK			1
#define LONGTONE		2
#define	SHORTTONE		0

/*	leds	*/
#define	ALTAVLED		0x0080
#define DIRAVLED		0x0040
#define RUNLED			0x0020
#define	STORE2LED		0x0010
#define	STORE4LED		0x0008
#define ERALED			0x0004
#define OVRLD2LED		0x0002
#define	OVRLD1LED		0x0001
#define STORE1LED		0x1000
#define STORE3LED		0x0800
#define	PRINTLED		0x0200
#define ANALLED			0x0100

#define OVLMAX			2	/* # front scan activations overload */
					/* led stays on */
#define	LEDDELAY		1000000 /* time leds are on at power-up */

/*	errorstatus	*/
#define NOERROR			0
#define	INVALIDCMD		1
#define	MODECONFLICT		2
#define	SENS1CONFLICT		3
#define	SENS2CONFLICT		4
#define	REPRCONFLICT		5
#define	STIMLCONFLICT		6
#define	ALT2CHANCONFLICT	7
#define	ACTSTORESCONFLICT	8

/*	markers		*/
#define MAXMARKERS		5
#define MRKLEN1			40
#define MRKLEN2			20
#define MRKLEN4			10

/*	patient,date	*/
#define PNLENGTH		8
#define DTLENGTH		6

/*	screen params */
#define XDIVISIONS		10
#define SCRH1TAR		256
#define	SCRH2TAR		256
#define SCRH4TAR		260
#define YDIVS1TAR		4
#define YDIVS2TAR		8
#define YDIVS4TAR		13
#define DOTS1TARDIV		64   /*SCRH1TAR/YDIVS1TAR*/
#define MSGXPOS			0
#define MSGYPOS			259
#define YOFFSET			4   /*y-origin relative to bottom of screen*/

#define STOTRACE		0
#define	ADDTRACE		1
#define SUBTRACE		2
#define NRMTRACE		3

#define SMPSWP			256

/*	plotter parameters	*/
#define PLOTYMUL		7	/* 1 screen pixel height is 7/4 */
#define	PLOTYDIV		4	/* plotter steps */
#define	PLOTXMUL		2	/* 1 screen pixel width is 2 plotter */
					/* steps */
#define	PCHARSIZ		2	/* character magnification (basic */
					/* char is 6*6 steps */
#define PCHARWIDTH		(PCHARSIZ*6) /* character width in steps */

#define MAXNBPLINE		28	/* max # of print lines in non-BAER */
#define MAXBPLINE		25	/*                         BAER     */
#define MAXPLINE		28	/*                         overall  */
#define MAXPCOLUMN		44      /*                columns           */

/*	inputchannel	*/
/* beware, this codes are directly related to the data from the switch */
#define	I			1
#define	II			2
#define	IANDII			0

/*	memory addresses	*/
#ifdef RAMBASED
#define	ROMBEGIN		0x20000
#define	ROMLENGTH		0xc000
#define	RAMBEGIN		0x2c000
#define	RAMLENGTH		0x4000
#else
#define	ROMBEGIN		0
#define	ROMLENGTH		0x10000
#define	RAMBEGIN		0x20000
#define	RAMLENGTH		0x4000
#endif RAMBASED
#define	VECTBEGIN		0		/* 68000 vector area */
#define	PWRUPBEGIN		ROMBEGIN+0x80	/* start addr power-up/diagn tests */
#define	TEXTBEGIN		ROMBEGIN+0x300	/* start addr text section */
#define	STACKSIZE		512
#define	LATCH1ADDR		0x3c400
#define	LATCH2ADDR		0x3c800
#define	LATCH3ADDR		0x3c000
#define	ACIAADDR		0x3cc00
#define	GDCADDR			0x3d000
#define	VIAADDR			0x3f000
#define	PTMADDR			0x3f400
#define LEDPTR 			((BIT16 *) LATCH2ADDR)
#define DIPRPTR 		((BIT16 *) LATCH3ADDR)

/*	stimulator interface	*/
/* Frequency codes */
#define FREQ500			0x4030
#define FREQ1K			0x0020
#define FREQ2K			0x4010
#define FREQ3K			0x0010
#define FREQ4K			0x0000
#define FREQ8K			0x4000


/*
 * Fields for electronic attenuator and relays
 */
#define	RATTEN		0x0048		/* right channel attenuator	*/
#define	RRELAYS		0x0005		/* right channel relays		*/
#define	LATTEN		0x0082		/* left channel attenuator	*/
#define	LRELAYS		0x0600		/* left channel relays		*/

/* Attentuation codes for tone burst and mask.
 * Click gives 10dB less than code indicates
 */
#define	RATT0DB			0x0048 /*0000000001001000*/
#define	RATT_10DB		0x0040 /*0000000001000000*/
#define	RATT_20DB		0x0008 /*0000000000001000*/
#define	RATT_30DB		0x0000 /*0000000000000000*/
#define	RREL_40DB		0x0001 /*0000000000000001*/
#define	RREL_80DB		0x0004 /*0000000000000100*/

#define	R0DB			(RATT0DB|RREL_40DB|RREL_80DB)
#define	R_10DB			(RATT_10DB|RREL_40DB|RREL_80DB)
#define	R_20DB			(RATT_20DB|RREL_40DB|RREL_80DB)
#define	R_30DB			(RATT_30DB|RREL_40DB|RREL_80DB)
#define	R_40DB			(RATT0DB|RREL_80DB)
#define	R_50DB			(RATT_10DB|RREL_80DB)
#define	R_60DB			(RATT_20DB|RREL_80DB)
#define	R_70DB			(RATT_30DB|RREL_80DB)
#define	R_80DB			(RATT0DB|RREL_40DB)
#define	R_90DB			(RATT_10DB|RREL_40DB)
#define	R_100DB			(RATT_20DB|RREL_40DB)
#define	R_110DB			(RATT_30DB|RREL_40DB)
#define R_120DB			RATT0DB
#define R_130DB			RATT_10DB
#define R_140DB			RATT_20DB
#define	R_150DB			RATT_30DB

#define	LATT0DB			0x0082 /*0000000010000010*/
#define	LATT_10DB		0x0080 /*0000000010000000*/
#define	LATT_20DB		0x0002 /*0000000000000010*/
#define	LATT_30DB		0x0000 /*0000000000000000*/
#define	LREL_40DB		0x0200 /*0000001000000000*/
#define	LREL_80DB		0x0400 /*0000010000000000*/

#define	L0DB			(LATT0DB|LREL_40DB|LREL_80DB)
#define	L_10DB			(LATT_10DB|LREL_40DB|LREL_80DB)
#define	L_20DB			(LATT_20DB|LREL_40DB|LREL_80DB)
#define	L_30DB			(LATT_30DB|LREL_40DB|LREL_80DB)
#define	L_40DB			(LATT0DB|LREL_80DB)
#define	L_50DB			(LATT_10DB|LREL_80DB)
#define	L_60DB			(LATT_20DB|LREL_80DB)
#define	L_70DB			(LATT_30DB|LREL_80DB)
#define	L_80DB			(LATT0DB|LREL_40DB)
#define	L_90DB			(LATT_10DB|LREL_40DB)
#define	L_100DB			(LATT_20DB|LREL_40DB)
#define	L_110DB			(LATT_30DB|LREL_40DB)
#define L_120DB			LATT0DB
#define L_130DB			LATT_10DB
#define L_140DB			LATT_20DB
#define	L_150DB			LATT_30DB

#define MASKOFF			0
#define	LSTIM			0
#define	RSTIM			0x0800

#define	STIMPOS			0x8000
#define	STIMNEG			0

#define	LTONE			0x1000
#define	STONE			0

/*	preamplifier interface	*/
#define SENS11			0x02	/* 00000010 */
#define SENS12			0x06	/* 00000110 */
#define SENS15			0x01	/* 00000001 */
#define SENS110			0x05	/* 00000101 */
#define SENS120			0x03	/* 00000011 */
#define SENS150			0x07	/* 00000111 */

#define SENS21			0x40	/* 01000000 */
#define SENS22			0x60	/* 01100000 */
#define SENS25			0x80	/* 10000000 */
#define SENS210			0xa0	/* 10100000 */
#define SENS220			0xc0	/* 11000000 */
#define SENS250			0xe0	/* 11100000 */

#define LFLTSHORT		0x30	/* 00110000 */
#define LFLT1			0x0	/* 00000000 */
#define LFLT30			0x10	/* 00010000 */
#define LFLT200			0x20	/* 00100000 */

#define HFLT30			0x0	/* 00000000 */
#define HFLT300			0x40	/* 01000000 */
#define HFLT3K			0x80	/* 10000000 */

#define INSHORT			0x0	/* 00000000 */
#define INNOSHORT		0x08	/* 00001000 */

/* codes of strings with Roman numerals and graphic characters */
#define STARTACQSTR		"M+"
#define ROMAN1			'\201'
#define ROMAN2			'\202'
#define ROMAN3			'\203'
#define ROMAN4			'\204'
#define ROMAN5			'\205'
#define PFEEDSTR		"\206"
#define STIM1STR		"\207"
#define STIM2STR		"\210"
#define STARTSTIMSTR		"\210"
#define DIRSTR			"\211"
#define IM1STR			"1\211M"
#define	IM1M2STR		"M\137\211M"
#define MASKSTR			"\212\213"
#define TR4STR			"4\214\215"
#define SIMPSTR			"\216\217"
#define PRINTSTR		"\220"
#define MARKSTR			"\221\222"
#define REPRSTR			"SET \210/s TO "
#define STIMLSTR		"SET dB\210 TO "
#define SENS1STR		"SET uV/div1 TO "
#define SENS2STR		"SET uV/div2 TO "
