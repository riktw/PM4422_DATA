/************************************************************************/
/*									*/
/*	Description of 6522 VIA		 				*/
/*									*/
/************************************************************************/
#ifndef assinclude	/* no typedefs in assembler include */
typedef struct	/* write registers */
{
  char dumreg0,outregb,dumreg1,outrega,dumreg2,dirregb,dumreg3,dirrega,
       dumreg4,t1lcount,dumreg5,t1hcount,dumreg6,t1llatch,dumreg7,t1hlatch,
       dumreg8,t2lcount,dumreg9,t2hcount,dumreg10,shiftreg,dumreg11,auxcreg,
       dumreg12,pericreg,dumreg13,iflagreg,dumreg14,ienareg,dumreg15,outnhrega;
} WVIAREGS;

typedef struct /* read registers */
{
  char dumreg0,inregb,dumreg1,inrega,dumreg2,dirregb,dumreg3,dirrega,
       dumreg4,t1lcount,dumreg5,t1hcount,dumreg6,t1llatch,dumreg7,t1hlatch,
       dumreg8,t2lcount,dumreg9,t2hcount,dumreg10,shiftreg,dumreg11,auxcreg,
       dumreg12,pericreg,dumreg13,iflagreg,dumreg14,ienareg,dumreg15,innhrega;
} RVIAREGS;


typedef union
{
  WVIAREGS w;
  RVIAREGS r;
} VIA;

#else			/* register definition for assembler modules */

#define	OUTREGB		1
#define	INREGB		1
#define	OUTREGA		3
#define	INREGA		3
#define	DIRREGB		5
#define	DIRREGA		7
#define	T1LCOUNT	9
#define	T1HCOUNT	11
#define	T1LLATCH	13
#define	T1HLATCH	15
#define	T2LCOUNT	17
#define	T2HCOUNT	19
#define	SHIFTREG	21
#define	AUXREG		23
#define	PERICREG	25
#define	IFLAGREG	27
#define	IENAREG		29
#define	OUTNHREGA	31
#define	INNHREGA	31

#endif

/************************************************************************/
/*									*/
/*	Codes for peripheral control register				*/
/*									*/
/************************************************************************/

/* CA2/CB2 control */
#define CA2INA		0	/* CA2 input, negative active edge */
#define CA2INAINT	2	/* CA2 input, negative active edge, interrupt */
#define CA2IPA		4	/* CA2 input, positive active edge */
#define CA2IPAINT	6	/* CA2 input, positve active edge, interrupt */
#define CA2OHANDSH	8	/* CA2 output, handshake */
#define CA2OPULSE	10	/* CA2 output, pulse */
#define CA2OLOW		12	/* CA2 output, low level */
#define CA2OHIGH	14	/* CA2 output, high level */

#define CB2INA		0	/* CB2 input, negative active edge */
#define CB2INAINT	2<<4	/* CB2 input, negative active edge, interrupt */
#define CB2IPA		4<<4	/* CB2 input, positive active edge */
#define CB2IPAINT	6<<4	/* CB2 input, positve active edge, interrupt */
#define CB2OHANDSH	8<<4	/* CB2 output, handshake */
#define CB2OPULSE	10<<4	/* CB2 output, pulse */
#define CB2OLOW		12<<4	/* CB2 output, low level */
#define CB2OHIGH	14<<4	/* CB2 output, high level */

/* CA1/CB1 interrupt control */
#define CA1INA		0	/* CA1 input, negative active edge */
#define CA1IPA		1	/* CA1 output, positive active edge */
#define CB1INA		0	/* CB1 output, negative active edge */
#define CB1IPA		1<<4	/* CB1 output, positive active edge */

/************************************************************************/
/*									*/
/*	Codes for auxilliary control register				*/
/*									*/
/************************************************************************/

/* PA/PB latching control */
#define PALATCHDIS	0	/* input latching PA on CA1 disabled */
#define PALATCHENA	1	/* input latching PA on CA1 enabled */
#define PBLATCHDIS	0	/* input latching PB on CB1 disabled */
#define PBLATCHENA	2	/* input latching PB on CB1 enabled */

