.extern _csa4
.sect	.text
_csa4:
!Parameter 12 into d7
!Parameter 8 into a5
!Local -4 into a4
link	a6,#-4
movem.l	d7/a5/a4,-(sp)
move.l	12(a6), d7
move.l	8(a6), a5
.sect	.data_3
_19:
.data4	0x73776974
.data4	0x63682830
.data4	0x78257829
.data4	0xA000000
_20:
.data4	0x6E6F2063
.data4	0x61736520
.data4	0x666F7220
.data4	0x6172670A
.data4	0x0
_21:
.data4	0x63617365
.data4	0x20616464
.data4	0x72657373
.data4	0x203D3D20
.data4	0x300A0000
.sect	.text
move.l	d7,-(sp)
pea	_19
pea	__iob+32
bsr	_fprintf
lea	12(sp),sp
move.l	d7,d0
sub.l	4(a5),d0
move.l	d0,d7
tst.l	d7
blt	I0014
cmp.l	8(a5),d7
ble	I0013
I0014:
move.l	(a5),a4
tst.l	(a5)
bne	I0016
pea	_20
pea	__iob+32
bsr	_fprintf
add.l	#8,sp
bra	I0016
I0013:
move.l	d7,d0
asl.l	#2,d0
lea	12(a5),a0
add.l	d0,a0
move.l	(a0),a4
move.l	a4,d0
tst.l	d0
bne	I0016
pea	_21
pea	__iob+32
bsr	_fprintf
add.l	#8,sp
I0016:
move.l	a4,d0
movem.l	(sp)+,d7/a5/a4
unlk	a6
rts
