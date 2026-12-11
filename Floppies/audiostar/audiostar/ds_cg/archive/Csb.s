.define	.Csb4
.sect	.text
.Csb4:
	move.l	(a0)+,a1 !addr of default code
	move.l	(a0)+,d1 !#cases
	beq	2f !branch if no cases
1:
	cmp.l	(a0)+,d0 !this case?
	beq	3f !branch if so
	tst.l	(a0)+ !skip jump addr for case
	sub.l	#1,d1 !1 case less
	bhi	1b !branch if still untried cases
2:
	move.l	a1,d1 !default specified?
	bne	4f !if so, go do default action
	move.l	#20,-(sp) !else fatal error
	jmp	.fat
3:
	move.l	(a0),a1 !jump addr for case
4:
	jmp	(a1) !do case or default action
