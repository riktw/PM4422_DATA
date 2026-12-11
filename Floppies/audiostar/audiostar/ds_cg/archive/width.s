.extern _main
.sect	.text
_main:
!Local -8 into d7
!Local -4 into d6
!Local -12 into d5
link	a6,#-12
movem.l	d7/d6/d5,-(sp)
move.l	12(a6),a0
move.l	4(a0),-(sp)
bsr	_atoi
add.l	#4,sp
move.l	d0,d5
I0013:
move.l	#1,d7
I0017:
cmp.l	d5,d7
bgt	I0016
pea	__iob
bsr	_fgetc
add.l	#4,sp
move.l	d0,d6
cmp.l	#-1,d6
bne	I0018
clr.l	-(sp)
bsr	_exit
add.l	#4,sp
I0018:
cmp.l	#10,d6
bne	I0019
move.l	#0,d7
I0019:
pea	__iob+16
move.l	d6,-(sp)
bsr	_fputc
add.l	#8,sp
add.l	#1,d7
bra	I0017
I0016:
pea	__iob+16
pea	10
bsr	_fputc
add.l	#8,sp
bra	I0013
