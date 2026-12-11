#include "assdef.h"
!************************************************************************/
!*									*/
!*	Power-up tests (without using RAM)				*/
!*									*/
!************************************************************************/
	.sect	.pwrup
	.extern	tstfro,tstdspl	!routines to test front and display
	.define	gtmkey		!get front group with M-keys
	
pwrup:

LEDS=~[ALTAVLED|DIRAVLED|RUNLED|STORE2LED|STORE4LED|ERALED|OVRLD2LED|OVRLD1LED|STORE1LED|STORE3LED|PRINTLED|ANALLED]
ledtst:	move.w	#LEDS,LATCH2ADDR
	move.l	#LEDDELAY,d0
ledlp:	sub.l	#1,d0
	bne	ledlp

!
! ROM is tested by adding ROM-contents in 4-byte units. The sum of all
! units but the last one must be equal to the checksum in the last 4
! bytes of ROM.
!
romtst:	move.l	#0,d0			!initialize sum
	move.l	#ROMBEGIN,a0		!address
	move.l	#[ROMLENGTH-4]/4-1,d1	!# 4-byte units to add
romtlp:	add.l	(a0)+,d0		!add
	dbf	d1,romtlp
	cmp.l	chksum,d0		!compare with checksum
	beq	romok			!if not equal wait for M1,M2

wtm1m2:	move.b	#0b11011111,LATCH3ADDR+1 !select front group with M-keys
	move.w	LATCH3ADDR,d1	!get front bits of this group
	btst	#0,d1		!if M1 and M2 pressed, go on
	bne	wtm1m2
	btst	#1,d1
	bne	wtm1m2

romok:	move.w	#~[ERALED|STORE1LED|STORE2LED|STORE3LED|STORE4LED],LATCH2ADDR
ramtst:
	move.l	#ROMBEGIN,a0	!copy part of ROM to RAM
	move.l	#RAMBEGIN,a1
	move.l	#RAMLENGTH/4-1,d0
ramwlp:	move.l	(a0)+,(a1)+
	dbf	d0,ramwlp
	move.l	#ROMBEGIN,a0
	move.l	#RAMBEGIN,a1
	move.l	#RAMLENGTH/4-1,d0
ramrlp:	cmp.l	(a0)+,(a1)+	!compare RAM-copy with original
	bne	ramerr
	dbf	d0,ramrlp
ramok:	move.w	#~LEDS,LATCH2ADDR	!all LEDs out to indicate RAM ok
	bra	diatst
	
ramerr:	
wtm3m4:	move.b	#0b11011111,LATCH3ADDR+1 !select front group with M-keys
	move.w	LATCH3ADDR,d1	!get front bits of this group
	btst	#2,d1		!if M3 and M4 pressed, go on
	bne	wtm3m4
	btst	#3,d1
	bne	wtm3m4

diatst:	move.w	#0xffff,LATCH3ADDR !deselect front
	move.w	#0xbfff,LATCH2ADDR !select DIP-switch group 1
	move.w	LATCH3ADDR,d0	!get DIP-word
	beq	tstfro		!if all DIP's active (illegal): switch test
	move.w	#0x7fff,LATCH2ADDR !select DIP-switch group 2
	move.w	LATCH3ADDR,d0	!get DIP-word
	beq	tstfro		!if all DIP's active (illegal): switch test
	bsr	gtmkey		!get state of M-keys
	btst	#0,d0		!M1 pressed?
	bne	TEXTBEGIN	!operational mode if not
	btst	#2,d0		!M3 pressed?
	bne	TEXTBEGIN	!operational mode if not
	bra	tstdspl		!display test

gtmkey:	move.w	#0xffff,LATCH2ADDR	!deselect DIP-switches
	move.b	#0b11011111,LATCH3ADDR+1 !select front group with M-keys
	move.w	LATCH3ADDR,d0		!get front bits of this group
	rts
