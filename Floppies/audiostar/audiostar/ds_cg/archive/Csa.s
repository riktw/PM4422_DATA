.define	.Csa4
.sect	.text
.Csa4:
	move.l	(a0)+,a1
	sub.l	(a0)+,d0
	blt	1f
	cmp.l	(a0)+,d0
	bgt	1f
	asl.l	#2,d0
	add.l	d0,a0
	move.l	(a0),d0
	bne	2f
1:
	move.l	a1,d0
	beq	3f
2:
	move.l	d0,a0
	jmp	(a0)
3:
	move.l	#20,-(sp)
	jmp	.fat
