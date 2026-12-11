#include "assdef.h"
/************************************************************************/
/*									*/
/*	Fast copy of input store to intermediate or display buffer	*/
/*									*/
/************************************************************************/
	.define	_icopy
	.sect	.text
_icopy:	movem.l	a0/a1/d0,-(sp)
	move.l	16(sp),a0	!address of input store to copy from
	move.l	20(sp),a1	!address of buffer to copy to
	move.l	#2*SMPSWP/4-1,d0	!# of 4-byte chunks -1 to move
copyl:	move.l	(a0)+,(a1)+	!move them
	dbf	d0,copyl
	movem.l	(sp)+,a0/a1/d0
	rts
