.extern _nemmatch
.sect	.data_2
_nemmatch:.space	4
.extern _matchem
_matchem:.space	52
.extern _main
.sect	.text
_main:
!Local -24 into d7
!Local -12 into d6
!Local -20 into d5
!Local -4 into d4
!Local -8 into d3
!Local -36 into a5
!Local -32 into a4
link	a6,#-36
movem.l	d7/d6/d5/d4/d3/a5/a4,-(sp)
.sect	.data_3
_127:
.data4	0x48617368
.data4	0x2076616C
.data4	0x75653A20
.data4	0x25640A00
_128:
.data4	0x72756C69
.data4	0x6478703A
.data4	0x20257800
_129:
.data4	0x96E7275
.data4	0x6C65733A
.data4	0x2025640A
.data4	0x0
_130:
.data4	0x656D3A00
_131:
.data4	0x9097275
.data4	0x6C653A20
.data4	0x25640972
.data4	0x756C6569
.data4	0x64783A20
.data4	0x30782578
.data4	0xA000000
_133:
.data4	0xA000000
_134:
.data4	0xA0A0000
.sect	.text
move.l	#0,d6
I0015:
cmp.l	#255,d6
bgt	I0012
move.l	d6,-(sp)
pea	_127
bsr	_printf
add.l	#8,sp
move.l	#0,d4
I0018:
cmp.l	#3,d4
bge	I0017
move.l	d6,d0
asl.l	#2,d0
lea	_e7bd4,a0
add.l	d0,a0
move.l	(a0),d3
I0019:
tst.l	d3
beq	I0016
lea	_e696c,a0
move.l	d3,a4
add.l	a0,a4
move.l	d4,d0
add.l	#1,d0
move.l	d0,-(sp)
pea	3(a4)
bsr	_match
add.l	#8,sp
move.l	d0,a5
move.l	a5,d0
tst.l	d0
beq	I001B
move.l	a5,-(sp)
pea	_128
bsr	_printf
add.l	#8,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,-16(a6)
move.l	-16(a6),-(sp)
pea	_129
bsr	_printf
add.l	#8,sp
move.l	#0,d5
I001E:
cmp.l	-16(a6),d5
bge	I001B
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d7
cmp.l	#128,d7
blt	I001F
move.l	d7,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d7
I001F:
pea	_130
bsr	_printf
add.l	#4,sp
clr.l	-28(a6)
I00112:
move.l	-28(a6),d0
cmp.l	_nemmatch,d0
bge	I00111
move.l	#5,d1
move.l	-28(a6),d0
bsr	.mli4
lea	_matchem,a0
add.l	d0,a0
move.l	a0,-(sp)
bsr	_printf
add.l	#4,sp
add.l	#1,-28(a6)
bra	I00112
I00111:
move.l	d7,-(sp)
move.l	d5,-(sp)
pea	_131
bsr	_printf
lea	12(sp),sp
lea	_e24e4,a0
add.l	d7,a0
move.l	a0,-(sp)
bsr	_itprtrule
add.l	#4,sp
pea	_133
bsr	_printf
add.l	#4,sp
add.l	#1,d5
bra	I001E
I001B:
lea	1(a4),a0
lea	2(a4),a1
move.l	#0,d0
move.b	(a1),d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a0),d1
or.l	d0,d1
move.l	d1,d3
bra	I0019
I0016:
add.l	#1,d4
bra	I0018
I0017:
pea	_134
bsr	_printf
add.l	#4,sp
add.l	#1,d6
bra	I0015
I0012:
movem.l	(sp)+,d7/d6/d5/d4/d3/a5/a4
unlk	a6
rts
.extern _match
_match:
!Local -4 into d7
!Local -8 into d6
!Parameter 8 into a5
link	a6,#-48
movem.l	d7/d6/a5,-(sp)
move.l	8(a6), a5
.sect	.data_3
_135:
.data4	0x496E7370
.data4	0x65637420
.data4	0x6E6F6465
.data4	0x5B25645D
.data4	0xA000000
_137:
.data4	0x2025332E
.data4	0x33730000
.sect	.text
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d6
cmp.l	#128,d6
blt	I0023
move.l	d6,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d6
I0023:
cmp.l	#3,12(a6)
bne	I0024
cmp.l	#3,d6
bge	I0026
clr.l	-(sp)
bra	I0021
I0024:
cmp.l	12(a6),d6
beq	I0026
clr.l	-(sp)
bra	I0021
I0026:
move.l	#0,d7
I002A:
cmp.l	d7,d6
ble	I0029
move.l	d7,d0
asl.l	#2,d0
lea	-48(a6,d0.l),a0
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,(a0)
add.l	#1,d7
bra	I002A
I0029:
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d7
cmp.l	#128,d7
blt	I002B
move.l	d7,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d7
I002B:
tst.l	d7
beq	I002C
move.l	d7,-(sp)
pea	_135
bsr	_printf
add.l	#8,sp
I002C:
move.l	d6,_nemmatch
move.l	#0,d7
I002F:
cmp.l	d7,d6
ble	I002E
move.l	d7,d0
asl.l	#2,d0
lea	-48(a6,d0.l),a0
move.l	(a0),d0
sub.l	#1,d0
asl.l	#2,d0
lea	_e22b8,a0
add.l	d0,a0
move.l	#5,d1
move.l	d7,d0
bsr	.mli4
lea	_matchem,a1
add.l	d0,a1
move.l	a0,-(sp)
pea	_137
move.l	a1,-(sp)
bsr	_sprintf
lea	12(sp),sp
add.l	#1,d7
bra	I002F
I002E:
move.l	a5,-(sp)
I0021:
move.l	(sp)+,d0
movem.l	(sp)+,d7/d6/a5
unlk	a6
rts
.extern _itprtrule
_itprtrule:
!Local -4 into d7
!Local -20 into d6
!Local -8 into d5
!Local -28 into d4
!Local -24 into d3
!Parameter 8 into a5
link	a6,#-68
movem.l	d7/d6/d5/d4/d3/a5,-(sp)
move.l	8(a6), a5
.sect	.data_3
_138:
.data4	0xA72756C
.data4	0x65703A20
.data4	0x30782578
.data4	0xA000000
_139:
.data4	0x556E6B6E
.data4	0x6F776E20
.data4	0x6367636F
.data4	0x64652121
.data4	0xA000000
_140:
.data4	0x4E455854
.data4	0x454D0A00
_141:
.data4	0x434F4552
.data4	0x430A0000
_142:
.data4	0x58584D41
.data4	0x5443480A
.data4	0x0
_143:
.data4	0x584D4154
.data4	0x43480A00
_144:
.data4	0x746F6B70
.data4	0x61746C65
.data4	0x6E3D2564
.data4	0x20200000
_145:
.data4	0x746F6B70
.data4	0x6174745B
.data4	0x25645D3D
.data4	0x25642020
.data4	0x0
_146:
.data4	0xA000000
_147:
.data4	0x4D415443
.data4	0x480A0000
_148:
.data4	0x746F6B70
.data4	0x61746C65
.data4	0x6E3D2564
.data4	0x20200000
_149:
.data4	0x746F6B70
.data4	0x6174745B
.data4	0x25645D3D
.data4	0x25642020
.data4	0x0
_150:
.data4	0xA000000
_151:
.data4	0x52454D4F
.data4	0x56450A00
_152:
.data4	0x6C666130
.data4	0x343D3078
.data4	0x25782020
.data4	0x0
_153:
.data4	0x6E6F6465
.data4	0x3D307825
.data4	0x780A0000
_154:
.data4	0x6C666130
.data4	0x343D3078
.data4	0x25780A00
_155:
.data4	0x5252454D
.data4	0x4F56450A
.data4	0x0
_156:
.data4	0x6E6F6465
.data4	0x3D307825
.data4	0x780A0000
_157:
.data4	0x4445414C
.data4	0x4C4F4341
.data4	0x54450A00
_158:
.data4	0x6C663966
.data4	0x343D3078
.data4	0x25780A00
_159:
.data4	0x5245414C
.data4	0x4C4F4341
.data4	0x54450A00
_160:
.data4	0x414C4C4F
.data4	0x43415445
.data4	0xA000000
_161:
.data4	0x6C663962
.data4	0x383D3078
.data4	0x25782020
.data4	0x0
_162:
.data4	0x6C663966
.data4	0x343D3078
.data4	0x25780A00
_163:
.data4	0x6C663962
.data4	0x383D3078
.data4	0x25780A00
_164:
.data4	0x4C4F5554
.data4	0x5055540A
.data4	0x0
_165:
.data4	0x73747269
.data4	0x64783D30
.data4	0x25642020
.data4	0x0
_166:
.data4	0x61747472
.data4	0x6C656166
.data4	0x3D25640A
.data4	0x0
_168:
.data4	0x3C617474
.data4	0x723E0000
_169:
.data4	0x524F5554
.data4	0x5055540A
.data4	0x0
_170:
.data4	0x64373D25
.data4	0x640A0000
_171:
.data4	0x73747269
.data4	0x64783D25
.data4	0x640A0000
_172:
.data4	0xA000000
_173:
.data4	0x4D4F5645
.data4	0xA000000
_174:
.data4	0x6C663966
.data4	0x343D3078
.data4	0x25780A00
_175:
.data4	0x6C663966
.data4	0x343D3078
.data4	0x25780A00
_176:
.data4	0x45524153
.data4	0x450A0000
_177:
.data4	0x7265676C
.data4	0x6561663D
.data4	0x25640A00
_178:
.data4	0x544F4B52
.data4	0x45504C41
.data4	0x43450A00
_179:
.data4	0x746F6B72
.data4	0x65706C6C
.data4	0x656E3D25
.data4	0x640A0000
_180:
.data4	0x6C663966
.data4	0x343D3078
.data4	0x25780A00
_181:
.data4	0x454D5245
.data4	0x504C4143
.data4	0x450A0000
_182:
.data4	0x656D7265
.data4	0x70706C65
.data4	0x6E3D2564
.data4	0xA000000
_183:
.data4	0x2025332E
.data4	0x33730000
_184:
.data4	0x20617474
.data4	0x6E6F6465
.data4	0x3D25640A
.data4	0x0
_185:
.data4	0x434F5354
.data4	0xA000000
_186:
.data4	0x636F7374
.data4	0x6E6F6465
.data4	0x313D2564
.data4	0x20200000
_187:
.data4	0x636F7374
.data4	0x6E6F6465
.data4	0x323D2564
.data4	0xA000000
_188:
.data4	0x454E440A
.data4	0x0
_189:
.data4	0x52455455
.data4	0x524E0A00
.sect	.data_3
_190:
.data4	I0038
.data4	0x0
.data4	0x12
.data4	I0039
.data4	I00311
.data4	I003C
.data4	I003B
.data4	I00316
.data4	I0031E
.data4	I00320
.data4	I00321
.data4	I00327
.data4	I0032A
.data4	I0032F
.data4	I00332
.data4	I00334
.data4	I00339
.data4	I0033F
.data4	I00343
.data4	I003A
.data4	I00342
.data4	I0031C
.sect	.text
I0035:
move.l	a5,-(sp)
pea	_138
bsr	_printf
add.l	#8,sp
move.l	#0,d0
move.b	(a5)+,d0
and.l	#31,d0
move.l	d0,-(sp)
bra	I0037
I0038:
pea	_139
bsr	_printf
add.l	#4,sp
bra	I0032
I0039:
pea	_140
bsr	_printf
add.l	#4,sp
bra	I0032
I003A:
pea	_141
bsr	_printf
add.l	#4,sp
bra	I0035
I003B:
pea	_142
bsr	_printf
add.l	#4,sp
I003C:
pea	_143
bsr	_printf
add.l	#4,sp
lea	-1(a5),a0
move.l	#0,d0
move.b	(a0),d0
asr.l	#5,d0
and.l	#7,d0
move.l	d0,_ead6c
move.l	_ead6c,-(sp)
pea	_144
bsr	_printf
add.l	#8,sp
move.l	#0,d7
I003F:
cmp.l	_ead6c,d7
bge	I003E
move.l	#0,d0
move.b	(a5)+,d0
move.l	d7,d1
asl.l	#2,d1
lea	-60(a6,d1.l),a0
move.l	d0,(a0)
cmp.l	#128,d0
blt	I00310
move.l	d7,d0
asl.l	#2,d0
lea	-60(a6,d0.l),a0
move.l	(a0),d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d7,d1
asl.l	#2,d1
lea	-60(a6,d1.l),a0
move.l	d0,(a0)
I00310:
move.l	d7,d0
asl.l	#2,d0
lea	-60(a6,d0.l),a0
move.l	(a0),-(sp)
move.l	d7,-(sp)
pea	_145
bsr	_printf
lea	12(sp),sp
add.l	#1,d7
bra	I003F
I003E:
pea	_146
bsr	_printf
add.l	#4,sp
move.l	d7,d0
asl.l	#2,d0
lea	-60(a6,d0.l),a0
clr.l	(a0)
bra	I0035
I00311:
pea	_147
bsr	_printf
add.l	#4,sp
lea	-1(a5),a0
move.l	#0,d0
move.b	(a0),d0
asr.l	#5,d0
and.l	#7,d0
move.l	d0,_ead6c
move.l	_ead6c,-(sp)
pea	_148
bsr	_printf
add.l	#8,sp
move.l	#0,d7
I00314:
cmp.l	_ead6c,d7
bge	I00313
move.l	#0,d0
move.b	(a5)+,d0
move.l	d7,d1
asl.l	#2,d1
lea	-60(a6,d1.l),a0
move.l	d0,(a0)
cmp.l	#128,d0
blt	I00315
move.l	d7,d0
asl.l	#2,d0
lea	-60(a6,d0.l),a0
move.l	(a0),d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d7,d1
asl.l	#2,d1
lea	-60(a6,d1.l),a0
move.l	d0,(a0)
I00315:
move.l	d7,d0
asl.l	#2,d0
lea	-60(a6,d0.l),a0
move.l	(a0),-(sp)
move.l	d7,-(sp)
pea	_149
bsr	_printf
lea	12(sp),sp
add.l	#1,d7
bra	I00314
I00313:
pea	_150
bsr	_printf
add.l	#4,sp
move.l	d7,d0
asl.l	#2,d0
lea	-60(a6,d0.l),a0
clr.l	(a0)
bra	I0035
I00316:
pea	_151
bsr	_printf
add.l	#4,sp
lea	-1(a5),a0
move.l	#0,d0
move.b	(a0),d0
and.l	#32,d0
tst.l	d0
beq	I00317
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,-16(a6)
cmp.l	#128,-16(a6)
blt	I00318
move.l	-16(a6),d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,-16(a6)
I00318:
move.l	-16(a6),-(sp)
pea	_152
bsr	_printf
add.l	#8,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d5
cmp.l	#128,d5
blt	I00319
move.l	d5,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d5
I00319:
move.l	d5,-(sp)
pea	_153
bsr	_printf
add.l	#8,sp
bra	I0035
I00317:
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,-16(a6)
cmp.l	#128,-16(a6)
blt	I0031B
move.l	-16(a6),d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,-16(a6)
I0031B:
move.l	-16(a6),-(sp)
pea	_154
bsr	_printf
add.l	#8,sp
bra	I0035
I0031C:
pea	_155
bsr	_printf
add.l	#4,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d5
cmp.l	#128,d5
blt	I0031D
move.l	d5,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d5
I0031D:
move.l	d5,-(sp)
pea	_156
bsr	_printf
add.l	#8,sp
bra	I0035
I0031E:
pea	_157
bsr	_printf
add.l	#4,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d6
cmp.l	#128,d6
blt	I0031F
move.l	d6,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d6
I0031F:
move.l	d6,-(sp)
pea	_158
bsr	_printf
add.l	#8,sp
bra	I0035
I00320:
pea	_159
bsr	_printf
add.l	#4,sp
bra	I0035
I00321:
pea	_160
bsr	_printf
add.l	#4,sp
lea	-1(a5),a0
move.l	#0,d0
move.b	(a0),d0
and.l	#32,d0
tst.l	d0
beq	I00322
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d3
cmp.l	#128,d3
blt	I00323
move.l	d3,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d3
I00323:
move.l	d3,-(sp)
pea	_161
bsr	_printf
add.l	#8,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d6
cmp.l	#128,d6
blt	I00324
move.l	d6,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d6
I00324:
move.l	d6,-(sp)
pea	_162
bsr	_printf
add.l	#8,sp
bra	I0035
I00322:
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d3
cmp.l	#128,d3
blt	I00326
move.l	d3,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d3
I00326:
move.l	d3,-(sp)
pea	_163
bsr	_printf
add.l	#8,sp
move.l	#0,d6
bra	I0035
I00327:
pea	_164
bsr	_printf
add.l	#4,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d4
cmp.l	#128,d4
blt	I00328
move.l	d4,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d4
I00328:
move.l	d4,-(sp)
pea	_165
bsr	_printf
add.l	#8,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d5
cmp.l	#128,d5
blt	I00329
move.l	d5,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d5
I00329:
move.l	d5,-(sp)
pea	_166
bsr	_printf
add.l	#8,sp
move.l	d4,d0
asl.l	#2,d0
lea	_e58d8,a0
add.l	d0,a0
move.l	(a0),-(sp)
bsr	_prfstring
add.l	#4,sp
pea	_168
bsr	_printf
add.l	#4,sp
bra	I0035
I0032A:
pea	_169
bsr	_printf
add.l	#4,sp
lea	-1(a5),a0
move.l	#0,d0
move.b	(a0),d0
asr.l	#5,d0
and.l	#7,d0
move.l	d0,d7
move.l	d7,-(sp)
pea	_170
bsr	_printf
add.l	#8,sp
I0032D:
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d4
cmp.l	#128,d4
blt	I0032E
move.l	d4,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d4
I0032E:
move.l	d4,-(sp)
pea	_171
bsr	_printf
add.l	#8,sp
move.l	d4,d0
asl.l	#2,d0
lea	_e58d8,a0
add.l	d0,a0
move.l	(a0),-(sp)
bsr	_prfstring
add.l	#4,sp
pea	_172
bsr	_printf
add.l	#4,sp
move.l	d7,-(sp)
sub.l	#1,d7
move.l	(sp)+,d0
tst.l	d0
bne	I0032D
bra	I0035
I0032F:
pea	_173
bsr	_printf
add.l	#4,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d6
cmp.l	#128,d6
blt	I00330
move.l	d6,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d6
I00330:
move.l	d6,-(sp)
pea	_174
bsr	_printf
add.l	#8,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d6
cmp.l	#128,d6
blt	I00331
move.l	d6,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d6
I00331:
move.l	d6,-(sp)
pea	_175
bsr	_printf
add.l	#8,sp
bra	I0035
I00332:
pea	_176
bsr	_printf
add.l	#4,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d5
cmp.l	#128,d5
blt	I00333
move.l	d5,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d5
I00333:
move.l	d5,-(sp)
pea	_177
bsr	_printf
add.l	#8,sp
bra	I0035
I00334:
pea	_178
bsr	_printf
add.l	#4,sp
lea	-1(a5),a0
move.l	#0,d0
move.b	(a0),d0
asr.l	#5,d0
and.l	#7,d0
move.l	d0,-40(a6)
move.l	-40(a6),-(sp)
pea	_179
bsr	_printf
add.l	#8,sp
move.l	#0,d7
I00337:
cmp.l	-40(a6),d7
bge	I0035
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d6
cmp.l	#128,d6
blt	I00338
move.l	d6,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d6
I00338:
move.l	d6,-(sp)
pea	_180
bsr	_printf
add.l	#8,sp
add.l	#1,d7
bra	I00337
I00339:
pea	_181
bsr	_printf
add.l	#4,sp
lea	-1(a5),a0
move.l	#0,d0
move.b	(a0),d0
asr.l	#5,d0
and.l	#7,d0
move.l	d0,-64(a6)
move.l	-64(a6),-(sp)
pea	_182
bsr	_printf
add.l	#8,sp
move.l	#0,d7
I0033C:
cmp.l	-64(a6),d7
bge	I0035
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,-68(a6)
cmp.l	#128,-68(a6)
blt	I0033D
move.l	-68(a6),d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,-68(a6)
I0033D:
move.l	-68(a6),d0
sub.l	#1,d0
asl.l	#2,d0
lea	_e22b8,a0
add.l	d0,a0
move.l	a0,-(sp)
pea	_183
bsr	_printf
add.l	#8,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,d5
cmp.l	#128,d5
blt	I0033E
move.l	d5,d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,d5
I0033E:
move.l	d5,-(sp)
pea	_184
bsr	_printf
add.l	#8,sp
add.l	#1,d7
bra	I0033C
I0033F:
pea	_185
bsr	_printf
add.l	#4,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,-36(a6)
cmp.l	#128,-36(a6)
blt	I00340
move.l	-36(a6),d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,-36(a6)
I00340:
move.l	-36(a6),-(sp)
pea	_186
bsr	_printf
add.l	#8,sp
move.l	#0,d0
move.b	(a5)+,d0
move.l	d0,-32(a6)
cmp.l	#128,-32(a6)
blt	I00341
move.l	-32(a6),d0
sub.l	#128,d0
asl.l	#8,d0
move.l	#0,d1
move.b	(a5)+,d1
or.l	d1,d0
move.l	d0,-32(a6)
I00341:
move.l	-32(a6),-(sp)
pea	_187
bsr	_printf
add.l	#8,sp
bra	I0035
I00342:
pea	_188
bsr	_printf
add.l	#4,sp
bra	I0035
I00343:
pea	_189
bsr	_printf
add.l	#4,sp
bra	I0032
I0037:
lea	_190,a0
move.l	(sp)+,d0
jmp	.csa4
I0032:
movem.l	(sp)+,d7/d6/d5/d4/d3/a5
unlk	a6
rts
.extern _prfstring
_prfstring:
!Local -4 into d7
link	a6,#-4
move.l	d7,-(sp)
.sect	.data_3
_192:
.data4	I0047
.data4	0x1
.data4	0x4
.data4	I004C
.data4	I004C
.data4	I004C
.data4	I004C
.data4	I004C
.sect	.text
I0043:
move.l	8(a6),-(sp)
add.l	#1,8(a6)
move.l	(sp)+,a0
move.l	#0,d0
move.b	(a0),d0
move.l	d0,d7
tst.l	d7
beq	I0042
move.l	d7,-(sp)
bra	I0046
I0047:
pea	__iob+16
move.l	d7,-(sp)
bsr	_fputc
add.l	#8,sp
bra	I0043
I004C:
pea	__iob+16
pea	92
bsr	_fputc
add.l	#8,sp
move.l	#48,d0
add.l	d7,d0
pea	__iob+16
move.l	d0,-(sp)
bsr	_fputc
add.l	#8,sp
bra	I0043
I0046:
lea	_192,a0
move.l	(sp)+,d0
jmp	.csa4
I0042:
move.l	(sp)+,d7
unlk	a6
rts
