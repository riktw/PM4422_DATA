.extern _csb4
.sect	.text
_csb4:
!Local -4 into d7
!Parameter 8 into a5
!Local -8 into a4
link	a6,#-8
movem.l	d7/a5/a4,-(sp)
move.l	8(a6), a5
.sect	.data_3
_19:
.data4	0x73776974
.data4	0x63682830
.data4	0x78257829
.data4	0xA000000
_20:
.data4	0x63617365
.data4	0x20616464
.data4	0x72657373
.data4	0x203D3D20
.data4	0x300A0000
_21:
.data4	0x6E6F2063
.data4	0x61736520
.data4	0x6D617463
.data4	0x680A0000
_22:
.data4	0x64656661
.data4	0x756C7420
.data4	0x61646472
.data4	0x65737320
.data4	0x3D3D2030
.data4	0xA000000
.sect	.text
move.l	12(a6),-(sp)
pea	_19
pea	__iob+32
bsr	_fprintf
lea	12(sp),sp
move.l	#0,d7
I0015:
cmp.l	4(a5),d7
bge	I0014
move.l	d7,d0
asl.l	#3,d0
lea	8(a5),a0
add.l	d0,a0
move.l	(a0),d0
cmp.l	12(a6),d0
bne	I0013
move.l	d7,d0
asl.l	#3,d0
lea	8(a5),a0
add.l	d0,a0
move.l	4(a0),a4
move.l	a4,d0
tst.l	d0
bne	I0017
pea	_20
pea	__iob+32
bsr	_fprintf
add.l	#8,sp
I0017:
move.l	a4,-(sp)
bra	I0011
I0013:
add.l	#1,d7
bra	I0015
I0014:
pea	_21
pea	__iob+32
bsr	_fprintf
add.l	#8,sp
move.l	(a5),a4
tst.l	(a5)
bne	I0018
pea	_22
pea	__iob+32
bsr	_fprintf
add.l	#8,sp
I0018:
move.l	a4,-(sp)
I0011:
move.l	(sp)+,d0
movem.l	(sp)+,d7/a5/a4
unlk	a6
rts
