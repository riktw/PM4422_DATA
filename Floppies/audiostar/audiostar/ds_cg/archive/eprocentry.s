.extern _level
.sect	.data_2
_level:.space	4
.extern _procentry
.sect	.text
_procentry:
!Local -8 into d7
!Local -4 into d6
link	a6,#-16
movem.l	d7/d6,-(sp)
.sect	.data_3
_20:
.data4	0x252D2A63
.data4	0x456E7465
.data4	0x72696E67
.data4	0x2025730A
.data4	0x0
_21:
.data4	0x252D2A63
.data4	0x506F7373
.data4	0x2E206172
.data4	0x67756D65
.data4	0x6E742873
.data4	0x293A0900
_22:
.data4	0x30782578
.data4	0x20000000
_23:
.data4	0xA000000
.sect	.text
move.l	_level,d6
add.l	#1,_level
move.l	d6,d0
asl.l	#1,d0
move.l	8(a6),-(sp)
clr.l	-(sp)
move.l	d0,-(sp)
pea	_20
pea	__iob+32
bsr	_fprintf
lea	20(sp),sp
move.l	d6,d0
asl.l	#1,d0
clr.l	-(sp)
move.l	d0,-(sp)
pea	_21
pea	__iob+32
bsr	_fprintf
lea	16(sp),sp
move.l	#0,d7
I0015:
cmp.l	#5,d7
bge	I0014
move.l	#2,d0
add.l	d7,d0
asl.l	#2,d0
move.l	0(a6),a0
add.l	d0,a0
move.l	(a0),-(sp)
pea	_22
pea	__iob+32
bsr	_fprintf
lea	12(sp),sp
add.l	#1,d7
bra	I0015
I0014:
pea	_23
pea	__iob+32
bsr	_fprintf
add.l	#8,sp
movem.l	(sp)+,d7/d6
unlk	a6
rts
.extern _procexit
_procexit:
!Local -4 into d7
link	a6,#-8
move.l	d7,-(sp)
.sect	.data_3
_25:
.data4	0x252D2A63
.data4	0x4C656176
.data4	0x696E6720
.data4	0x25730A00
_26:
.data4	0x252D2A63
.data4	0x506F7373
.data4	0x2E207265
.data4	0x7475726E
.data4	0x2076616C
.data4	0x75653A09
.data4	0x30782578
.data4	0xA000000
_27:
.data4	0x252D2A63
.data4	0x52657475
.data4	0x726E696E
.data4	0x6720746F
.data4	0x3A203078
.data4	0x25780A00
.sect	.text
sub.l	#1,_level
move.l	_level,d7
move.l	d7,d0
asl.l	#1,d0
move.l	8(a6),-(sp)
clr.l	-(sp)
move.l	d0,-(sp)
pea	_25
pea	__iob+32
bsr	_fprintf
lea	20(sp),sp
move.l	d7,d0
asl.l	#1,d0
move.l	12(a6),-(sp)
clr.l	-(sp)
move.l	d0,-(sp)
pea	_26
pea	__iob+32
bsr	_fprintf
lea	20(sp),sp
move.l	0(a6),a0
move.l	d7,d0
asl.l	#1,d0
move.l	4(a0),-(sp)
clr.l	-(sp)
move.l	d0,-(sp)
pea	_27
pea	__iob+32
bsr	_fprintf
lea	20(sp),sp
move.l	(sp)+,d7
unlk	a6
rts
