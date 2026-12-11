/************************************************************************/
/*									*/
/*	Description of 6840 triple timer				*/
/*									*/
/************************************************************************/
#ifndef assinclude	/* no typedefs in assembler include */
typedef struct	/* write registers */
{
  char dumreg0,wrcreg13,dumreg1,wrcreg2,dumreg2,wrmsbuf,dumreg3,wrtim1,
       dumreg4,dumreg5,dumreg6,wrtim2,dumreg7,dumreg8,dumreg9,wrtim3;
} WTIMREGS;

typedef struct /* read registers */
{
  char dumreg0,dumreg1,dumreg2,stareg,dumreg3,rdtim1,dumreg3,rdlsbuf,
       dumreg4,rdtim2,dumreg5,dumreg6,dumreg7,rdtim3;
} RTIMREGS;

typedef union
{
  WTIMREGS w;
  RTIMREGS r;
} TIMER;

#else			/* register definition for assembler modules */

#define	WRCREG13	1
#define	WRCREG2		3
#define	WRMSBUF		5
#define	WRTIM1		7
#define	WRTIM2		11
#define	WRTIM3		15
#define	STAREG		3
#define	RDTIM1		5
#define	RDLSBUF		7
#define	RDTIM2		9
#define	RDTIM3		13

#endif

/************************************************************************/
/*									*/
/*	Bits specific for particular control registers			*/
/*									*/
/************************************************************************/

/* register 1 */
#define TMOPER		0	/* all timers allowed to operate */
#define TMPRES		1	/* all timers held in preset state */

/* register 2 */
#define SELCR3		0	/* select register 3 for next write */
#define SELCR1		1	/* select register 1 for next write */

/* register 3 */
#define T3CLKNP		0	/* clock of timer 3 not prescaled */
#define T3CLKP8		1	/* clock of timer3 prescaled by 8 */

/************************************************************************/
/*									*/
/*	Bits same for all control registers				*/
/*									*/
/************************************************************************/

#define TEXTCLK		0	/* external clock */
#define	TENACLK		0x02	/* Enable-clock */

#define	T16BIT		0	/* 16-bit counting mode */
#define	TD8BIT		0x04	/* dual 8-bit counting mode */


/* continuous and single shot */
#define TCONTIN		0	/* continuous */
#define TSSHOT		0x20	/* single shot */

#define TINIGWR		0	/* init on G+W+R */
#define TINIGR		0x10	/* init on G+R */

/* frequency comparison */
#define TFREQCNT	0x08	/* frequency comparison */
#define	IDWNLTTO	0	/* intr. if gate down time less than */
				/* counter time-out */
#define IDWNGTTO	0x20	/* intr. if gate down time greater than */
				/* counter time-out */

/* pulse width comparison */
#define TPULSW		(0x08+0x10)	/* pulse width comparison */
#define IPERLTTO	0
#define IPERGTTO	0x20

#define TINTRDI		0	/* timer interrupt disabled */
#define TINTREN		0x40	/* timer interrupt enabled */

#define TOUTDI		0	/* timer counter output disabled */
#define TOUTEN		0x80	/* timer counter output enabled */

/************************************************************************/
/*									*/
/*	Application dependent parameters 				*/
/*	Application: Audiostar						*/
/*									*/
/************************************************************************/

#define TIMPTR		((TIMER *) PTMADDR)	/* pointer to timer */

/* parts of timer parameters that are fixed for Audiostar */
#define WCR1FIX		(TENACLK+T16BIT+TSSHOT+TINIGR+TINTRDI)
#define WCR2FIX		(TENACLK+T16BIT+TSSHOT+TINIGR+TINTRDI)
#define	WCR3FIX		(TENACLK+T16BIT+TCONTIN+TINIGWR+TINTRDI+TOUTEN+T3CLKP8)
