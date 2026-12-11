!************************************************************************/
!*									*/
!*	Wait 30 ms (wait for long tone decay or relay switchover)	*/
!*									*/
!************************************************************************/
	.sect	.text
	.define	_wait30ms

DECAYDEL =	12500

_wait30ms:
	move.l	#DECAYDEL,d0
dellp:	sub.l	#1,d0
	bne	dellp
	rts
