#include "assdef.h"
!************************************************************************!
!*									*!
!*	Display front setting, push buttons and DIP-switches on crt	*!
!*									*!
!************************************************************************!

	.sect	.pwrup
	.extern	tstdspl,gtmkey,_vidini,_wrrep
	.define	tstfro

tstfro:	bsr	_vidini			!initialize GDC, clear screen
	bsr	_wrrep			!WDAT REPLACE mode
tstfr2:	move.w	#0xffff,LATCH2ADDR	!deactivate DIP-signals
	move.l	#0,d0			!front group
	move.l	#200,d3			!y-position of displayed bit string
grplp:	move.l	#0,d4			!x-position of displayed bit
	st	d1			!address front group
	bclr	d0,d1			!(or deselect front if group# > 7)
	move.b	d1,LATCH3ADDR+1
	move.w	LATCH3ADDR,d1		!get front bits of this group
	move.l	#15,d2			!bit position
bitlp:	move.l	#17,-(sp)		!character code of '1'
	move.l	d3,-(sp)		!y-position
	move.l	d4,-(sp)		!x-position
	btst	d2,d1			!bit active?
	bne	wchar
	sub.l	#1,8(sp)		!change char code to '0'
wchar:	jsr	_wchar
	lea	12(sp),sp		!remove params from stack
	add.l	#8,d4			!next x-position
	sub.l	#1,d2			!next bit position
	bge	bitlp
	sub.l	#16,d3			!next y-position
	add.l	#1,d0			!next front group
	cmp.l	#8,d0
	bcs	grplp
	cmp.l	#10,d0			!if 8 or 9: DIP-group
	bcs	tstdip
	jsr	gtmkey			!get switch group with M-keys in d0
	btst	#0,d0			!if M1,M3 pushed: go to display test
	bne	tstfr2			!else go on
	btst	#2,d0
	bne	tstfr2
	bra	tstdspl

tstdip:
	move.w	#0xbfff,LATCH2ADDR	!select 1st DIP-group
	cmp.l	#8,d0
	beq	grplp			!go display bit pattern
	move.w	#0x7fff,LATCH2ADDR	!select 2nd DIP-group
	bra	grplp			!go display bit pattern

	.align	2
	.sect	.text
