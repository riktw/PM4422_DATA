.extern _printtext
.sect	.text
_printtext:
link	a6,#-0
bsr	_cleartext
bsr	_makegeneral
bsr	_makelatencies
tst.l	_fromode
beq	I0013
bsr	_makeamplitudes
I0013:
bsr	_makestimpars
bsr	_makename
bsr	_printall
unlk	a6
rts
.extern _cleartext
_cleartext:
!Local -4 into d7
!Local -8 into d6
link	a6,#-8
movem.l	d7/d6,-(sp)
move.l	#0,d7
I0025:
cmp.l	#28,d7
bge	I0024
move.l	#0,d6
I0028:
cmp.l	#44,d6
bge	I0023
move.l	#44,d1
move.l	d7,d0
bsr	.mli4
lea	_mpbuf,a0
add.l	d0,a0
add.l	d6,a0
move.b	#32,(a0)
add.l	#1,d6
bra	I0028
I0023:
add.l	#1,d7
bra	I0025
I0024:
move.l	#-1,_plineno
movem.l	(sp)+,d7/d6
unlk	a6
rts
.extern _makegeneral
_makegeneral:
!Local -24 into d7
!Local -20 into d6
!Local -4 into d5
!Local -28 into a5
link	a6,#-28
movem.l	d7/d6/d5/a5,-(sp)
move.l	_plineno,d7
add.l	#1,d7
pea	_249
clr.l	-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
pea	_patientid
pea	9
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d7
pea	_250
clr.l	-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
pea	_date
pea	9
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d7
pea	_251
clr.l	-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	_fromode,d0
asl.l	#2,d0
lea	_modewords,a0
add.l	d0,a0
move.l	(a0),-(sp)
pea	9
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
pea	115
pea	-14(a6)
move.l	_analtime,-(sp)
bsr	_itofa
lea	12(sp),sp
pea	-14(a6)
pea	15
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d7
pea	_253
clr.l	-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d6
I0035:
cmp.l	_ntraces,d6
bge	I0034
move.l	d6,d0
add.l	#1,d0
pea	-14(a6)
move.l	d0,-(sp)
bsr	_itoa
add.l	#8,sp
move.l	d6,d0
asl.l	#3,d0
add.l	#15,d0
pea	-14(a6)
move.l	d0,-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d6
bra	I0035
I0034:
add.l	#1,d7
pea	_255
clr.l	-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d6
I0038:
cmp.l	_ntraces,d6
bge	I0037
lea	-14(a6),a0
move.l	a0,a5
lea	_typavtrace,a0
add.l	d6,a0
tst.b	(a0)
bne	I0039
move.l	d6,d0
asl.l	#2,d0
lea	_srcstores,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
lea	_storeprate,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
move.l	d0,d5
tst.l	d5
bne	I003A
lea	_256,a0
move.l	a0,a5
bra	I003C
I003A:
move.l	a5,-(sp)
move.l	d5,-(sp)
pea	6
bsr	_sprintfi
lea	12(sp),sp
bra	I003C
I0039:
lea	_258,a0
move.l	a0,a5
I003C:
move.l	d6,d0
asl.l	#3,d0
add.l	#11,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d6
bra	I0038
I0037:
add.l	#1,d7
pea	_259
clr.l	-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d6
I003F:
cmp.l	_ntraces,d6
bge	I003E
lea	-14(a6),a0
move.l	a0,a5
lea	_typavtrace,a0
add.l	d6,a0
tst.b	(a0)
bne	I00310
move.l	d6,d0
asl.l	#2,d0
lea	_srcstores,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
asl.l	#2,d0
lea	_swpptr,a0
add.l	d0,a0
move.l	(a0),a1
move.l	a5,-(sp)
clr.l	-(sp)
move.w	(a1),2(sp)
pea	6
bsr	_sprintfi
lea	12(sp),sp
bra	I00311
I00310:
lea	_260,a0
move.l	a0,a5
I00311:
move.l	d6,d0
asl.l	#3,d0
add.l	#11,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d6
bra	I003F
I003E:
add.l	#1,d7
pea	_261
clr.l	-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d6
I00314:
cmp.l	_ntraces,d6
bge	I00313
move.l	d6,-(sp)
bsr	_scrsens
add.l	#4,sp
move.l	d6,d0
asl.l	#3,d0
add.l	#11,d0
pea	_csens
move.l	d0,-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d6
bra	I00314
I00313:
add.l	#1,d7
pea	_263
pea	1
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	d7,_plineno
movem.l	(sp)+,d7/d6/d5/a5
unlk	a6
rts
.extern _makelatencies
_makelatencies:
!Local -36 into d7
!Local -44 into d6
!Local -40 into d5
!Local -8 into d4
!Local -4 into d3
!Local -48 into a5
link	a6,#-48
movem.l	d7/d6/d5/d4/d3/a5,-(sp)
.sect	.data
_271:
.data4	I00410
.data4	0x3
.data4	0x0
.data4	I00412
.data4	0x1
.data4	I00413
.data4	0x2
.data4	I00414
.sect	.text
move.l	_plineno,d6
add.l	#1,d6
pea	_264
clr.l	-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d6
pea	_265
pea	4
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d5
I0045:
cmp.l	#5,d5
bge	I0044
tst.l	_fromode
bne	I0046
lea	_baernums+20,a0
add.l	d5,a0
move.b	(a0),-22(a6)
bra	I0047
I0046:
move.l	#49,d0
add.l	d5,d0
move.b	d0,-22(a6)
I0047:
move.b	#0,-21(a6)
add.l	#1,d6
pea	-22(a6)
pea	4
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d7
I004A:
cmp.l	_ntraces,d7
bge	I0043
lea	-32(a6),a0
move.l	a0,a5
move.l	d5,-(sp)
move.l	d7,-(sp)
bsr	_mrkind
add.l	#8,sp
move.l	d0,-12(a6)
cmp.l	#255,-12(a6)
beq	I0048
move.l	#10,d1
move.l	_analtime,d0
bsr	.dvu4
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	#5,d1
move.l	d7,d0
bsr	.mli4
lea	_markx,a0
add.l	d0,a0
add.l	-12(a6),a0
move.l	#0,d1
move.b	(a0),d1
move.l	(sp)+,d0
bsr	.mlu4
lsr.l	#8,d0
move.l	d0,-(sp)
pea	8
bsr	_sprintfd
lea	12(sp),sp
move.l	d7,d0
asl.l	#3,d0
add.l	#11,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
I0048:
add.l	#1,d7
bra	I004A
I0043:
add.l	#1,d5
bra	I0045
I0044:
tst.l	_fromode
bne	I004C
move.l	#0,d5
I004F:
cmp.l	#3,d5
bge	I004C
move.l	d5,-(sp)
bra	I00411
I00412:
move.l	#0,d3
move.l	#2,d4
lea	_268,a0
move.l	a0,a5
bra	I00410
I00413:
move.l	#2,d3
move.l	#4,d4
lea	_269,a0
move.l	a0,a5
bra	I00410
I00414:
move.l	#0,d3
move.l	#4,d4
lea	_270,a0
move.l	a0,a5
bra	I00410
I00411:
lea	_271,a0
move.l	(sp)+,d0
jmp	.csb4
I00410:
add.l	#1,d6
move.l	a5,-(sp)
pea	2
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d7
I00418:
cmp.l	_ntraces,d7
bge	I004D
lea	-32(a6),a0
move.l	a0,a5
move.l	d3,-(sp)
move.l	d7,-(sp)
bsr	_mrkind
add.l	#8,sp
move.l	d0,-16(a6)
cmp.l	#255,-16(a6)
beq	I00416
move.l	d4,-(sp)
move.l	d7,-(sp)
bsr	_mrkind
add.l	#8,sp
move.l	d0,-20(a6)
cmp.l	#255,-20(a6)
beq	I00416
move.l	#10,d1
move.l	_analtime,d0
bsr	.dvu4
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	#5,d1
move.l	d7,d0
bsr	.mli4
lea	_markx,a0
add.l	d0,a0
add.l	-20(a6),a0
move.l	#5,d1
move.l	d7,d0
bsr	.mli4
lea	_markx,a1
add.l	d0,a1
add.l	-16(a6),a1
move.l	#0,d0
move.b	(a1),d0
move.l	#0,d1
move.b	(a0),d1
sub.l	d0,d1
move.l	(sp)+,d0
bsr	.mlu4
lsr.l	#8,d0
move.l	d0,-(sp)
pea	8
bsr	_sprintfd
lea	12(sp),sp
move.l	d7,d0
asl.l	#3,d0
add.l	#11,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
I00416:
add.l	#1,d7
bra	I00418
I004D:
add.l	#1,d5
bra	I004F
I004C:
move.l	d6,_plineno
movem.l	(sp)+,d7/d6/d5/d4/d3/a5
unlk	a6
rts
.extern _makeamplitudes
_makeamplitudes:
!Local -32 into d7
!Local -24 into d6
!Local -28 into d5
!Local -8 into d4
!Local -4 into d3
!Local -36 into a5
link	a6,#-36
movem.l	d7/d6/d5/d4/d3/a5,-(sp)
move.l	_plineno,d7
add.l	#1,d7
pea	_272
clr.l	-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d7
pea	_273
pea	4
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d5
I0055:
cmp.l	#4,d5
bge	I0054
move.l	d5,d0
add.l	#1,d0
pea	-18(a6)
move.l	d0,-(sp)
bsr	_itoa
add.l	#8,sp
add.l	#1,d7
pea	-18(a6)
pea	2
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
pea	_274
pea	4
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#2,d0
add.l	d5,d0
pea	-18(a6)
move.l	d0,-(sp)
bsr	_itoa
add.l	#8,sp
pea	-18(a6)
pea	6
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d6
I0058:
cmp.l	_ntraces,d6
bge	I0053
lea	-18(a6),a0
move.l	a0,a5
move.l	d5,-(sp)
move.l	d6,-(sp)
bsr	_mrkind
add.l	#8,sp
move.l	d0,d3
cmp.l	#255,d3
beq	I0056
move.l	d5,d0
add.l	#1,d0
move.l	d0,-(sp)
move.l	d6,-(sp)
bsr	_mrkind
add.l	#8,sp
move.l	d0,d4
cmp.l	#255,d4
beq	I0056
move.l	#5,d1
move.l	d6,d0
bsr	.mli4
lea	_markx,a0
add.l	d0,a0
add.l	d4,a0
move.l	a5,-(sp)
clr.l	-(sp)
move.b	(a0),3(sp)
move.l	d6,-(sp)
bsr	_avxampli
add.l	#8,sp
move.l	d0,-(sp)
move.l	#5,d1
move.l	d6,d0
bsr	.mli4
lea	_markx,a0
add.l	d0,a0
add.l	d3,a0
clr.l	-(sp)
move.b	(a0),3(sp)
move.l	d6,-(sp)
bsr	_avxampli
add.l	#8,sp
move.l	(sp)+,d1
sub.l	d0,d1
move.l	d1,-(sp)
move.l	#10000,d1
move.l	(sp)+,d0
bsr	.dvi4
move.l	d0,-(sp)
pea	8
bsr	_sprintfd
lea	12(sp),sp
move.l	d6,d0
asl.l	#3,d0
add.l	#11,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	d7,-(sp)
bsr	_makeln
lea	12(sp),sp
I0056:
add.l	#1,d6
bra	I0058
I0053:
add.l	#1,d5
bra	I0055
I0054:
move.l	d7,_plineno
movem.l	(sp)+,d7/d6/d5/d4/d3/a5
unlk	a6
rts
.extern _makestimpars
_makestimpars:
!Local -20 into d7
!Local -24 into d6
!Local -4 into d5
!Local -28 into a5
link	a6,#-28
movem.l	d7/d6/d5/a5,-(sp)
.sect	.data
_288:
.data4	I00620
.data4	0x3
.data4	0x0
.data4	I0061E
.data4	0x1
.data4	I0061C
.data4	0x2
.data4	I0061D
.sect	.text
move.l	_plineno,d6
add.l	#1,d6
pea	_276
clr.l	-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d7
I0065:
cmp.l	_ntraces,d7
bge	I0064
lea	-14(a6),a0
move.l	a0,a5
lea	_typavtrace,a0
add.l	d7,a0
tst.b	(a0)
bne	I0066
move.l	d7,d0
asl.l	#2,d0
lea	_srcstores,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
lea	_stostimlevel,a0
add.l	d0,a0
move.l	a5,-(sp)
clr.l	-(sp)
move.b	(a0),3(sp)
pea	6
bsr	_sprintfi
lea	12(sp),sp
bra	I0067
I0066:
lea	_277,a0
move.l	a0,a5
I0067:
move.l	d7,d0
asl.l	#3,d0
add.l	#11,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d7
bra	I0065
I0064:
add.l	#1,d6
pea	_278
clr.l	-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d7
I006A:
cmp.l	_ntraces,d7
bge	I0069
lea	-14(a6),a0
move.l	a0,a5
lea	_typavtrace,a0
add.l	d7,a0
tst.b	(a0)
bne	I006B
move.l	d7,d0
asl.l	#2,d0
lea	_srcstores,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
asl.l	#1,d0
lea	_stomasklevel,a0
add.l	d0,a0
move.l	#0,d0
move.w	(a0),d0
ext.l	d0
move.l	d0,d5
cmp.l	#-150,d5
bne	I006C
lea	_279,a0
move.l	a0,a5
bra	I006E
I006C:
move.l	d7,d0
asl.l	#2,d0
lea	_srcstores,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
lea	_stostimlevel,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
add.l	d5,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
pea	6
bsr	_sprintfi
lea	12(sp),sp
bra	I006E
I006B:
lea	_280,a0
move.l	a0,a5
I006E:
move.l	d7,d0
asl.l	#3,d0
add.l	#11,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d7
bra	I006A
I0069:
add.l	#1,d6
pea	_281
clr.l	-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d7
I00611:
cmp.l	_ntraces,d7
bge	I00610
lea	-14(a6),a0
move.l	a0,a5
lea	_typavtrace,a0
add.l	d7,a0
tst.b	(a0)
bne	I00612
move.l	d7,d0
asl.l	#2,d0
lea	_srcstores,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
asl.l	#2,d0
lea	_stotypestim,a0
add.l	d0,a0
cmp.l	#1,(a0)
bne	I00613
lea	_282,a0
move.l	a0,a5
bra	I00615
I00613:
move.l	d7,d0
asl.l	#2,d0
lea	_srcstores,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
asl.l	#1,d0
lea	_stofrequency,a0
add.l	d0,a0
move.l	a5,-(sp)
clr.l	-(sp)
move.w	(a0),2(sp)
pea	6
bsr	_sprintfi
lea	12(sp),sp
bra	I00615
I00612:
lea	_283,a0
move.l	a0,a5
I00615:
move.l	d7,d0
asl.l	#3,d0
add.l	#11,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d7
bra	I00611
I00610:
add.l	#1,d6
pea	_284
clr.l	-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d7
I00618:
cmp.l	_ntraces,d7
bge	I00617
lea	_typavtrace,a0
add.l	d7,a0
tst.b	(a0)
bne	I00619
move.l	d7,d0
asl.l	#2,d0
lea	_srcstores,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
lea	_stopolarity,a0
add.l	d0,a0
clr.l	-(sp)
move.b	(a0),3(sp)
bra	I0061B
I0061C:
lea	_285,a0
move.l	a0,a5
bra	I00620
I0061D:
lea	_286,a0
move.l	a0,a5
bra	I00620
I0061E:
lea	_287,a0
move.l	a0,a5
bra	I00620
I0061B:
lea	_288,a0
move.l	(sp)+,d0
jmp	.csb4
bra	I00620
I00619:
lea	_289,a0
move.l	a0,a5
I00620:
move.l	d7,d0
asl.l	#3,d0
add.l	#14,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d7
bra	I00618
I00617:
add.l	#1,d6
pea	_290
clr.l	-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d7
I00623:
cmp.l	_ntraces,d7
bge	I00622
lea	_typavtrace,a0
add.l	d7,a0
tst.b	(a0)
bne	I00624
move.l	d7,d0
asl.l	#2,d0
lea	_srcstores,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
asl.l	#1,d0
lea	_stoleftright,a0
add.l	d0,a0
tst.w	(a0)
bne	I00625
lea	_291,a0
move.l	a0,a5
bra	I00627
I00625:
lea	_292,a0
move.l	a0,a5
bra	I00627
I00624:
lea	_293,a0
move.l	a0,a5
I00627:
move.l	d7,d0
asl.l	#3,d0
add.l	#14,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d7
bra	I00623
I00622:
add.l	#1,d6
pea	_294
clr.l	-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
move.l	#0,d7
I0062A:
cmp.l	_ntraces,d7
bge	I00629
lea	-14(a6),a0
move.l	a0,a5
lea	_typavtrace,a0
add.l	d7,a0
tst.b	(a0)
bne	I0062B
move.l	d7,d0
asl.l	#2,d0
lea	_srcstores,a0
add.l	d0,a0
move.l	#0,d0
move.b	(a0),d0
asl.l	#1,d0
lea	_storejects,a0
add.l	d0,a0
move.l	a5,-(sp)
clr.l	-(sp)
move.w	(a0),2(sp)
pea	6
bsr	_sprintfi
lea	12(sp),sp
bra	I0062C
I0062B:
lea	_295,a0
move.l	a0,a5
I0062C:
move.l	d7,d0
asl.l	#3,d0
add.l	#11,d0
move.l	a5,-(sp)
move.l	d0,-(sp)
move.l	d6,-(sp)
bsr	_makeln
lea	12(sp),sp
add.l	#1,d7
bra	I0062A
I00629:
move.l	d6,_plineno
movem.l	(sp)+,d7/d6/d5/a5
unlk	a6
rts
.extern _makename
_makename:
link	a6,#-0
add.l	#1,_plineno
pea	_296
clr.l	-(sp)
move.l	_plineno,-(sp)
bsr	_makeln
lea	12(sp),sp
unlk	a6
rts
.extern _sprintfd
_sprintfd:
!Parameter 12 into d7
!Local -20 into d6
!Local -24 into d5
!Local -28 into a5
!Parameter 16 into a4
link	a6,#-28
movem.l	d7/d6/d5/a5/a4,-(sp)
move.l	12(a6), d7
move.l	16(a6), a4
move.l	8(a6),d0
sub.l	#1,d0
move.l	a4,-(sp)
move.l	d7,-(sp)
move.l	d0,-(sp)
bsr	_sprintfi
lea	12(sp),sp
move.l	a4,a0
add.l	8(a6),a0
lea	-3(a0),a1
move.l	a1,a5
move.l	#0,d5
I0085:
cmp.l	#2,d5
bge	I0084
cmp.b	#45,(a5)
bne	I0086
move.l	8(a6),d0
sub.l	#5,d0
move.l	a4,a0
add.l	d0,a0
move.b	#45,(a0)
move.b	#48,(a5)
I0086:
move.l	a5,-(sp)
sub.l	#-[-1],a5
move.l	(sp)+,a0
cmp.b	#32,(a0)
bne	I0083
move.b	#48,1(a5)
I0083:
add.l	#1,d5
bra	I0085
I0084:
lea	2(a5),a0
move.b	(a0),-12(a6)
lea	3(a5),a0
move.b	(a0),-13(a6)
tst.l	d7
bge	I0088
neg.l	d7
I0088:
move.l	#100,d1
move.l	d7,d0
bsr	.dvi4
move.l	d0,d7
move.l	#2,d6
I0089:
move.l	#10,d1
move.l	d7,d0
bsr	.dvi4
move.l	d0,d7
tst.l	d7
ble	I008A
sub.l	#1,d6
bra	I0089
I008A:
move.l	a4,a5
I008B:
tst.b	(a5)+
bne	I008B
move.b	#46,-11(a6)
cmp.l	#2,d6
bge	I008D
move.b	#32,-13(a6)
I008D:
tst.l	d6
bne	I008E
move.b	#32,-11(a6)
move.b	#32,-12(a6)
I008E:
sub.l	#-[-3],a5
move.b	-11(a6),(a5)
add.l	#1,a5
move.b	-12(a6),(a5)
add.l	#1,a5
move.b	-13(a6),(a5)
add.l	#1,a5
move.b	#0,(a5)
add.l	#1,a5
movem.l	(sp)+,d7/d6/d5/a5/a4
unlk	a6
rts
.extern _sprintfi
_sprintfi:
!Local -8 into d7
!Local -4 into d6
!Local -12 into d5
!Parameter 12 into d4
!Parameter 16 into a5
link	a6,#-24
movem.l	d7/d6/d5/d4/a5,-(sp)
move.l	12(a6), d4
move.l	16(a6), a5
move.l	#1,d0
tst.l	d4
blt	1f
clr.b	d0
1:
move.l	d0,d5
tst.l	d5
beq	I0093
neg.l	d4
I0093:
pea	-22(a6)
move.l	d4,-(sp)
bsr	_itoa
add.l	#8,sp
move.l	#-1,d7
I0094:
add.l	#1,d7
lea	-22(a6),a0
add.l	d7,a0
tst.b	(a0)
bne	I0094
move.l	#0,d6
I0098:
move.l	8(a6),d0
sub.l	d7,d0
cmp.l	d0,d6
bge	I0097
move.b	#32,(a5)
add.l	#1,a5
add.l	#1,d6
bra	I0098
I0097:
tst.l	d5
beq	I0099
move.b	#45,-1(a5)
I0099:
move.l	#0,d7
I009C:
cmp.l	8(a6),d6
bge	I009B
lea	-22(a6),a0
add.l	d7,a0
move.b	(a0),(a5)
add.l	#1,a5
add.l	#1,d7
add.l	#1,d6
bra	I009C
I009B:
move.b	#0,(a5)
movem.l	(sp)+,d7/d6/d5/d4/a5
unlk	a6
rts
.extern _mrkindar
.sect	.data
_mrkindar:
.data4	0xFFFFFFFF
.data4	0xFFFFFFFF
.data4	0xFF00FFFF
.data4	0xFF0100
.data4	0xFF01FF02
.data4	0x102FF
.data4	0x3000102
.extern _mrkind
.data4	0x3040000
.sect	.text
_mrkind:
link	a6,#-0
tst.l	_fromode
beq	I00A3
lea	_nmbofmarkers,a0
add.l	8(a6),a0
move.l	#0,d0
move.b	(a0),d0
cmp.l	12(a6),d0
ble	I00A4
move.l	12(a6),-(sp)
bra	I00A1
I00A4:
pea	255
bra	I00A1
I00A3:
lea	_nmbofmarkers,a0
add.l	8(a6),a0
move.l	#5,d1
move.l	#0,d0
move.b	(a0),d0
bsr	.mli4
lea	_mrkindar,a0
add.l	d0,a0
add.l	12(a6),a0
clr.l	-(sp)
move.b	(a0),3(sp)
I00A1:
move.l	(sp)+,d0
unlk	a6
rts
.extern _makeln
_makeln:
link	a6,#-4
I00B3:
move.l	16(a6),-(sp)
add.l	#1,16(a6)
move.l	(sp)+,a0
move.l	#0,d0
move.b	(a0),d0
move.b	d0,-1(a6)
tst.l	d0
beq	I00B2
move.l	#44,d1
move.l	8(a6),d0
bsr	.mli4
lea	_mpbuf,a0
add.l	d0,a0
add.l	12(a6),a0
move.b	-1(a6),(a0)
add.l	#1,12(a6)
bra	I00B3
I00B2:
unlk	a6
rts
.extern _printall
_printall:
!Local -20 into d7
!Local -24 into d6
!Local -8 into d5
!Local -12 into d4
!Local -4 into d3
!Local -16 into a5
link	a6,#-24
movem.l	d7/d6/d5/d4/d3/a5,-(sp)
tst.l	_fromode
bne	I00C3
move.l	#25,d3
lea	_baerypos,a0
move.l	a0,a5
bra	I00C4
I00C3:
move.l	#28,d3
lea	_nbaerypos,a0
move.l	a0,a5
I00C4:
move.l	#470,d5
move.l	#0,d7
I00C7:
cmp.l	d3,d7
bge	I00C2
bsr	_plotabort
tst.l	d0
bne	I00C2
move.l	d7,-(sp)
bsr	_findeol
add.l	#4,sp
move.l	d0,d4
move.l	#2,d1
move.l	d7,d0
bsr	.dvi4
tst.l	d1
bne	I00C8
move.l	a5,a0
add.l	d7,a0
move.l	#0,d0
move.b	(a0),d0
move.l	d5,d1
sub.l	d0,d1
move.l	d1,d5
move.l	d5,-(sp)
pea	525
bsr	_abspos
add.l	#8,sp
move.l	#0,d6
I00CB:
cmp.l	d4,d6
bgt	I00C5
move.l	#44,d1
move.l	d7,d0
bsr	.mli4
lea	_mpbuf,a0
add.l	d0,a0
add.l	d6,a0
move.l	#0,d0
move.b	(a0),d0
sub.l	#32,d0
move.l	d0,-(sp)
bsr	_pfchar
add.l	#4,sp
add.l	#1,d6
bra	I00CB
I00C8:
move.l	a5,a0
add.l	d7,a0
move.l	#0,d0
move.b	(a0),d0
move.l	d5,d1
sub.l	d0,d1
move.l	d1,d5
move.l	#12,d1
move.l	d4,d0
bsr	.mli4
add.l	#537,d0
move.l	d5,-(sp)
move.l	d0,-(sp)
bsr	_abspos
add.l	#8,sp
move.l	d4,d6
I00CF:
tst.l	d6
blt	I00C5
move.l	#44,d1
move.l	d7,d0
bsr	.mli4
lea	_mpbuf,a0
add.l	d0,a0
add.l	d6,a0
move.l	#0,d0
move.b	(a0),d0
sub.l	#32,d0
move.l	d0,-(sp)
bsr	_prchar
add.l	#4,sp
sub.l	#1,d6
bra	I00CF
I00C5:
add.l	#1,d7
bra	I00C7
I00C2:
movem.l	(sp)+,d7/d6/d5/d4/d3/a5
unlk	a6
rts
.extern _findeol
_findeol:
!Local -4 into d7
link	a6,#-4
move.l	d7,-(sp)
move.l	#43,d7
I00D3:
move.l	#44,d1
move.l	8(a6),d0
bsr	.mli4
lea	_mpbuf,a0
add.l	d0,a0
move.l	a0,-(sp)
move.l	d7,-(sp)
sub.l	#1,d7
move.l	(sp)+,d0
move.l	(sp)+,a0
add.l	d0,a0
cmp.b	#32,(a0)
beq	I00D3
move.l	d7,d0
add.l	#1,d0
move.l	(sp)+,d7
unlk	a6
rts
.sect	.data
_249:
.data4	0x50415449
.data4	0x454E543A
.data4	0x0
_250:
.data4	0x44415445
.data4	0x2020203A
.data4	0x0
_251:
.data4	0x4D4F4445
.data4	0x2020203A
.data4	0x0
_253:
.data4	0x54524143
.data4	0x4520203A
.data4	0x0
_255:
.data4	0x50505320
.data4	0x2020203A
.data4	0x0
_256:
.data4	0x20202045
.data4	0x58540000
_258:
.data4	0x20202054
.data4	0x2E412E00
_259:
.data4	0x53574545
.data4	0x5020203A
.data4	0x0
_260:
.data4	0x20202054
.data4	0x2E412E00
_261:
.data4	0x44495350
.data4	0x4C41593A
.data4	0x0
_263:
.data4	0x562F4449
.data4	0x56000000
_264:
.data4	0x4C415445
.data4	0x4E434945
.data4	0x533A0000
_265:
.data4	0x6D730000
_268:
.data4	0x81202D20
.data4	0x83000000
_269:
.data4	0x83202D20
.data4	0x85000000
_270:
.data4	0x81202D20
.data4	0x85000000
_272:
.data4	0x414D504C
.data4	0x49545544
.data4	0x45533A00
_273:
.data4	0x75560000
_274:
.data4	0x2D000000
_276:
.data4	0x5354494D
.data4	0x20202020
.data4	0x203A0000
_277:
.data4	0x20202054
.data4	0x2E412E00
_278:
.data4	0x4D41534B
.data4	0x20202020
.data4	0x203A0000
_279:
.data4	0x2020204F
.data4	0x46460000
_280:
.data4	0x20202054
.data4	0x2E412E00
_281:
.data4	0x46524551
.data4	0x20202020
.data4	0x203A0000
_282:
.data4	0x2020434C
.data4	0x49434B00
_283:
.data4	0x20202054
.data4	0x2E412E00
_284:
.data4	0x504F4C41
.data4	0x52495459
.data4	0x203A0000
_285:
.data4	0x202B0000
_286:
.data4	0x202D0000
_287:
.data4	0x414C5400
_289:
.data4	0x542E412E
.data4	0x0
_290:
.data4	0x4C2F5220
.data4	0x45415220
.data4	0x203A0000
_291:
.data4	0x204C0000
_292:
.data4	0x20520000
_293:
.data4	0x542E412E
.data4	0x0
_294:
.data4	0x52454A45
.data4	0x43545320
.data4	0x203A0000
_295:
.data4	0x20202054
.data4	0x2E412E00
_296:
.data4	0x4D414453
.data4	0x454E2020
.data4	0x41554449
.data4	0x4F535441
.data4	0x52000000
.sect	.text
