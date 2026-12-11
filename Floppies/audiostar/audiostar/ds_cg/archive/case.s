	.define	.csa4,.csb4

	.sect	.text

.csa4:
! <: a0 (descriptor)
! <: d0 (index)
! remove(d1,a1)
! erase(d0,a0)
! >: -
! actual work done by C-function that provides diagnostics
	move.l	d0,-(sp)
	move.l	a0,-(sp)
	bsr	_csa4
	add.l	#8,sp
	tst.l	d0
	beq	3f
2:
	move.l	d0,a0
	jmp	(a0)
3:
	move.l	#20,-(sp)	! ECASE
	bra	.fat

.csb4:
! <: a0 (descriptor)
! <: d0 (index)
! remove(d1,a1)
! erase(d0,a0)
! >: -
! actual work done by C-function that provides diagnostics
	move.l	d0,-(sp)
	move.l	a0,-(sp)
	bsr	_csb4
	add.l	#8,sp
	tst.l	d0
	beq	1f

	move.l	d0,a0
	jmp	(a0)

1:	move.l	#20,-(sp)	! ECASE
	bra	.fat
