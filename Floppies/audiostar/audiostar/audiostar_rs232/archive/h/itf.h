/*
 * Computer interface
 */

#ifdef assinclude
#define	brace(s)	[s]
#else
#define	brace(s)	(s)
#endif

#define cntrl(x)	brace('x'-64)
#define XON      cntrl(Q)
#define XOFF     cntrl(S)

/* Interface state	*/
#define	ITFCLOSED	0
#define	ITFOPEN		1

/* Receive state	*/
#define	INIT		0
#define	WTP1SENT	1
#define	GETCMD		2
#define	GOTCMD		3
#define	GETP2		4
#define	WTDTSENT	5
#define	WTP2SENT	6
#define	GETDAT		7
#define	GOTDAT		8

/* Transmit state	*/
#define	RDY		0
#define	NOTRDY		1

/* Prompt characters	*/
#define	PROMPT1		'*'	/* primary prompt			*/
#define	PROMPT2		'?'	/* secondary prompt			*/

/* Numbers and sizes	*/
#define	MAXKEYS		4	/* max. #keys for simultaneous press	*/
#define	MAXCMDLEN	25	/* max. command line we will accept	*/
#ifdef ITFDEB
#define	RxBUFLEN	brace(512*3+160) /* in debug ascii is sent	*/
#else
#define	RxBUFLEN	512
#endif ITFDEB
