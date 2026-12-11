	.define	_illins
	.sect	.text
_illins:
	tst.b	-128(sp)
	link	a6,#0
	move.l	#18,-(sp)
	bsr	.fat
