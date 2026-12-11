.extern _main
.sect	.text
_main:
!Local -24 into d7
!Local -16 into d6
!Local -20 into d5
!Local -12 into d4
!Local -8 into a5
!Local -4 into a4
link	a6,#-184
movem.l	d7/d6/d5/d4/a5/a4,-(sp)
.sect	.data
_19:
.data4	0x55736167
.data4	0x653A2063
.data4	0x686B6368
.data4	0x6B73756D
.data4	0x206E616D
.data4	0x650A0000
_23:
.data4	0x2E6D656D
.data4	0x2E680000
_24:
.data4	0x2E6D656D
.data4	0x2E6C0000
_25:
.data4	0x72000000
_26:
.data4	0x63686B63
.data4	0x686B7375
.data4	0x6D3A2063
.data4	0x616E6E6F
.data4	0x74207265
.data4	0x61642025
.data4	0x730A0000
_27:
.data4	0x72000000
_28:
.data4	0x63686B63
.data4	0x686B7375
.data4	0x6D3A2063
.data4	0x616E6E6F
.data4	0x74207265
.data4	0x61642025
.data4	0x730A0000
_31:
.data4	0x43616C63
.data4	0x756C6174
.data4	0x65642063
.data4	0x6865636B
.data4	0x73756D20
.data4	0x69732030
.data4	0x78253038
.data4	0x782C2073
.data4	0x746F7265
.data4	0x64206368
.data4	0x65636B73
.data4	0x756D2069
.data4	0x73203078
.data4	0x25303878
.data4	0xA000000
_33:
.data4	0x43686563
.data4	0x6B73756D
.data4	0x20636F72
.data4	0x72656374
.data4	0xA000000
_34:
.data4	0x43686563
.data4	0x6B73756D
.data4	0x20696E63
.data4	0x6F727265
.data4	0x63742121
.data4	0xA000000
.sect	.text
cmp.l	#2,8(a6)
beq	I0013
pea	_19
pea	__iob+32
bsr	_fprintf
add.l	#8,sp
pea	1
bsr	_exit
add.l	#4,sp
I0013:
move.l	12(a6),a0
move.l	4(a0),-(sp)
pea	-104(a6)
bsr	_strcpy
add.l	#8,sp
move.l	12(a6),a0
move.l	4(a0),-(sp)
pea	-184(a6)
bsr	_strcpy
add.l	#8,sp
pea	_23
pea	-104(a6)
bsr	_strcat
add.l	#8,sp
pea	_24
pea	-184(a6)
bsr	_strcat
add.l	#8,sp
pea	_25
pea	-104(a6)
bsr	_fopen
add.l	#8,sp
move.l	d0,a4
move.l	a4,d0
tst.l	d0
bne	I0014
pea	-104(a6)
pea	_26
pea	__iob+32
bsr	_fprintf
lea	12(sp),sp
pea	1
bsr	_exit
add.l	#4,sp
I0014:
pea	_27
pea	-184(a6)
bsr	_fopen
add.l	#8,sp
move.l	d0,a5
move.l	a5,d0
tst.l	d0
bne	I0015
pea	-184(a6)
pea	_28
pea	__iob+32
bsr	_fprintf
lea	12(sp),sp
pea	1
bsr	_exit
add.l	#4,sp
I0015:
move.l	#0,d5
move.l	#0,d4
I0018:
cmp.l	#8191,d4
bge	I0017
move.l	a4,-(sp)
bsr	_fgetc
add.l	#4,sp
move.l	d0,d6
move.l	d6,d0
asl.l	#8,d0
move.l	d0,-(sp)
move.l	a5,-(sp)
bsr	_fgetc
add.l	#4,sp
move.l	(sp)+,d1
or.l	d0,d1
move.l	d1,d6
move.l	d6,d0
asl.l	#8,d0
move.l	d0,-(sp)
move.l	a4,-(sp)
bsr	_fgetc
add.l	#4,sp
move.l	(sp)+,d1
or.l	d0,d1
move.l	d1,d6
move.l	d6,d0
asl.l	#8,d0
move.l	d0,-(sp)
move.l	a5,-(sp)
bsr	_fgetc
add.l	#4,sp
move.l	(sp)+,d1
or.l	d0,d1
move.l	d1,d6
add.l	d6,d5
add.l	#1,d4
bra	I0018
I0017:
move.l	a4,-(sp)
bsr	_fgetc
add.l	#4,sp
move.l	d0,d7
move.l	d7,d0
asl.l	#8,d0
move.l	d0,-(sp)
move.l	a5,-(sp)
bsr	_fgetc
add.l	#4,sp
move.l	(sp)+,d1
or.l	d0,d1
move.l	d1,d7
move.l	d7,d0
asl.l	#8,d0
move.l	d0,-(sp)
move.l	a4,-(sp)
bsr	_fgetc
add.l	#4,sp
move.l	(sp)+,d1
or.l	d0,d1
move.l	d1,d7
move.l	d7,d0
asl.l	#8,d0
move.l	d0,-(sp)
move.l	a5,-(sp)
bsr	_fgetc
add.l	#4,sp
move.l	(sp)+,d1
or.l	d0,d1
move.l	d1,d7
move.l	d7,-(sp)
move.l	d5,-(sp)
pea	_31
bsr	_printf
lea	12(sp),sp
cmp.l	d7,d5
bne	I0019
pea	_33
bsr	_puts
add.l	#4,sp
bra	I0012
I0019:
pea	_34
bsr	_puts
add.l	#4,sp
I0012:
movem.l	(sp)+,d7/d6/d5/d4/a5/a4
unlk	a6
rts
