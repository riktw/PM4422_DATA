#include "assdef.h"
!************************************************************************
!*									*
!*	Front scanning, debouncing, recoding, serializing		*
!*									*
!************************************************************************

	.extern	_inrdptr,_inwrptr,_inbuf,_print,_scancount,_leddipword
	.extern _autrep,_ledon,_ledoff
	.extern _scanoff

	.define	_scanini,_frscan
	.define	_keypr,_wrswi,_rdswi,_itfscan,_unitscan

	.sect	.text

_scanini:
	movem.l	a0/d0,-(sp)
	move.l	#scanbu,scanpt	!point to 1st entry in scan buffer
	move.l	#_inbuf,_inrdptr
	move.l	#_inbuf,_inwrptr
	clr.l	_swppause2
	move.w	#0xffff,LATCH3ADDR	!deselect front
	clr.w	repdel		!clear auto-repeat delay counter	
	move.l	#7,d0		!last stable setting to all inactive
	lea	lstset,a0
setlp:	move.w	#0xffff,(a0)+
	dbf	d0,setlp
	movem.l	(sp)+,a0/d0
	rts

_frscan:
	movem.l	a0/a1/a2/d0/d1/d2/d3/d4,-(sp)
	add.w	#1,_scancount	!increment scan count (used during startup)
	bsr	ovlled		!overload leds
	move.l	_inrdptr,a0	!points to 1st free entry in buffer
	move.l	_inwrptr,a1	!points to last occupied entry in buffer
	move.l	a0,d0		!pointer compare
	sub.l	a1,d0
	beq	frsca1		!if equal: startup state, buffer empty
	bcc	tstfr1		!branch	if inwrptr<inrdptr (wrptr wraparound)
	add.l	#BUFLEN,d0	!else add buffer length
