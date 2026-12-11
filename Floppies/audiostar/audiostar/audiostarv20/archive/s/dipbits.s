#include "assdef.h"
!************************************************************************
!*									*
!*	Rearranging of DIP-switch bits.					*
!*									*
!************************************************************************
	.define	_dipbsh
	.sect	.text
_dipbsh:
	movem.l	a0/a1/d0/d1/d2,-(sp)
	move.l	24(sp),a0	!pointer to DIP-byte
	move.b	(a0),d0		!local copy
	clr.b	(a0)		!clear DIP-byte
	move.l	#7,d1		!bit counter
	lea	bitpos,a1	!point to array of new bit positions for
				!BAER,CERA
	cmp.b	#BAER,28+3(sp)	!determine wether BAER,CERA or MLR,ECOCHG
	beq	bitl
	cmp.b	#CERA,28+3(sp)
	beq	bitl
	add.l	#8,a1		!point to array of new bit positions for
				!MLR,ECOCHG
bitl:	move.b	(a1)+,d2	!new bit position
	btst	d1,d0		!test original bit
	beq	endl		!if low, next bit
	bset	d2,(a0)		!set bit at new position
endl:	dbf	d1,bitl		!next bit if any left
	movem.l	(sp)+,a0/a1/d0/d1/d2
	rts

	.sect	.data
bitpos:	.data1	7,4,2,1,0,3,5,6	!new bit positions for bit 7 - bit 0
				!for modes BAER and CERA
	.data1	0,3,5,6,7,4,2,1	!for modes MLR and ECOCHG
