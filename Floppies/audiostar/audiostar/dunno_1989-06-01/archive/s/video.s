#include "7220fix.s"
#include "7220var.s"
#include "7220cmd.s"
	.sect	.data
	.align	2
chrmem:	
#include "austchar.s"
	.align	2
	.sect	.text
!
!************************************************************************
!*									*
!*	Video routines for NEC 7220 Graphics Display Controller		*
!*									*
!************************************************************************
!
	.sect	.text
!
!	External/publics
!
	.define	_vidini,_clrscr,_clrgscr,_vline,_hline,_wchar,_wtscrblank
	.define _wrset,_wrres,_wrcmp,_wrrep,_writeline,_writellm
!
!	Equates
!
rsavl	=	20			!length of save area on stack
graoff	=	20			!x-offset in phys. words of gr. area
YOFFSET =	4
!
!		Write mode
!
_wrset:
	movem.l	d0-d2/a0-a1,-(sp)	!save registers
	move.l	#wdatst,a0		!WDAT set mode
wr:	bsr	tvicmd
	movem.l	(sp)+,d0-d2/a0-a1	!restore registers
	rts
!
_wrres:
	movem.l	d0-d2/a0-a1,-(sp)	!save registers
	move.l	#wdatrs,a0		!WDAT reset mode
	bra	wr
!
_wrcmp:
	movem.l	d0-d2/a0-a1,-(sp)	!save registers
	move.l	#wdatcp,a0		!WDAT complement mode
	bra	wr
!
_wrrep:
	movem.l	d0-d2/a0-a1,-(sp)	!save registers
	move.l	#wdatrp,a0		!WDAT replace mode
	bra	wr
!
!
!		Clear screen
!
_clrscr:
	movem.l	d0-d2/a0-a1,-(sp)	!save registers
	clr.l	icomm			!clear indirect cmd and params for 7220
clrsc1:	move.l	#setcsr,a0		!set cursor
	bsr	tvicmd			!send command
	move.l	#clcolt,a0		!clear column
	bsr	mvicmd			!send commands
	add.b	#4,ipars		!next physical column#
	cmp.b	#aw,ipars		!last column?
	bcs	clrsc1			!clear next column if not
	movem.l	(sp)+,d0-d2/a0-a1	!restore registers
	rts
!
!
!
!		Clear screen graphic area
!
_clrgscr:
	movem.l	d0-d2/a0-a1,-(sp)	!save registers
	clr.l	icomm			!clear indirect cmd and params for 7220
	move.b	#graoff,ipars		!starting column#
	bra	clrsc1			!clear screen from column#
!
!
!
!		Draw vertical line
!
_vline:
	movem.l	d0-d2/a0-a1,-(sp)	!save registers
	move.w	rsavl+6(sp),d0		!x-coordinate
	move.w	rsavl+10(sp),d1		!y1-coordinate
	move.w	rsavl+14(sp),d2		!y2-coordinate
	cmp.w	d1,d2			!y1 <= y2 ?
	bpl	vlen			!branch if so
	exg	d1,d2			!else exchange y1,y2
vlen:	sub.w	d1,d2			!determine line length
	move.w	d2,-(sp)		!line length on stack
	bsr	ead			!compute eff. dot addr. of line origin
	move.l	#setcsr,a0		!set cursor
	move.l	#3,d2			!# indirect parameters
	move.l	#ipars,a1		!address of indirect parameters
	bsr	ivicmd
	move.w	(sp)+,d0		!line length
	move.b	#drwup+linfig,d1	!draw direction up
	bsr	drwhvl			!draw specified line
	movem.l	(sp)+,d0-d2/a0-a1	!restore registers
	rts
!
!
!
!		Draw horizontal line
!
_hline:
	movem.l	d0-d2/a0-a1,-(sp)	!save registers
	move.w	rsavl+6(sp),d1		!y-coordinate
	move.w	rsavl+10(sp),d0		!x1-coordinate
	move.w	rsavl+14(sp),d2		!x2-coordinate
	cmp.w	d0,d2			!x1 <= x2 ?
	bpl	hlen			!branch if so
	exg	d0,d2			!else exchange x1,x2