tstfr1:	cmp.l	#24,d0		!still 24 entries free?
	blt	scanex		!no action if not (write pointer must not
				!overtake read pointer, max # of 2-word
				!entries to store is 5
				!(max # subgroups + cursor repeat))
				!plus one 2-word 'guarding' between wrptr and
				!rdptr
	tst.b	_scanoff	!scanning allowed?
	bne	scanex		!exit if not
frsca1:	move.w	_leddipword,d0	!deactivate DIP-signals
	or.w	#0xc000,d0
	move.w	d0,LATCH2ADDR
	bsr	tstcsr		!test if cursor movement
	lea	lstset,a2	!point to last stable setting
	move.l	scanpt,a0	!pointer to scan instance in scanbuffer
	bsr	wrsbuf		!copy front to scan buffer
	lea	16(a0),a0	!next instance for new scan
	cmp.l	#scanbu+48,a0	!if past buffer, point to begin
	bne	group
	lea	-48(a0),a0
group:	move.l	a0,scanpt	!new scan pointer for next time
	move.l	#0,d0		!front group
groupl:	clr.w	keyflg
	cmp.b	#5,d0		!switch or key group?
	bge	setkfl		!if key group, set flag
	cmp.b	#ON,_print+3	!don't scan switches during print
	beq	nxtgr1
	bra	group2
setkfl:	move.w	#1,keyflg
group2:	lsl.l	#1,d0		!group*2 for word indexing
	move.w	0(a0,d0.l),d1	!get a scan instance
	move.w	0(a2,d0.l),d2	!last stable setting of this group
	eor.w	d1,d2		!test for changes
	beq	nxtgrp		!if not changed, try next group
				!now test wether last 3 scans are equal
	move.w	16(a2,d0.l),d3
	cmp.w	32(a2,d0.l),d3
	bne	nxtgrp		!if not equal, not stable yet
	cmp.w	48(a2,d0.l),d3
	bne	nxtgrp
	move.w	d1,0(a2,d0.l)	!update last stable setting
	lea	poltab,a2	!point to polarity table
	not.w	d1		!change to 1=active
	move.l	d1,d3		!copy new setting word
	or.w	0(a2,d0.l),d3	!set bits to be tested for both polarities
	and.w	d3,d2		!update change word (active edges only)
	move.l	#15,d3		!bit position
fndbit:	btst	d3,d2		!bit changed?
	beq	fndbe		!branch if not changed
	tst.w	keyflg		!key or switch group?
	beq	switch		!handle accordingly
	bsr	keycod
	bra	fndbe
switch:	bsr	swicod
fndbe:	dbf	d3,fndbit	!try next bit
	bra	updwrp		!don't search other groups

nxtgrp:	lsr.l	#1,d0		!unshift group number
nxtgr1:	add.l	#1,d0		!next group if any
	cmp.b	#8,d0
	bne	groupl
	bra	scanex		!exit with no changes

updwrp:	cmp.l	#_inbuf+BUFLEN,a1	!if past end of buffer, point to begin
	bne	updwr1
	sub.l	#BUFLEN,a1
updwr1:	move.l	a1,_inwrptr	!update write pointer
scanex:	move.w	#0xffff,LATCH3ADDR	!deselect front
	move.w	_leddipword,LATCH2ADDR	!reinstate DIP-selection
	movem.l	(sp)+,a0/a1/a2/d0/d1/d2/d3/d4
	rts

wrsbuf:	tst.b	_scanitf
	bne	itfwsb

uniwsb:
	move.l	#0,d0		!front group
uwrslp:	st	d3		!address front group
	bclr	d0,d3
	move.b	d3,LATCH3ADDR+1
	move.w	LATCH3ADDR,d1	!get front bits of this group
	lsl.l	#1,d0		!group*2 for word indexing
	move.w	d1,0(a0,d0.l)	!save in scan buffer
	lsr.l	#1,d0		!unshift group number
	add.l	#1,d0		!next group if any
	cmp.b	#8,d0
	bne	uwrslp
	rts

itfwsb:	move.l	a1,-(sp)	!we need a1
	lea	itfctrl,a1
	move.l	#0,d0		!interface control group
iwrslp:	lsl.l	#1,d0
	move.w	0(a1,d0.l),0(a0,d0.l)	!save in scan buffer
	lsr.l	#1,d0
	add.l	#1,d0
	cmp.b	#8,d0
	bne	iwrslp
	move.l	(sp)+,a1
	rts

swicod:	lsr.l	#1,d0		!front group
	clr.b	d4		!row count in allocation table
	lea	alloct,a0	!point to allocation table
tstptr:	cmp.b	d0,d4		!pointing to correct row?
	beq	ptrok		!branch if so
scanff:	cmp.b	#0xff,(a0)+	!search for end of row
	bne	scanff
	add.b	#1,d4		!increment row#
	bra	tstptr
ptrok:	clr.l	d4		!subgroup#
tstsgr:	cmp.b	(a0),d3		!changed bit in subgroup currently pointed to?
	bge	fndsgr		!branch if so
	add.l	#1,d4		!increment subgroup#
	add.l	#2,a0		!point to next subgroup
	bra	tstsgr
fndsgr:	lea	typtab,a2	!point to subgroup type address table
	lsl.l	#2,d0		!frontgroup*4 for indexing
	move.l	0(a2,d0.l),a2	!point to type table of current front group
	lsr.l	#1,d0		!frontgroup*2 needed outside
	lsl.l	#1,d4		!subgroup*2 for indexing
	add.l	d4,a2		!point to type of changed subgroup
	sub.b	(a0),d3		!changed bit relative to start of subgroup
	move.b	d3,-(sp)	!save for later
	move.w	d1,d4		!copy input word
	move.b	1(a0),d3	!end bit in group of changed subgroup
	neg.b	d3		!shift end bit to MSB
	add.b	#15,d3
	lsl.w	d3,d4
	add.b	(a0),d3		!add start bit in group of changed subgroup
	lsr.w	d3,d4		!shift changed subgroup to bit 0, shifting 0
				!in higher order positions
	cmp.l	#_inbuf+BUFLEN,a1	!if past end of buffer, point to begin
	bne	swwbuf
	sub.l	#BUFLEN,a1
swwbuf:	move.b	(a2)+,(a1)+	!subgroup type in buffer
	move.b	(a2)+,(a1)+
	move.b	(sp)+,(a1)+	!changed rel. bit# in buffer
	move.b	d4,(a1)+	!low order byte of subgroup setting in buffer
				!(used for switches with 'all inactive' pos.)
	move.b	(a0),d3		!start bit of this group, force searching next
				!group after return
	move.l	#1,_swppause2
	rts

keycod:	move.l	d0,d4		!front group*2
	sub.l	#10,d4		!remove bias
	lsl.l	#3,d4		!keygroup*16 for indexing
	lea	keytab,a2
	add.l	d3,a2		!offset by active bit position
	move.b	0(a2,d4.l),d4	!get key code
	cmp.l	#_inbuf+BUFLEN,a1	!if past end of buffer, point to begin
	bne	kywbuf
	sub.l	#BUFLEN,a1
kywbuf:	move.b	#KEYPRESSED,(a1)	!store type in buffer
	cmp.b	#LEFTCURSORKEY,d4	!change if cursor key
	beq	miscel
	cmp.b	#RIGHTCURSORKEY,d4
	bne	skipm
miscel:	move.b	#MISCELCOMMAND,(a1)
skipm:	add.l	#1,a1
	move.b	d4,(a1)+		!store key code in buffer
	add.l	#2,a1			!no data
	move.l	#1,_swppause2
	rts

tstcsr:	tst.b	_scanitf
	bne	itstcs
	move.b	#0b11011111,LATCH3ADDR+1	!select group 5
	move.w	LATCH3ADDR,d0	!get group setting
	bra	tstcs2
itstcs:	move.w	itfctrl+2*5,d0
tstcs2:	move.b	#9,d1
	move.b	#LEFTCURSORKEY,d2
	btst	d1,d0		!cursor left?
	beq	csract
	add.b	#1,d1
	move.b	#RIGHTCURSORKEY,d2
	btst	d1,d0		!cursor right?
	beq	csract
	clr.l	_autrep		!clear auto-repeat
	clr.w	repdel		!clear repeat delay counter
	rts
csract:	cmp.w	#REPDEL,repdel	!auto-repeat delay reached?
	bne	delinc		!if not: increment delay counter
	move.l	#1,_autrep	!enter auto_repeat
	move.b	#MISCELCOMMAND,(a1)+	!enter cursor movement in buffer
	move.b	d2,(a1)+
	add.l	#2,a1		!no data
	cmp.l	#_inbuf+BUFLEN,a1	!if past end of buffer, point to begin
	bne	updwr2
	sub.l	#BUFLEN,a1
updwr2:	move.l	a1,_inwrptr	!update write pointer
	move.l	#1,_swppause2
	rts
delinc:	add.w	#1,repdel
	rts


	.extern	ovrlod
ovlled:	
	tst.b	ovrlod		!overload on channel 1?
	beq	ovl2		!jump if not
	move.l	#OVRLD1LED,-(sp) !overload led 1 on
	bsr	_ledon
	add.l	#4,sp
	move.b	#OVLMAX,ovl1tm	!initialize led_on timer
	clr.b	ovrlod		!reset overload indication
ovl2:	tst.b	ovrlod+1	!overload on channel 2?
	beq	tsttm1		!test timers if not
	move.l	#OVRLD2LED,-(sp) !overload led 2 on
	bsr	_ledon
	add.l	#4,sp
	move.b	#OVLMAX,ovl2tm	!initialize timer
	clr.b	ovrlod+1	!reset overload indication
tsttm1:	tst.b	ovl1tm		!timer 1 running?
	beq	tsttm2		!if not: test timer 2
	sub.b	#1,ovl1tm	!decrement timer
	bne	tsttm2		!jump if not run out
	move.l	#OVRLD1LED,-(sp) !overload led 1 off
	bsr	_ledoff
	add.l	#4,sp
tsttm2:	tst.b	ovl2tm		!same procedure for overload led 2
	beq	ovlexi
	sub.b	#1,ovl2tm
	bne	ovlexi
	move.l	#OVRLD2LED,-(sp)
	bsr	_ledoff
	add.l	#4,sp
ovlexi:	rts	


	.sect	.bss
	.align	2
scanpt:	.space	4
keyflg:	.space	2
repdel:	.space	2
lstset:	.space	16		!last stable setting of each group
scanbu:	.space	48		!last 3 scan instances	

ovl1tm:	.space	1
ovl2tm:	.space	1

	.align	2

	.sect	.data
	.align	2
poltab:	.data2	0b0000000011000000	!flags for bits to be tested for both
	.data2	0b0000000011000000	! polarities. 0=test for low only,
	.data2	0			! 1=test for low and high
	.data2	0b0011111111111111
	.data2	0b0000000011110001
	.data2	0
	.data2	0
	.data2	0

typtab:	.data4	gr0typ,gr1typ,gr2typ,gr3typ,gr4typ

		!recoding table
!group 0

gr0typ:
	.data1	PARAMSETTING,SENS2SWITCH
	.data1	PARAMSETTING,INPUTCHANNELSWITCH
	.data1	PARAMSETTING,SENS1SWITCH

!group 1

gr1typ:
	.data1	PARAMSETTING,ACQMODESWITCH
	.data1	MISCELCOMMAND,INPUTAVSWITCH
	.data1	MISCELCOMMAND,OVERLOADREJSWITCH
	.data1	MISCELCOMMAND,DSPLAYGAINSWITCH

!group 2

gr2typ:	.data1	PARAMSETTING,STIMLEVELSWITCH

!group 3

gr3typ:
	.data1	PARAMSETTING,MASKLEVELSWITCH
	.data1	PARAMSETTING,REPRATESWITCH

!group 4

gr4typ:
	.data1	PARAMSETTING,FREQUENCYSWITCH
	.data1	PARAMSETTING,STIMTYPESWITCH
	.data1	PARAMSETTING,STIMPOLARITYSWITCH
	.data1	PARAMSETTING,STIMCHANNELSWITCH

!bit allocation in setting groups: start bits and end bits
!group 0
SENS1B	=	0
SENS1E	=	5
ICHANB	=	6
ICHANE	=	7
SENS2B	=	8
SENS2E	=	13

!group 1
GAINB	=	0
GAINE	=	5
OVLRB	=	6
OVLRE	=	6
DSPMODB	=	7
DSPMODE	=	7
ACQMODB	=	8
ACQMODE	=	11

!group 2
STIMLB	=	0
STIMLE	=	11

!group 3
REPRB	=	0
REPRE	=	7
MASKB	=	8
MASKE	=	13

!group 4
STIMCHB	=	0
STIMCHE	=	0
STIMPOB	=	4
STIMPOE	=	5
STIMTYB	=	6
STIMTYE	=	7
FREQB	=	8
FREQE	=	13

!start/end bits of switches in front groups (from high to low)
alloct:	.data1	SENS2B,SENS2E,ICHANB,ICHANE,SENS1B,SENS1E,0xff
	.data1	ACQMODB,ACQMODE,DSPMODB,DSPMODE,OVLRB,OVLRE,GAINB,GAINE,0xff
	.data1	STIMLB,STIMLE,0xff
	.data1	MASKB,MASKE,REPRB,REPRE,0xff
	.data1	FREQB,FREQE,STIMTYB,STIMTYE,STIMPOB,STIMPOE
	.data1	STIMCHB,STIMCHE,0xff
	.data1	0,0xff
	.data1	0,0xff
	.data1	0,0xff

EMPTY	=	0xff

keytab:	.data1	STORE1KEY,STORE2KEY,STORE3KEY,STORE4KEY,ERASEKEY,EMPTY,ALTAVKEY
	.data1	DIRAVKEY,MARKERKEY,LEFTCURSORKEY,RIGHTCURSORKEY,STIMKEY,EMPTY
	.data1	RUNSTOPKEY,EMPTY,EMPTY

	.data1	NUMKEY1,NUMKEY2,NUMKEY3,NUMKEY4,NUMKEY5,NUMKEY6,NUMKEY7,NUMKEY8
	.data1	NUMKEY9,NUMKEY0,PNKEY,DTKEY,EMPTY,EMPTY,EMPTY,EMPTY

	.data1	EMPTY,ANALKEY,TRACE4KEY,EMPTY,ADDITIONKEY,SUPERIMPKEY,EMPTY
	.data1	SUBTRACTIONKEY,NORMALIZEKEY,DIRECTIONKEY,EMPTY,RESTOREKEY
	.data1	PFEEDKEY,PRINTOUTKEY,EMPTY,EMPTY

	.align	2

	.sect	.text

_keypr:	move.l	4(sp),d0	!+ or - (key number + 1)
	st	pshflg		!assume: push
	tst.l	d0
	bge	kpr2
	clr.b	pshflg		!if number<0: release
	neg.l	d0		!make number positive
kpr2:	sub.l	#1,d0		!true key number
	move.l	d0,d1
	lsr.l	#4,d1
	add.l	#5,d1		!group
	lsl.l	#1,d1		!*2 for word indexing
	and.l	#0xf,d0		!bit offset of key in group
	lea	itfctrl,a0
	move.w	0(a0,d1.l),d2	!get group
	tst.b	pshflg		!push or release?
	beq	krel
	bclr	d0,d2		!push: set bit to 0
	bra	kprexi
krel:	bset	d0,d2		!release: set bit to 1
kprexi:	move.w	d2,0(a0,d1.l)	!and write it back
	rts

	.sect	.data
!switch recoding table. Recodes intermediate switch codes to internal
!codes. Internal codes are related to position of the switch in the
!switch bit fields.
!DIP-switches are handled elsewhere.
!Intermediate switch codes are generated by C-functions from the
!interface array number and element number.
!Interface writes to locations corresponding with keys are
!translated into the appropriate key presses by C-functions.
!Table entries filled with 0xff are not used.

!Flag bits
LEVER	=	32	!indicates lever switch, not rotary
LEVBIT	=	5
LEVER3	=	64	!3-way lever switch, not 2-way
LEV3BIT	=	6
SPECROT	=	128	!special rotary: leftmost position all bits inactive
SROTBIT	=	7

swcode:
!		sens1,sens2,,,,,channel,,
	.data1	2,0,0xff,0xff,0xff,0xff,1+LEVER+LEVER3,0xff
!		,,reprate,,autorej,gain,,mode
	.data1	0xff,0xff,13+SPECROT,0xff,6+LEVER,7,0xff,4
!		stimtype,,side,stimpol,stimlvl,masklvl,,freq
	.data1	17+LEVER+LEVER3,0xff,19+LEVER,18+LEVER+LEVER3,8,12+SPECROT,0xff,16

	.align 2

lv3wtbl:
	.data1	2,3,1
lv3rtbl:
	.data1	0,2,1

	.sect	.text

_rdswi:	clr.b	wswflg		!indicate read, not write
	bra	rwswi

_wrswi:
	st	wswflg
rwswi:	link	a6,#0
	movem.l	d3/d4/d5,-(sp)
	move.l	8(a6),d3	!intermediate switch number
	move.l	12(a6),d4	!switch value
	lea	swcode,a0
	move.b	0(a0,d3.l),d3	!internal switch number
	cmp.b	#0xff,d3	!should not happen (unused)
	beq	swierr
	btst	#SROTBIT,d3
	sne	srotflg
	beq	levtst
	bclr	#SROTBIT,d3
	bra	ggrp
levtst:	btst	#LEVBIT,d3
	sne	tglflg		!lever switch
	bclr	#LEVBIT,d3
	btst	#LEV3BIT,d3	!3-way switch
	sne	lv3flg
	beq	ggrp
	bclr	#LEV3BIT,d3
	and.l	#0x3,d4		!(can only have values 0,1,2)
	lea	lv3wtbl,a1	!recode value for 3-way switch
	add.l	d4,a1
	move.b	(a1),d4
ggrp:	move.l	d3,d0
	lsr.l	#2,d0		!group number
	lea	alloct,a1
alsrch:	tst.l	d0
	beq	algfnd		!found switch group in allocation table
alskip:	cmp.b	#0xff,(a1)+	!group delimiter
	bne	alskip
	sub.l	#1,d0
	bra	alsrch
algfnd:	move.l	d3,d0		!switch number
	and.l	#0x3,d0		!same, relative to group begin
	lsl.l	#1,d0		!*2 for indexing
	add.l	d0,a1
	move.l	#0,d1
	move.l	d1,d5
	move.b	(a1)+,d1	!lowest bit of switch
	move.w	#0xffff,d0
	move.w	d0,d2
	lsl.w	d1,d0		!low part of switch word masked off
	move.b	(a1),d5		!highest bit of switch
	neg.l	d5
	add.l	#15,d5		!16-highest bit-1: #bits to shift
	lsr.w	d5,d2		!high part of switch word masked off
	and.w	d0,d2		!switch mask for reading
	lsr.l	#2,d3		!group
	lsl.l	#1,d3		!group*2
	lea	itfctrl,a0
	add.l	d3,a0		!point to group
	tst.b	wswflg		!read or write?
	beq	rswival		!branch if read
	move.w	d4,d0		!switch value
	tst.b	tglflg
	bne	nswival		!no value conversion for toggle switches
	tst.b	srotflg		!special rotary?
	beq	rot2		!branch if not
	tst.b	d4		!1st position?
	beq	wrpos1		!branch if so
	sub.l	#1,d4		!else decrement position number
	bra	rot2
wrpos1:	move.b	#0xff,d4	!1st position all bits inactive
rot2:	move.w	#0xffff,d0
	cmp.b	#0xff,d4	!0xff for rotary means: all bits inactive
	beq	nswival
	bclr	d4,d0		!convert position number to active bit
nswival:
	lsl.w	d1,d0		!shift new switch bits into place
	and.w	d2,d0		!all but switch bits to 0
	move.w	(a0),d1		!old group value
	not.w	d2
	and.w	d2,d1		!switch bits to 0
	or.w	d0,d1		!or in new switch bits
	move.w	d1,(a0)		!store new group value
	movem.l	(sp)+,d3/d4/d5
	unlk	a6
	rts

rswival:
	move.l	#0,d0
	move.w	(a0),d0		!group value
	tst.b	tglflg		!toggle or rotary switch?
	beq	rotcnv		!branch if rotary
	and.w	d2,d0		!non-switch bits to 0
	lsr.w	d1,d0		!switch bits to low end
	tst.b	lv3flg		!3-way switch?
	beq	rsvwex		!exit if not
	lea	lv3rtbl,a1	!recode read value
	add.l	d0,a1
	move.l	#0,d0
	move.b	(a1),d0
	bra	rsvwex		!no code conversion for toggle switches
rotcnv:	move.l	#0,d3		!becomes switch value
rcnvl:	btst	d1,d0		!test switch bit
	beq	fndabit		!found active bit
	btst	d1,d2		!test mask bit
	beq	notfnd		!end of mask: all bits inactive
	add.l	#1,d3		!new switch value
	add.l	#1,d1		!test next switch and mask bit
	bra	rcnvl
fndabit:
	move.l	d3,d0		!return switch value
	bra	rsrott
notfnd:	move.b	#0xff,d0	!switch value 255
rsrott:	tst.b	srotflg		!rotary with all-bits-inactive position?
	beq	rsvwex		!branch if not
	cmp.b	#0xff,d0	!is this all-bits-inactive position?
	beq	rrpos1		!branch if so
	add.l	#1,d0		!else decrement position number
	bra	rsvwex
rrpos1:	move.l	#0,d0		!all bits inactive is position 0
rsvwex:	movem.l	(sp)+,d3/d4/d5
	unlk	a6
	rts
	
swierr:	.data2	0xffff		!force ffff-emulation exeception


_itfscan:
	lea	lstset,a0	!copy last stable front settings to inter-
	lea	itfctrl,a1	!face control table
	move.l	#3,d0
itfcpy:	move.l	(a0)+,(a1)+
	dbf	d0,itfcpy
	st	_scanitf	!scan interface tables, not front
	bsr	_dipuicpy	!copy unit DIP-switch tables to intf. tables
	move.l	#0,_autrep	!end cursor auto-repeat
	clr.b	_scanoff	!allow scanning again
	rts

_unitscan:
	clr.b	_scanitf
	bsr	_unitdippars	!reset DIP-switch params to unit values
	clr.b	_scanoff
	rts

	.sect	.bss

itfctrl:
	.space	16
pshflg:
	.space	1
wswflg:
	.space	1
tglflg:
	.space	1
srotflg:
	.space	1
lv3flg:
	.space	1
	.align	2
