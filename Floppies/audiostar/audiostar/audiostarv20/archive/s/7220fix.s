!************************************************************************
!*									*
!*	Equates for NEC 7220 Graphics Display Controller		*
!*									*
!************************************************************************
!
!
!************************************************************************
!*									*
!*	GDC addressing							*
!*									*
!************************************************************************
!
!
! Addresses of interface registers (relative to GDC base address)
! (given standard connection of register select pins)
!
stareg	=	0	!status register
pfifo	=	0	!parameter into fifo
rfifo	=	1	!fifo read
cfifo	=	1	!command into fifo
!
!
! Bits in status register
!
datrdy	=	0	!data ready
fifofl	=	1	!fifo full
fifoem	=	2	!fifo empty
drwipr	=	3	!drawing in progress
dmaexe	=	4	!DMA execute
vsynca	=	5	!VSYNC active
hblnka	=	6	!horizontal blanking active
lpendt	=	7	!ligth pen detect
!
!
!************************************************************************
!*									*
!*	Command codes							*
!*									*
!************************************************************************
!
resetc	=	0	!reset
syncc	=	0x0e	!sync format specify
vsyncc	=	0x6e	!vertical sync mode
ccharc	=	0x4b	!cursor and character characteristics
startc	=	0x6b	!start display and end idle mode
bctrlc	=	0x0c	!display blanking control
zoomc	=	0x46	!zoom factors specify
cursc	=	0x49	!set cursor position
pramc	=	0x70	!parameter RAM load
pitchc	=	0x47	!pitch specification
wdatc	=	0x20	!write data into display memory
maskc	=	0x4a	!mask register load
figsc	=	0x4c	!figure drawing parameters specify
figdc	=	0x6c	!figure draw start
gchrdc	=	0x68	!graphics char draw and area filling start
rdatc	=	0xa0	!read data from display memory
curdc	=	0xe0	!cursor address read
lprdc	=	0xc0	!light pen address read
dmarc	=	0xa4	!DMA read request
dmawc	=	0x44	!DMA write request
!
!
!
!************************************************************************
!*									*
!*	General parameter bits in command codes				*
!*									*
!************************************************************************
!
dispen	=	0b00000001	!display enable in SYNC
mstmod	=	0b00000001	!master mode: generate and output vert.sync
slave	=	0
master	=	1
!
rplmod	=	0		!write mode	REPLACE
cmpmod	=	0b00000001	!		COMPLEMENT
resmod	=	0b00000010	!		RESET to zero
setmod	=	0b00000011	!		SET to 1
!
lohiwd	=	0		!word, low then high byte
lowd	=	0b00010000	!low byte of the word
hiwd	=	0b00011000	!high byte of the word
!
!
!
!************************************************************************
!*									*
!*	Parameters for FIGS command					*
!*									*
!************************************************************************
!
linfig	=	0b00001000	!figure to draw is:	line
chrfig	=	0b00010000	!			graphics char
arcfig	=	0b00100000	!			arc/circle
recfig	=	0b01000000	!			rectangle
slcfig	=	0b10010000	!			slanted graphics char
!
drwdwn	=	0		!drawing direction is:	down
drwdnr	=	1		!			down right
drwrig	=	2		!			right
drwupr	=	3		!			up right
drwup	=	4		!			up
drwupl	=	5		!			up left
drwlef	=	6		!			left
drwdnl	=	7		!			down left
!
gdflag	=	0b01000000	!graphics drawing flag (mixed mode)
!
csron	=	0b10000000	!cursor on
csrbli	=	0		!blinking cursor
csrsty	=	0b00100000	!steady cursor
csroff	=	0		!cursor off
!
!
! Initialize
!
off	=	0
on	=	0xff
!
mixmod	=	0		!mixed graphics and character mode
gramod	=	0b00000010	!graphics mode
chrmod	=	0b00100000	!character mode
!
mix	=	0
gra	=	1
chr	=	2
!
nointl	=	0		!noninterlaced framing
intlrp	=	0b00001000	!interlaced repeat field
intl	=	0b00001001	!interlaced framing
!
norefr	=	0		!no memory refresh
refrsh	=	0b00000100	!memory refresh
!
noflsh	=	0b00010000	!drawing only during retrace blanking
flash	=	0		!drawing during active display time and retr.
!
!
! Display partition parameters
!
wide	=	0b10000000	!wide display mode indication
!
charea	=	0		!character area indication (mixed mode)
grarea	=	0b01000000	!graphics area indication (mixed mode)
graph	=	0
char	=	1