hlen:	sub.w	d0,d2			!determine line length
	move.w	d2,-(sp)		!line length on stack
	bsr	ead			!compute eff. dot addr. of line origin
	clr.w	d0
	move.b	ipars+2,d0
	lsr.b	#4,d0			!dot address in word
	add.w	(sp),d0			!add to length to determine # columns
	and.w	#0xfff0,d0		!for each log.column boundary crossing,
	mulu	#3,d0			! 3 invisible columns must be drawn
	add.w	d0,(sp)			!adjust line length for this
	move.l	#setcsr,a0		!set cursor
	bsr	tvicmd
	move.w	(sp)+,d0		!line length
	move.b	#drwrig+linfig,d1	!draw direction right
	bsr	drwhvl			!draw specified line
	movem.l	(sp)+,d0-d2/a0-a1	!restore registers
	rts
!
!
!
!		Draw line in specified direction
!
drwhvl:	move.l	#vidpar,a0		!address of parameter port
drwhv1:	btst	#fifoem,vidsta		!wait till GDC fifo empty
	beq	drwhv1			! then send all at once
	move.b	#figsc,vidcmd		!figure setup
	nop
	move.b	d1,(a0)			!direction
	nop
	move.b	d0,(a0)			!DC.L
	move.w	d0,d1
	lsr	#8,d0
	move.b	d0,(a0)			!DC.H
	neg.w	d1
	move.b	d1,(a0)			!D=-DC
	move.w	d1,d0
	lsr	#8,d1
	and.b	#0x3f,d1
	move.b	d1,(a0)
	asl.w	#1,d0
	move.b	d0,(a0)			!D2=-2*DC
	lsr	#8,d0
	move.b	d0,(a0)
	nop
	clr.b	(a0)			!D1=0
	nop
	clr.b	(a0)
	nop
	move.b	#figdc,vidcmd		!figure draw start
dhvend:	rts
!
!
!
!		Write logical character
!
_wchar:
	movem.l	d0-d2/a0-a1,-(sp)	!save registers
	move.w	rsavl+6(sp),d0		!x-coordinate
	move.w	rsavl+10(sp),d1		!y-coordinate
	bsr	ead			!compute effective dot address
	move.l	icomm,-(sp)		!save effective address
	clr.w	d1
	move.b	ipars+2,d1		!get dot address
	lsr.b	#4,d1			!unshift
	sub.b	#16,d1			!get # of columns left in this word
	neg.b	d1
	cmp.b	#8,d1			!16 - Dad <= 8 ?
	bls	wcscol			!if so, this is # colums to draw
	move.b	#8,d1			! else 8 columns to draw
wcscol:	clr.w	d0
	move.b	rsavl+19(sp),d0		!ASCII-code of character
	asl.w	#3,d0			!ASCII*8 for addressing character mem
	move.w	d0,-(sp)		!save modified index for next time
	sub.w	d1,(sp)
	bsr	wchar1			!draw partial character
	move.w	(sp)+,d0		!restore index for 2nd partial draw
	move.l	(sp)+,icomm		!restore effective address
	clr.b	ipars+2			!dot address 0 for 2nd draw
	add.b	#4,ipars		!partial draw at 4 words to the right
					! in order to make  char. complete
	bcc	wcscl2
	add.b	#1,ipars+1
wcscl2:	sub.b	#8,d1			!compute #columns still to draw
	beq	wchend			!branch if no more columns
	neg.b	d1			!make positive
	bsr	wchar1
wchend:	movem.l	(sp)+,d0-d2/a0-a1	!restore registers
	rts
!
!
!
!		Write physical character (or part of)
!
wchar1:				
	move.l	#setcsr,a0		!set cursor
	bsr	tvicmd
	move.l	#chrmem,a0
	and.w	#0x00ff,d1		!subtract #columns to draw from index
	sub.w	d1,d0
	lea	8(a0,d0.w),a1		!index in character memory
	move.l	#icomm,a0		!indirect command field
	move.b	#pramc+16,(a0)		!PRAM from byte 16 on
	sub.b	d1,(a0) 		!adjust PRAM address
	move.l	d1,d2			!# columns as # params
	bsr	ivicmd
	move.l	#ipars,a0		!point to indirect param field
	move.b	#chrfig+drwdwn,(a0)+
	move.b	d1,(a0)			!indirect params for FIGS in table
	sub.b	#1,(a0)
	move.l	#drawt,a0		!draw commands
	bra	mvicmd
