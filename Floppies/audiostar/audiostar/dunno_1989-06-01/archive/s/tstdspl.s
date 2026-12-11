#include "7220fix.s"
#include "7220var.s"
!************************************************************************!
!*									*!
!*	Display test pattern on crt					*!
!*									*!
!************************************************************************!

graoff	=	20
YOFFSET	=	4
	.sect	.pwrup
	.extern	_vline,_hline,_vidini,_wrset,tstfro,gtmkey
	.define	tstdspl

tstdspl:
	jsr	_vidini		!initialize GDC, clear screen
	jsr	_wrset		!GDC WDAT set mode
tstds2:	pea	al-YOFFSET-2	!top scan line - 1
	pea	-YOFFSET+1	!bottom scan line + 1
	sub.l	#4,sp		!reserve space on stack for 3rd parameter
	move.l	#xtab,a0	!point to list of x-positions to draw line on
	move.l	#5,d0		!2 vert.borderlines of 6 scan lines total
vbord:	move.w	(a0)+,d1	!loop to draw the vertical borderlines
	ext.l	d1
	move.l	d1,(sp)
	jsr	_vline
	dbf	d0,vbord
	add.l	#1,8(sp)	!top scan line
	sub.l	#1,4(sp)	!bottom scan line
	add.l	#4,(sp)		!start 4 positions from left border
vpatt:	jsr	_vline
	add.l	#4,(sp)		!each line 4 positions right of previous one
	cmp.l	#[aw-graoff]*4-4,(sp) !reached right border?
	blt	vpatt		!go write next line if not
	lea	12(sp),sp	!adjust stack
	pea	[aw-graoff]*4-2	!rightmost pixel column -1
	pea	-[graoff*4]+2	!leftmost pixel column + 2 (1st undisplayed)
	sub.l	#4,sp		!reserve space on stack for 3rd parameter
	move.l	#ytab,a0	!point to list of y-positions to draw line on
	move.l	#5,d0		!2 hor. borderlines of 6 pixel columns total
hbord:	move.w	(a0)+,d1	!loop to draw the horizontal borderlines
	ext.l	d1
	move.l	d1,(sp)
	jsr	_hline
	dbf	d0,hbord
	add.l	#1,8(sp)	!rightmost pixel column
	sub.l	#1,4(sp)	!leftmost pixel column
	add.l	#4,(sp)		!start 4 positions from bottom border
hpatt:	jsr	_hline
	add.l	#4,(sp)		!each line 4 positions up from previous one
	cmp.l	#al-YOFFSET-4,(sp) !reached top border?
	blt	hpatt		!go write next line if not
wtm2m4:	lea	12(sp),sp	!adjust stack
	jsr	gtmkey		!get bits of front group with M-keys
	btst	#1,d0		!if M2 and M4 pressed, go to switch test
	bne	tstds2		!else go on
	btst	#3,d0
	bne	tstds2
	jmp	tstfro

	.sect	.data
	.align	2
xtab:	.data2	[aw-graoff]*4-2	!3 lines making up right borderline
	.data2	[aw-graoff]*4-3
	.data2	[aw-graoff]*4-4
	.data2	-[graoff*4]+2	!3 lines making up left borderline
	.data2	-[graoff*4]+3
	.data2	-[graoff*4]+4

ytab:	.data2	al-YOFFSET-2	!3 lines making up top borderline
	.data2	al-YOFFSET-3
	.data2	al-YOFFSET-4
	.data2	-YOFFSET+1	!3 lines making up bottom borderline
	.data2	-YOFFSET+2
	.data2	-YOFFSET+3

	.align	2
	.sect	.text
