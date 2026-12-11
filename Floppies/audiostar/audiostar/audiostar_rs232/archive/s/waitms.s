!************************************************************************/
!*									*/
!*	Wait x ms (inaccurate because interrupt time is not counted)	*/
!*									*/
!************************************************************************/
	.sect	.text
	.define	_waitms

MSDEL	=	416	!1ms delay count (8MHz clock)
_waitms:
	move.l	4(sp),d1	!# ms to wait
	beq	end
mslp:	move.l	#MSDEL,d0
dellp:	sub.l	#1,d0
	bne	dellp
	sub.l	#1,d1
	bne	mslp
end:	rts
