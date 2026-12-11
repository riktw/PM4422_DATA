#include "assdef.h"
#include "ass6522.h"
#include "assplotter.h"
#include "austpchar.s"
/************************************************************************/
/*									*/
/*	Routines for ALPS plotter control				*/
/*									*/
/************************************************************************/
	.define	_pfchar,_prchar,_pline
	.define	_plinerd,_plineru,_plineld,_plinelu
	.define	_plinedd,_plinedu,_plineud,_plineuu
	.sect	.text

_pfchar:
	movem.l	a0/d0/d1/d2,-(sp)	!save registers
	move.l	20(sp),d0	!get modified ASCII code
	lea	chradd,a0	!point to character code address table
	asl.l	#1,d0		!ASCII-code *2 for word indexing
	add.l	d0,a0		!now pointing to offset in chrtab of begin
				!of codes for this character
	clr.l	d0
	move.w	(a0),d0		!get offset
	lea	chrtab,a0	!begin character code table
	add.l	d0,a0		!start address of plotter codes for char
charlp:	move.b	(a0)+,d0	!get code of char line
	clr.l	d1
	clr.l	d2
	move.b	d0,d1
	and.b	#0b00000111,d1	!length of line -1
	add.b	#1,d1
	mulu	#PCHARSIZ,d1	!character size
	move.b	d0,d2
	lsr.b	#3,d2		!shift out length
	and.b	#0b00000111,d2	!get direction code
	clr.l	-(sp)	!assume pen up/down: up
	btst	#6,d0		!must pen really be up?
	beq	dir
	move.b	#1,3(sp)	!pen down
dir:	move.l	d2,-(sp)	!direction
	move.l	d1,-(sp)	!line length
	bsr	_pline
	lea	12(sp),sp
	btst	#7,d0		!last line of character?
	beq	charlp		!if not, do next line
	movem.l	(sp)+,a0/d0/d1/d2	!save registers
	rts


_prchar:
	movem.l	a0/d0/d1/d2,-(sp)	!save registers
	move.l	20(sp),d0	!get modified ASCII code
	lea	chradd,a0	!point to character code address table
	asl.l	#1,d0		!ASCII-code *2 for word indexing
	add.l	d0,a0		!now pointing to offset in chrtab of begin
				!of codes for this character
	clr.l	d0
	move.w	(a0),d0		!get offset
	lea	chrtab,a0	!begin character code table
	add.l	d0,a0		!start address of plotter codes for char
slastc:	move.b	(a0)+,d0	!get code
	btst	#7,d0		!last code?
	beq	slastc		!branch if not last

rchrlp:	move.b	-(a0),d0	!get code of char line
	clr.l	d1
	clr.l	d2
	move.b	d0,d1
	and.b	#0b00000111,d1	!length of line -1
	add.b	#1,d1
	mulu	#PCHARSIZ,d1	!character size
	move.b	d0,d2
	lsr.b	#3,d2		!shift out length
	not.b	d2		!invert direction code for reverse plotting
	and.b	#0b00000111,d2	!get direction code
	clr.l	-(sp)		!assume pen up/down: up
	btst	#6,d0		!must pen really be up?
	beq	rdir
	move.b	#1,3(sp)	!pen down
rdir:	move.l	d2,-(sp)	!direction
	move.l	d1,-(sp)	!line length
	bsr	_pline
	lea	12(sp),sp
	btst	#7,-1(a0)	!next line last line of preceding character?
	beq	rchrlp		!if not, do next line
	movem.l	(sp)+,a0/d0/d1/d2	!save registers
	rts



_plineru:			!move to the right with pen up
	pea	PENUP
pliner:	pea	DRIGHT
pline:	move.l	12(sp),-(sp)
	bsr	_pline
	lea	12(sp),sp
	rts

_plinerd:			!move to the right with pen down
	pea	PENDOWN
	bra	pliner

_plinelu:			!move to the left with pen up
	pea	PENUP
plinel:	pea	DLEFT
	bra	pline

_plineld:			!move to the left with pen down
	pea	PENDOWN
	bra	plinel

_plineuu:			!move up with pen up
	pea	PENUP
plineu:	pea	DUP
	bra	pline

_plineud:			!move up with pen down
	pea	PENDOWN
	bra	plineu

_plinedu:			!move down with pen up
	pea	PENUP
plined:	pea	DDOWN
	bra	pline

_plinedd:			!move down with pen down
	pea	PENDOWN
	bra	plined



_pline:	movem.l	a0/a1/a2/a3/d0/d1,-(sp)
	move.l	#VIAADDR,a3
	tst.l	28(sp)
	beq	plexit		!if line length 0, exit
	move.l	36(sp),d0	!pen up/down
	cmp.b	_curpen,d0
	beq	llen		!branch if current pen up/down correct
	tst.l	d0
	bne	pendwn
	move.b	#0b10000000|NAMPSTROBE,OUTNHREGA(a3)	!get pen up
	bra	inidel
