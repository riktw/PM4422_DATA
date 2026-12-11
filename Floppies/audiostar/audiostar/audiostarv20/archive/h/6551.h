/************************************************************************/
/*									*/
/*	The 6551 ACIA is a 1-channel UART				*/
/*									*/
/************************************************************************/

#ifdef assinclude
#define	brace(s)	[s]
#undef assinclude
#else
#define	brace(s)	(s)
#endif

/*
 * register definitions
 */

/* read/write registers */
#define	ACIA_CMD	5
#define	ACIA_CTRL	7

/* read registers */
#define	ACIA_RDR	1
#define	ACIA_SR		3

/* write registers */
#define	ACIA_TDR	1
#define	ACIA_RES	3

/*
 * Bits and field definitions
 */

/* control register */
#define	BAUD		0x0f		/* baud rate field		*/
#define	BD_CLK16	0		/* baud rate is 16 * CLK	*/
#define	BD_50		1
#define	BD_75		2
#define	BD_110		3
#define	BD_134		4
#define	BD_150		5
#define	BD_300		6
#define	BD_600		7
#define	BD_1200		8
#define	BD_1800		9
#define	BD_2400		10
#define	BD_3600		11
#define	BD_4800		12
#define	BD_7200		13
#define	BD_9600		14
#define	BD_19K2		15

#define	RxCLKEXT	0		/* external receiver clock	*/
#define	RxCLKBRG	0x10		/* baud rate generator		*/

#define	NBITS		0x60		/* #bits/character		*/
#define	BIT8		0
#define	BIT7		0x20
#define	BIT6		0x40
#define	BIT5		0x60

#define	STOP1		0		/* # stop bits			*/
#define	STOP2		0x80

/* command register */
#define	RxTxENA		1		/* receiver/transmitter enable	*/
					/* (controls DTR signal too)	*/
#define	RxIDIS		2		/* receiver intr. disable	*/
#define	RxIENA		0		/* receiver intr. enable	*/

#define	TxINTR		0x0c		/* transmitter intr. control	*/
#define	TxIDIS_RTS	0		/* intr. disabled, ~RTS high	*/
#define	TxIENA		0x04		/* intr. enabled, ~RTS low	*/
#define	TxIDIS		0x08		/* intr. disabled, ~RTS low	*/
#define	TxIDIS_BRK	0x0c		/* intr. disabled, ~RTS low,	*/
					/* transmit break		*/

#define	NOECHO		0		/* receiver echo mode		*/
#define	ECHO		0x10

#define	PARITY		0xe0
#define	PARDIS		0
#define	ODDPAR		0x20
#define	EVENPAR		0x60
#define	MARKPAR		0xa0		/* mark parity bit transmitted,	*/
					/* parity check disabled	*/
#define	SPACEPAR	0xe0		/* space parity bit transmitted,*/
					/* parity check disabled	*/



/* status register */
#define	PARERR		0x01		/* parity error			*/
#define	PARERRBIT	0
#define	FRMERR		0x02		/* framing error		*/
#define	FRMERRBIT	1
#define	OVRERR		0x04		/* overrun error		*/
#define	OVRERRBIT	2
#define	RxDRF		0x08		/* receiver data register full	*/
#define	RxDRFBIT	3		/* (bit position)		*/
#define	TxDRE		0x10		/* transmitter data register	*/
#define	TxDREBIT	4		/* empty			*/
#define	RxDCD		0x20		/* data carrier detect		*/
#define	RxDCDBIT	5
#define	RxDSR		0x40		/* data set ready		*/
#define	RxDSRBIT	6
#define	IRQ		0x80		/* interrupt has occurred	*/
#define	IRQBIT		7

/************************************************************************/
/*									*/
/*	Application-dependent parameters				*/
/*	Application: Audiostar						*/
/*									*/
/************************************************************************/

#define	ACIAPTR		((char *)ACIAADDR)

#define	CTRLFIX	brace(RxCLKBRG|BIT8|STOP1)
#define	CMDFIX	brace(RxTxENA|NOECHO|PARDIS)
