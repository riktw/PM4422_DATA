#include "assdef.h"
#include "itf.ah"
! Assembler version updtraces()
!
	.extern	_updtraces
	.sect	.text
_updtraces:
	link	a6,#-20
	movem.l	d1/d2/d3/d4/d5/d6/d7/a1/a2/a3/a4,-(sp)
	move.l	#_dispbuf,a2		!bufptr
	cmp.b	#INPUTDSPLAY,_dsplmode+3
	bne	lptset
	cmp.b	#II,_frochannel+3
	bne	lptset
	add.l	#1,a2
lptset:	move.l	a2,a3			!lbufptr
	move.l	_ptrincr,a4
	move.l	_areaconfig,d5
	lea	_ydivisions,a1
	clr.l	d6
	clr.l	d1
	move.b	0(a1,d5.l),d6		!ydivisions[areaconfig]
	lea	_screenheight,a1
	asl.l	#1,d5			!*2 for word indexing
	move.w	0(a1,d5.l),d1		!screenheight[areaconfig]
	move.w	d1,-12(a6)		!upper line to display
	sub.w	#1,-12(a6)
	move.w	#SCRH4TAR-1,d7		!upper line to clear
	cmp.l	#NOERROR,_errorstatus
	bne	dechgt
	cmp.l	#ITFOPEN,_itfstate
	bne	dotsdv
dechgt:	sub.w	#24,-12(a6)		!maxheight-=24
	sub.w	#24,d7

dotsdv:	divu	d6,d1			!d1.w=dotsdiv
	move.w	d1,-10(a6)
	asl.l	#1,d5			!areaconfig*4 for 4-byte indexing

	clr.l	d6
	lea	_areaoffset,a1
	add.l	d5,a1			!areaoffset[areaconfig]
yoffset:
	clr.w	-8(a6,d6.l)		!yoffset[x]
	move.b	(a1)+,-7(a6,d6.l)
	add.b	#2,d6
	cmp.b	#2*NTRACES,d6
	bne	yoffset

clrcol:	clr.l	d6			!x
clrcl1:	bsr	_wrres
	move.l	d7,-(sp)		!upper line to clear (dummy high word)
	clr.l	-(sp)			!lower line to clear
	move.l	d6,-(sp)		!x-position
	bsr	_vline
	lea	12(sp),sp

	clr.l	d1			!trace
	move.l	_ntraces,d4
	sub.l	#1,d4			!ntraces-1
	asl.l	#1,d4			!*2 for compare with d1 later on
wrtra:	clr.w	d2
	move.b	(a3)+,d2		!*(lbufptr++)
	mulu	-10(a6),d2		! * dotsdiv
	divu	#DOTS1TARDIV,d2
	add.w	-8(a6,d1.l),d2		! + yoffset[trace]
	cmp.w	-12(a6),d2		!ntramp>maxheight?
	bls	inta
	move.w	-12(a6),d2		!ntramp=maxheight

inta:	move.w	-20(a6,d1.l),d3		!intamp=otramp[trace]
	tst.l	d6			!x==0?
	bne	inta2
	move.w	d2,d3			!intamp=ntramp
inta2:	cmp.w	d3,d2			!ntramp>intamp?
	bls	inta3
	add.w	#1,d3
	bra	inta4
inta3:	bcc	inta4
	sub.w	#1,d3

inta4:	bsr	_wrset
	move.l	d2,-(sp)		!ntramp
	move.l	d3,-(sp)		!intamp
	move.l	d6,-(sp)		!x
	bsr	_vline
	lea	12(sp),sp

	cmp.w	d1,d4			!trace==ntraces-1?
	bne	otra
	cmp.l	_csrposition,d6		!x==csrposition?
	bne	otra
	bsr	_wrcmp
	bsr	_writecursor

otra:	move.w	d2,-20(a6,d1.l)		!otramp[trace]=ntramp
	add.l	#2,d1			!++trace (*2 for word indexing)
	cmp.w	d1,d4			!trace<=ntraces-1?
	bcc	wrtra

	add.l	a4,a2			!bufptr+=ptrincr
	move.l	a2,a3			!lbufptr=bufptr

	add.l	#1,d6			!++x
	cmp.w	#255,d6
	bls	clrcl1

	bsr	_xaxis
	movem.l	(sp)+,d1/d2/d3/d4/d5/d6/d7/a1/a2/a3/a4
	unlk	a6
	rts
