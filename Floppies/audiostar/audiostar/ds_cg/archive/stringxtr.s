.extern _main
.sect	.text
_main:
!Local -16 into d7
!Local -8 into d6
!Local -12 into d5
!Local -4 into d4
!Local -28 into a5
link	a6,#-28
movem.l	d7/d6/d5/d4/a5,-(sp)
.sect	.data
_20:
.data4	0x25780000
_21:
.data4	0x25780000
_22:
.data4	0x72000000
_24:
.data4	0x63686172
.data4	0x202A7374
.data4	0x72696E67
.data4	0x735B2564
.data4	0x5D3D0A7B
.data4	0xA000000
_27:
.data4	0x2F2A2025
.data4	0x33642030
.data4	0x78253033
.data4	0x78202A2F
.data4	0x0
_28:
.data4	0x9220000
_29:
.data4	0x9000000
_30:
.data4	0x5C256F00
_31:
.data4	0x25630000
_32:
.data4	0x22000000
_33:
.data4	0x2C000000
_34:
.data4	0xA000000
_35:
.data4	0x7D3B0A00
.sect	.text
move.l	12(a6),a0
pea	-20(a6)
pea	_20
move.l	8(a0),-(sp)
bsr	_sscanf
lea	12(sp),sp
move.l	12(a6),a0
pea	-24(a6)
pea	_21
move.l	12(a0),-(sp)
bsr	_sscanf
lea	12(sp),sp
move.l	-24(a6),d0
sub.l	-20(a6),d0
move.l	#4,d1
bsr	.dvi4
move.l	d0,d4
move.l	12(a6),a0
pea	_22
move.l	4(a0),-(sp)
bsr	_fopen
add.l	#8,sp
move.l	d0,a5
move.l	d4,-(sp)
pea	_24
bsr	_printf
add.l	#8,sp
move.l	#0,d6
I0015:
cmp.l	d4,d6
bge	I0014
move.l	d6,d0
asl.l	#2,d0
move.l	-20(a6),a0
add.l	d0,a0
clr.l	-(sp)
move.l	a0,-(sp)
move.l	a5,-(sp)
bsr	_fseek
lea	12(sp),sp
move.l	a5,-(sp)
bsr	_fgetc
add.l	#4,sp
move.l	#24,d1
asl.l	d1,d0
move.l	d0,d7
move.l	a5,-(sp)
bsr	_fgetc
add.l	#4,sp
move.l	#16,d1
asl.l	d1,d0
or.l	d0,d7
move.l	a5,-(sp)
bsr	_fgetc
add.l	#4,sp
asl.l	#8,d0
or.l	d0,d7
move.l	a5,-(sp)
bsr	_fgetc
add.l	#4,sp
or.l	d0,d7
clr.l	-(sp)
move.l	d7,-(sp)
move.l	a5,-(sp)
bsr	_fseek
lea	12(sp),sp
move.l	d6,-(sp)
move.l	d6,-(sp)
pea	_27
bsr	_printf
lea	12(sp),sp
pea	_28
bsr	_printf
add.l	#4,sp
I0016:
move.l	a5,-(sp)
bsr	_fgetc
add.l	#4,sp
move.l	d0,d5
tst.l	d5
beq	I0017
lea	__ctype_+1,a0
add.l	d5,a0
move.l	#0,d0
move.b	(a0),d0
and.l	#32,d0
tst.l	d0
bne	I0019
cmp.l	#127,d5
bls	I0018
I0019:
cmp.l	#9,d5
bne	I001A
pea	_29
bsr	_printf
add.l	#4,sp
bra	I0016
I001A:
move.l	d5,-(sp)
pea	_30
bsr	_printf
add.l	#8,sp
bra	I0016
I0018:
move.l	d5,-(sp)
pea	_31
bsr	_printf
add.l	#8,sp
bra	I0016
I0017:
pea	_32
bsr	_printf
add.l	#4,sp
move.l	d4,d0
sub.l	#1,d0
cmp.l	d0,d6
beq	I001D
pea	_33
bsr	_printf
add.l	#4,sp
I001D:
pea	_34
bsr	_printf
add.l	#4,sp
add.l	#1,d6
bra	I0015
I0014:
pea	_35
bsr	_printf
add.l	#4,sp
movem.l	(sp)+,d7/d6/d5/d4/a5
unlk	a6
rts