/* Timer control */
#define TINTT1		0	/* timed interrupt each time T1 is loaded */
#define CINTT1		64	/* continuous interrupts T1 */
#define T1PB7DIS	0	/* PB7 control by T1 disabled */
#define T1PB7ENA	128	/* PB7 control by T1 enabled */
#define TINTT2		0	/* timed interrupt each time T2 is loaded */
#define T2CNTPB6	32	/* count down T2 with pulses on PB6 */

/* Shift register control */
#define SRDIS		0	/* shift register disabled */
#define SRINT2		4	/* shift in under T2 control */
#define SRINPH2		8	/* shift in under PHI2 control */
#define SRINCB2		12	/* shift in under external CB2 control */
#define SROUTFT2	16	/* shift out free running at T2 rate */
#define SROUTT2		20	/* shift out under T2 control */
#define SROUTPH2	24	/* shift out under PHI2 control */
#define SROUTCB2	28	/* shift out under external CB2 control */

/************************************************************************/
/*									*/
/*	Values of flags in interrupt flag and enable register		*/
/*									*/
/************************************************************************/
#define CA2INT		1	/* CA2 active edge */
#define CA1INT		2	/* CA1 active edge */
#define SRINT		4	/* completed 8 shifts */
#define CB2INT		8	/* CB2 active edge */
#define CB1INT		16	/* CB1 active edge */
#define TO2INT		32	/* time out T2 */
#define TO1INT		64	/* time out T1 */
#define ANYINT		128	/* any enabled interrupt (IFR)*/
#define RESFLAG		0	/* reset selected enable flags (IER)*/
#define SETFLAG 	128	/* set selected enable flags (IER)*/

#define CA2IBIT		0
#define	CA1IBIT		1
#define	SRIBIT		2
#define	CB2IBIT		3
#define	CB1IBIT		4
#define	TO2IBIT		5
#define	TO1IBIT		6
#define	ANYIBIT		7

/************************************************************************/
/*									*/
/*	Application dependent parameters 				*/
/*	Application: Audiostar						*/
/*									*/
/************************************************************************/

#define VIAPTR		((VIA *) VIAADDR)	/* pointer to VIA base */

#define DDIRA		0xc2	/* data direction A: 0b11000010 */
				/* PA1 output: strobe preamp */
				/* PA2 input: 0-detection sine wave */
				/* PA4,5 input: on-board DIP-switches
				/* PA6,7 output: plotter pen up/down */
				/* rest input: not used */
#define DDIRB		0xff	/* data direction B: 0b11111111 */
				/* PB0-7 output: plotter xmotor, ymotor */
#define PERIFIX		CA1INA+CA2INA+CB2OHIGH
				/* peripheral control register */
				/* CA1: internal trigger TR-INT */
				/* CA2: external trigger TR_EXT */
				/* CB2: only used as serial out */
#define AUXFIXS		PALATCHDIS+PBLATCHDIS+CINTT1+TINTT2+T1PB7DIS+SROUTPH2
				/* auxilliary control register */
				/* T1: sample timing */
				/* T2: front scan timing */

#define AUXFIXP		PALATCHDIS+PBLATCHDIS+TINTT1+TINTT2+T1PB7DIS+SROUTPH2
				/* auxilliary control register */
				/* T1: plotter timing */
				/* T2: front scan timing */

#define TRINTINT	CA1INT	/* CA1: internal trigger */
#define TREXTINT	CA2INT	/* CA2: external trigger */
#define FSCANINT	TO2INT	/* T2: front scan timing */
#define PLOTINT		TO1INT	/* T1: plotter timing */
#define SAMPINT		TO1INT	/* T1: sample timing */

#define TRINTIBIT	CA1IBIT
#define	TREXTIBIT	CA2IBIT
#define	FSCANIBIT	TO2IBIT
#define	PLOTIBIT	TO1IBIT
#define	SAMPIBIT	TO1IBIT

/* output strobe preamplifier */
#define AMPSTROBE	0
#define NAMPSTROBE	0x02	