!
!
!		Write line of characters at x,y
!
_writeline:
	move.l	a5,-(sp)	!we need a5
	move.l	16(sp), a5	!line pointer
	jsr	_wrrep
charlp:	move.l	a5,d0
	tst.l	d0		!pointer not set?
	beq	wrlexi		!go return if not set
	move.l	#0,d0		!get char of line
	move.b	(a5)+,d0
	beq	wrlexi		!go return if end of string
	sub.l	#32,d0		!ASCII to local code
	move.l	d0,-(sp)	!arguments for _wchar
	move.l	16(sp),-(sp)
	move.l	16(sp),-(sp)
	jsr	_wchar		!display char of line
	lea	12(sp),sp
	add.l	#8,8(sp)	!next screen position
	bra	charlp		!go display next char of line
wrlexi:	move.l	(sp)+,a5	!restore a5
	rts
!
!
!
!		Write line starting from left margin
_writellm:
	move.l	(sp),-(sp)	!move return addr.
	move.l	#-80,4(sp)	!add x-position to arguments already there
	bra	_writeline	!and let writeline do the job
!
!
!
!
!
!		Video initialization
!
_vidini:
	move.b	#resetc,vidcmd		!reset command without fifo test
	move.l	#incmdt,a0		!table of initialization commands
	bsr	mvicmd			!initialize 7220
	bra	_clrscr			!clear screen
!
!
_wtscrblank:
	btst	#vsynca,vidsta		!wait if not in screen blanking time
	beq	_wtscrblank
	rts
!
!		Compute effective dot address
!
ead:	sub.w	#al-1-YOFFSET,d1	!Yphys = #lines-1 - Ylog - YOFFSET
	neg.w	d1
	mulu	#aw,d1			!#physical columns/row
	move.b	d0,d2			!logical x-position
	and.b	#0x0f,d2		!isolate dot address
	lsl.b	#4,d2			!shift in proper position
	and.b	#0xf0,d0		!4 * int(col/16)
	asr.w	#2,d0
	add.w	#graoff,d0		!index for graphic area
	add.w	d1,d0			!word address
	move.l	#ipars,a1		!point to indirect parameter table
	move.b	d0,(a1)+		!P1:=word address, low byte
	lsr.w	#8,d0
	move.b	d0,(a1)+		!P2:=word address, high byte
	move.b	d2,(a1)+		!P3:=shifted dot address
	rts
!
!
!		Send video command from command table
!
tvicmd:	pea	3(a0)			!address of next cmd (if any) on stack
					! (correct for indirect params)
	move.l	#ipars,a1		!indirect parameters from partab
	clr.l	d2			!get # indirect parameters
	move.b	2(a0),d2
	cmp.b	#0xff,1(a0)		!indirect parameters?
	beq	cmdpar			!jump if indirect
	move.b	1(a0),d2		!get # direct parameters
	lea	2(a0,d2),a1		!correct address of next cmd
	move.l	a1,(sp)
	lea	2(a0),a1		!point a1 to 1st param entry in table
cmdpar:	bsr	ivicmd			!send command and parameters
	move.l	(sp)+,a0		!point a0 to next command in table
	rts				! (if any)
!
!
!
!		Send video command with indirect parameters
!
ivicmd:	btst	#fifofl,vidsta		!7220 fifo full?
	bne	ivicmd			!if full, wait
	move.b	(a0)+,vidcmd		!send command code
ivipar:	dbra	d2,ivipa1		!all parameters sent?
	rts				!return if all sent
ivipa1:	btst	#fifofl,vidsta		!7220 fifo full?
	bne	ivipa1			!if full, wait
	move.b	(a1)+,vidpar		!send parameter
	bra	ivipar			!look for next parameter
!
!
!
!		Send multiple video commands
!
mvicmd:	cmp.b	#0xff,(a0)		!end of command table?
	beq	mviret			!return if end
	bsr	tvicmd			!send command to 7220
	bra	mvicmd			!look for next command
mviret:	rts
!
!
!
	.sect	.bss
	.align	2
icomm:	.space	1			!indirect video command field
ipars:	.space	3			!indirect video parameter field
	.align	2
!
!
!