pendwn:	move.b	#0b01000000|NAMPSTROBE,OUTNHREGA(a3)	!get pen down
inidel:	move.b	#PENUDL,T1LLATCH(a3)
	move.b	#PENUDH,T1HCOUNT(a3)
	nop				!delay for 6522
wtpen:	btst	#PLOTIBIT,IFLAGREG(a3)	!wait for pen to change
	beq	wtpen
	move.b	#0b11000000|NAMPSTROBE,OUTNHREGA(a3)
	move.b	d0,_curpen			!update current pen up/down
llen:	move.l	28(sp),d0	!line length
	move.l	32(sp),d1	!direction
	lea	xoftab,a0	!point to x_offset table
	add.l	d1,a0		!index with direction code
	lea	yoftab,a2	!point to y-offset table
	add.l	d1,a2		!index with direction code
	clr.l	d1
	sub.l	#1,d0		!length -1, used as loop count
linelp:	move.b	(a0),d1		!get x-offset in phase table from current phase
	add.b	_cphasexof,d1	!add current offset to get new offset
	and.b	#0b000011,d1	!modulo # columns in table (= # phases)
	move.b	d1,_cphasexof
	lea	mphase,a1	!point to phase table
	add.l	d1,a1		!add x-offset
	move.b	(a2),d1		!get y-offset in phase table from current phase
	add.b	_cphaseyof,d1	!add current offset to get new offset
	and.b	#0b000011,d1	!modulo # rows in table (= # phases)
	move.b	d1,_cphaseyof
	asl.l	#2,d1		!*4 for row indexing
	add.l	d1,a1		!a1 now pointing to new phase byte
	move.b	(a1),OUTREGB(a3)	!activate new phase
	move.b	#PLOTDELL,T1LLATCH(a3)
	move.b	#PLOTDELH,T1HCOUNT(a3)	!reset intr. flag, start timer
	nop
wtstep:	btst	#PLOTIBIT,IFLAGREG(a3)	!wait for step to be done
	beq	wtstep
	dbf	d0,linelp	!if line not complete, do next step
	move.l	28(sp),d0	!line length

				!determine how this direction changes pen-x/y
	lea	xincr,a0	!point to direction/x_step table
	add.l	32(sp),a0	!index with direction
	clr.l	d1		!get x-change/step
	move.b	(a0),d1
	ext.w	d1
	muls	d0,d1		!multiply by #steps
	add.l	d1,_plotypos	!new position (as C-level sees it, X-direction
				! for plotter is Y-direction in plot
				! coordinates and vice versa).
	lea	yincr,a0	!same procedure for plotter y-direction
	add.l	32(sp),a0
	clr.l	d1
	move.b	(a0),d1
	ext.w	d1
	muls	d0,d1
	add.l	d1,_plotxpos
plexit:	movem.l	(sp)+,a0/a1/a2/a3/d0/d1
	rts


	.sect	.data
xoftab:	.data1	3,0,1,3,1,3,0,1	!translation of direction bits in character
yoftab:	.data1	3,3,3,0,0,1,1,1	!codes to row/column address increments for
				!the phase table

xincr:	.data1	-1,0,1,-1,1,-1,0,1 !translation of direction code to incre-
yincr:	.data1	1,1,1,0,0,-1,-1,-1 ! ments of x/y-coordinates in plot.


XA	=	0b11101111	!codes for the stepper motor coils
XB	=	0b11011111
XC	=	0b10111111
XD	=	0b01111111

YA	=	0b11111110
YB	=	0b11111101
YC	=	0b11111011
YD	=	0b11110111

XAD	=	XA&XD		!legal combinations of coil activations
XBD	=	XB&XD
XBC	=	XB&XC
XAC	=	XA&XC

YAD	=	YA&YD
YBD	=	YB&YD
YBC	=	YB&YC
YAC	=	YA&YC


mphase:			!this is a square matrix with X-phase signal changing
	.data1	YAD&XAD	!in consecutive elements of a row and Y-phase signals
	.data1	YAD&XBD	!changing in consecutive elements in a column.
	.data1	YAD&XBC	!Incrementing row/column address gives new phase
	.data1	YAD&XAC	!signals for travel in +X/+Y direction of the plotter

	.data1	YBD&XAD
	.data1	YBD&XBD
	.data1	YBD&XBC
	.data1	YBD&XAC

	.data1	YBC&XAD
	.data1	YBC&XBD
	.data1	YBC&XBC
	.data1	YBC&XAC

	.data1	YAC&XAD
	.data1	YAC&XBD
	.data1	YAC&XBC
	.data1	YAC&XAC

	.align	2
	.sect	.bss
