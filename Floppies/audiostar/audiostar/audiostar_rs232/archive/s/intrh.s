#include "assdef.h"
#include "ass6522.h"
#include "ass6840.h"
#include "6551.ah"
#include "itf.ah"
!************************************************************************
!*									*
!*	Interrupt service routines					*
!*									*
!************************************************************************
	.sect	.text
	.define	_intprio,intr1h,intr2h,_intdsp,_smplh,_setslowsample
	.define	_setfastsample,_movesmplh,intr4h,intr6h
	.extern	ovlflg

intr1h:	rte			!not used


intr2h:
	movem.l	d0-d7/a0-a6,-(sp)
	bsr	_aciaintr	!computer interface interrupt
	movem.l	(sp)+,d0-d7/a0-a6
	rte

! Interrupt levels 4 and 6 are both caused by a VIA-interrupt.
! Interrupt on level 6 occurs if VIA- and ACIA-interrupt are active
! at the same time. It is handled as a level 4 interrupt. When
! the VIA-intr. has been serviced, the interrupt drops to level 2. This
! level 2 interrupt is handled after return from the level 6 exception.

intr4h:	move.w	#0x2600,sr	!level 6, so that intf. intr. will not
				!cause a new level 6 intr.
	jmp	intr6h

	.sect	.bss		!interrupt handler will be moved to RAM and
	.align	2		!execute from there

intr6h:	.space	6		!instruction and appropriate handler address
	.align	2		! dispatcher or sample handler) patched in.
	.sect	.text

_intdsp:move.w	d0,-(sp)
	move.b	VIAADDR+IFLAGREG,d0	!interrupt dispatcher (only used when
	and.b	VIAADDR+IENAREG,d0	! sweep inactive and in slow sampling
	move.b	d0,iflags		! modes)
	move.w	(sp)+,d0
	btst	#SAMPIBIT,iflags	!sample interrupt?
	beq	tstri
	jmp	_smplh
tstri:	btst	#TRINTIBIT,iflags	!internal trigger interrupt?
	bne	trinth
	btst	#TREXTIBIT,iflags	!external trigger interrupt?
	bne	trexth
	btst	#FSCANIBIT,iflags	!front scan interrupt?
	bne	fronth
	rte				!unidentified interrupt

	.sect	.bss
iflags:	.space	1
	.align	2
	.sect	.text


_movesmplh:			!move sampling handler to RAM
	movem.l	a0/a1/d0,-(sp)
	move.l	#smpex-_smphsrc+2-1,d0
	move.l	#_smphsrc,a0
	move.l	#_smplh,a1
movelp:	move.b	0(a0,d0.l),0(a1,d0.l)
	dbf	d0,movelp
	movem.l	(sp)+,a0/a1/d0
	rts


	.sect	.data		!fast sample handler will be moved to RAM
	.align	2		! and execute from there
_smphsrc:
	move.b	#RESFLAG+SAMPINT,VIAADDR+IFLAGREG !clear intr flag
	move.w	d0,-(sp)
	move.w	LATCH2ADDR,d0	!get sample
	move.w	d0,_i2store.l	!put sample in input store (can also be
				! i1store)
	add.w	#2,stosmp+4.l	!dest addr of previous instr. modified in place
	cmp.b	#50,stosmp+5.l	!1st 10% of sweep?
	bls	updcnt		! then skip overload test (relative,pos.indep.)
	add.b	#1,d0		!shift 00, ff to 01, 00
	cmp.b	#1,d0
	bhi	tstov2		!if >01: no overload on channel 2
	st	ovlflg+1.l	!indicate overload on channel 2
tstov2:	add.w	#0x100,d0
	cmp.w	#0x200,d0	!if 00.. or 01..: overload on channel 1
	bcc	updcnt
	st	ovlflg.l
updcnt:	move.w	(sp)+,d0
	sub.w	#1,smpcnt.l	!update sample counter
	bne	smpex		!if sweep not full, exit (relative, pos.indep.)
	jmp	endswp		!else stop sweep
smpex:	rte

	.align	2

	.sect	.bss
	.align	2
_smplh:				!dummy code repeated in RAM to reserve space
				! and create labels

	move.b	#RESFLAG+SAMPINT,VIAADDR+IFLAGREG !clear intr flag
	move.w	d0,-(sp)
	move.w	LATCH2ADDR,d0	!get sample
stosmp:	move.w	d0,0.l		!put sample in input store (dummy)
	add.w	#2,stosmp+4.l	!dest addr of previous instr. modified in place
	cmp.b	#50,stosmp+5.l	!1st 10% of sweep?
	bls	updcn2		! then skip overload test (relative,pos.indep.)
	add.b	#1,d0		!shift 00, ff to 01, 00
	cmp.b	#1,d0
	bhi	tsto2		!if >01: no overload on channel 2
	st	ovlflg+1.l	!indicate overload on channel 2
tsto2:	add.w	#0x100,d0
	cmp.w	#0x200,d0	!if 00.. or 01..: overload on channel 1
	bcc	updcn2
	st	ovlflg.l
updcn2:	move.w	(sp)+,d0
	sub.w	#1,smpcnt.l	!update sample counter
	bne	smpexi		!if sweep not full, exit (relative, pos.indep.)
	jmp	endswp		!else stop sweep
smpexi:	rte
	.align	2
	.sect	.text


endswp:	movem.l	a0/a1,-(sp)
	move.l	#VIAADDR+IENAREG,a0
	move.l	#_ienaflags,a1
	bclr	#SAMPIBIT,(a1)
	move.b	#RESFLAG+SAMPINT,(a0)			!disable sampling
	bsr	_setslowsample				!set intr vector
	bset	#FSCANIBIT,(a1)
	move.b	#SETFLAG+FSCANINT,(a0)	!enable front scanning
	move.w	#0b0010000000000000,sr	!priority to 0
	cmp.b	#ACQUISITION,_mainstate+3 !trigger reenabling in ACQ only
	bne	smpl01
	cmp.b	#INTERNAL,_trigsource+3	!internal or external triggering?
	bne	enaext
	bset	#TRINTIBIT,(a1)
	move.b	#SETFLAG+TRINTINT,(a0)	!enable internal trig
	bra	smpl01
enaext:	bset	#TREXTIBIT,(a1)
	move.b	#SETFLAG+TREXTINT,(a0)	!enable external trig
smpl01:	cmp.b	#CLICK,_typestim+3	!if tone, input buffer ok
	bne	runtst
	cmp.l	#20000,_analtime	!if slow sampling, input buffer ok
	bhi	runtst
	move.l	#_i1store,a0		!point to buffer just updated
	tst.b	_iselect+3
	bne	s01toi
	move.l	#_i2store,a0
s01toi:	move.w	smpl0,(a0)		!in 10ms and 20ms, add 1st sample
	tst.b	ana10ms
	beq	runtst
	move.w	smpl1,2(a0)		!in 10ms, add 2nd sample
runtst:	cmp.b	#RUN,_acqstate+3	!if RUN, average
	beq	av
	bsr	tstovl			!else do overload test only
	bra	iupdat
av:	bsr	averag
iupdat:	tst.b	_iselect+3	!which input store was filled?
	beq	updat2
	st	_i1updated+3	!indicate input buffer updated to screen
	bra	endsex		! routines
updat2:	st	_i2updated+3
endsex:	movem.l	(sp)+,a0/a1
	clr.w	_sweepactive+2	!indicate sweep is over (enabling the trigger
	rte			! servers to start a new sweep if limit not
				! reached)


fronth:	move.l	a0,-(sp)
	move.l	#VIAADDR,a0
	move.b	#RESFLAG+FSCANINT,IENAREG(a0)	!disable front scan
							! interrupt
	move.b	#255,T2LCOUNT(a0)	!reload timer,clear interrupt
	move.b	#90,T2HCOUNT(a0)
	move.w	#0b0010000000000000,sr	!priority to 0
	bsr	_frscan
	move.b	_ienaflags,-(sp)		!enables back to global setting
	add.b	#SETFLAG,(sp)
	move.b	(sp)+,IENAREG(a0)	!reenable interrupt
	move.l	(sp)+,a0
	rte


trinth:	movem.l	a0/a1/d0/d1,-(sp)
	move.l	#VIAADDR,a0
	move.b	#RESFLAG+FSCANINT,IENAREG(a0) !disable frontscan
						  ! temporarily
	move.b	#TRINTINT,IFLAGREG(a0)	!clear interrupt
trhnd2:	tst.b	_sweepactive+3		!if sweep not active, start 1st con-
	bne	sprio0			! version now (only used for click)
	move.w	LATCH2ADDR,-4(sp)	!dummy ADC-read to start conversion
sprio0:	move.w	#0b0010000000000000,sr	!priority to 0 (may be interrupted by
					! sample intr)
	cmp.b	#ALTPOL,_fropolarity+3	!alternating stim polarity?
	beq	rvstim			!if so, go reverse stim
	tst.b	_sweepena+3		!sweep enabled?
	beq	trinte			!exit if not
	tst.b	_sweeppause+3		!sweep paused?
	bne	trinte			!exit if so
	tst.b	_sweepactive+3		!start sweep if not yet active
	bne	trinte			! and sweep limit not reached
	bsr	starts
	bra	trinte

rvstim:	cmp.b	#CLICK,_typestim+3	!click or tone stimulus?
	bne	rvtone
	bsr	acstrt			!start sweep if pol. ok and sweep on
	bsr	wclick			!wait till current click is over
	bsr	revpol			!reverse polarity for next click
	bra	trinte
rvtone:	bsr	revpol			!reverse polarity of current tone
	bsr	acstrt			!start sweep if pol. ok and sweep on
trinte:	move.b	_ienaflags,d0		!enables back to global setting
	add.b	#SETFLAG,d0
	move.b	d0,IENAREG(a0)
	tst.b	fasts			!fast sampling started?
	beq	trine1			!if not, exit
	tst.b	ana10ms			!if 10ms, wait for sweep to end
	beq	trine1
! When a 10ms sweep is started, we can't resume normal activities be-
! cause of the short interrupt latency that is required in this case.
! The only thing we can (and must) do is to put any character received
! via the computer interface in the receive buffer, deferring its in-
! terpretation until after the sweep. We must do this because other-
! wise a receiver overrun can occur, which is not acceptable. The re-
! ceiver is polled and serviced by use of a selected series of in-
! structions with short execution times so that the latency of the
! sample interrupt is minimized.
	lea	ACIAADDR,a0
	move.l	_rxbufwp,a1		!receive buffer write pointer
	move.b	#CMDFIX|RxIDIS|TxIDIS,ACIA_CMD(a0) !disable ACIA intrs.
	move.w	#0x2000,sr		!allow sample interrupts
wtlp:	tst.b	fasts			!fast sweep over?
	beq	trine2			!if so, exit
	move.b	ACIA_SR(a0),d1
	btst	#PARERRBIT,d1		!parity error?
	beq	frmtst
	st	_itferr
frmtst:	btst	#FRMERRBIT,d1		!framing error?
	beq	itftst
	st	_itferr
itftst:	cmp.b	#ITFCLOSED,_itfstate+3
	beq	drftst			!skip DSR-test if interface closed
dsrtst:	btst	#RxDSRBIT,d1		!DSR-error?
	beq	drftst
	st	_itferr
drftst:	btst	#RxDRFBIT,d1		!character received?
	beq	wtlp
	move.b	ACIA_RDR(a0),d0		!received char
	cmp.b	#XOFF,d0
	bne	tstxon
	move.b	#1,_xoff
	bra	tstbuf
tstxon:	cmp.b	#XON,d0
	bne	tstbuf
	clr.b	_xoff
tstbuf:	move.l	_rxbufrp,d1		!receive buffer read pointer
        cmp.l	#_itfrxbuf+RxBUFLEN-1,a1 !write pointer at end of buffer?
	beq	endbuf			!branch if at end
	sub.l	a1,d1			!compare pointers
	cmp.l	#1,d1			!buffer full?
	bne	wrxbuf			!branch if not
	st	_itferr			!signal error
	bra	wtlp
endbuf:	cmp.l	#_itfrxbuf,d1		!buffer full?
	bne	wrxbuf			!branch if not
	st	_itferr
	bra	wtlp
wrxbuf:	move.b	d0,(a1)+		!put received char in buffer
	cmp.l	#_itfrxbuf+RxBUFLEN,a1	!pointing past end of buffer?
	bne	wtlp			!branch if not
	lea	_itfrxbuf,a1		!point to begin of buffer
	bra	wtlp
trine2:	move.l	a1,_rxbufwp		!save current position
	move.b	#CMDFIX|RxIENA|TxIDIS,d0 !reenable rx-interrupt
	cmp.b	#NOTRDY,_txstate+3	!and tx-interrupt if necessary
	bne	trine3
	move.b	#CMDFIX|RxIENA|TxIENA,d0
trine3:	move.b	d0,ACIA_CMD(a0)
	tst.b	_itferr
	beq	trine1
	bsr	_itferror
trine1:	movem.l	(sp)+,a0/a1/d0/d1
	rte

acstrt:	tst.b	_sweepena+3		!sweep enabled?
	beq	cstexi			!exit if not
	tst.b	_sweepactive+3		!start sweep if not active yet and
	bne	cstexi			! if polarity is right
	cmp.b	#RUN,_acqstate+3	!if not RUN, start no matter what pol.
	bne	astart
	move.b	_swpspol+3,d0		!current polarity right?
	cmp.b	_curpol+3,d0
	bne	cstexi
astart:	bsr	starts
cstexi:	rts

!1st sample-read on timer interrupt can only be done some 80us after begin
!of click-stimulus, because of administration overhead in the trigger server.
!Therefore, in order to obtain a more accurate timing, in fast sampling modes
!with click-stimulus the first 1 or 2 samples are read by the trigger server
!(software timing of server instructions) and stored separately. After the
!end of the sweep, these samples are inserted in the appropriate input buffer.

starts:	
	move.b	#RESFLAG+FSCANINT+TRINTINT+TREXTINT,IENAREG(a0)
					!disable all interrupts
	clr.w	ovlflg			!clear overload flags
	clr.b	ana10ms			!clear 10ms flag
	cmp.l	#20000,_analtime	!if slow sampling, branch
	bhi	sslow
	beq	clrien
	st	ana10ms			!if 10ms, set flag
clrien:	clr.b	_ienaflags
	bsr	_setfastsample		!set interrupt vector
	bra	tdsact
sslow:	bsr	_setslowsample
	move.b	_ienaflags,-(sp)		!enables back to previous setting
	add.b	#SETFLAG,(sp)
	move.b	(sp)+,IENAREG(a0)
tdsact:	move.w	LATCH2ADDR,smpl0	!time now is appr. 40us, read sample
					!taken at t=0 in trinth prolog and
					!start new conversion.
					!sample now read is only used in 10ms
					!and 20ms.
	move.l	#_iselect+3,a1
	move.b	_i2updated+3,d0
	tst.b	_i1updated+3		!if display active and both input
	beq	tstup2			! buffers updated, stick to current
	tst.b	d0			! input buffer (other one being copied)
	beq	swtoun			!if 1 buffer updated, go fill unupdated
	tst.b	_dsplactive+3		!if 0 buffers updated, go fill i2store
	bne	selbuf			!if 2 buffers updated, display not
	not.b	(a1)			!active, toggle buffer switch
tstup2:	tst.b	d0
	bne	swtoun
	clr.b	(a1)
	bra	selbuf
swtoun:	move.b	d0,(a1)			!switch to unupdated input store
selbuf:	tst.b	(a1)
	lea	stosmp+2,a1	!(doesn't affect flags)
	beq	selin2
	move.l	#_i1store,(a1)	!initialize sample pointer
	bra	inicnt
selin2:	move.l	#_i2store,(a1)
inicnt:	move.w	#SMPSWP,d0		!initialize sample count
	cmp.b	#CLICK,_typestim+3	!if tone, pointers are ok, wait for
	bne	sprio7			! stim
	cmp.l	#20000,_analtime	!if slow sampling, start now
	bhi	inismp
	add.l	#2,(a1)			!in 10ms and 20ms: 1st sample already
	sub.w	#1,d0			! taken (i.e. before timer interrupt)
	tst.b	ana10ms			!in 10ms: 2nd sample going to be taken
	beq	inismp			! before timer interrupt
	add.l	#2,(a1)
	sub.w	#1,d0
	bra	inismp
sprio7:	move.w	#0b0010011100000000,sr	!priority to 7
wttone:	btst	#2,INNHREGA(a0)		!wait for sinus high (may already be
	beq	wttone			! the case, depending on delays/freq)
wtton2:	btst	#2,INNHREGA(a0)		!wait for sinus low (start of stim)
	bne	wtton2
inismp:	move.w	d0,smpcnt
	move.b	#1,_sweepactive+3	!indicate that sweep has started
	move.b	T1HLATCH(a0),T1HCOUNT(a0)	!start sample timer
	move.b	#RESFLAG+SAMPINT,IFLAGREG(a0)	!**** reset any pending sample intr.
	bset	#SAMPIBIT,_ienaflags
	move.b	#SETFLAG+SAMPINT,IENAREG(a0)	!enable sample intr
	move.w	LATCH2ADDR,smpl1	!time now is appr. 80us. read sample
	rts				!taken at t=40us (only used in 10ms
					!click) and start new conversion.
					!From now on, samples are read on
					!timer interrupt.

revpol:	move.w	_stimword,d0	!reverse stimulus polarity
	bchg	#POLBIT,d0
	move.w	d0,_stimword
	move.w	d0,LATCH1ADDR
	move.l	#_curpol+3,a1
	cmp.b	#POSITIVE,(a1)
	bne	rvtpos
	move.b	#NEGATIVE,(a1)
	bra	revpex
rvtpos:	move.b	#POSITIVE,(a1)
revpex:	rts

CLDEL	=	66
wclick:	move.w	#CLDEL,d0
sublp:	sub.w	#1,d0
	bne	sublp
	rts


trexth:	movem.l	a0/a1/d0/d1,-(sp)
	move.l	#VIAADDR,a0
	move.b	#RESFLAG+FSCANINT,IENAREG(a0) !disable frontscan
						  ! temporarily
	move.b	#TREXTINT,IFLAGREG(a0) !clear interrupt
	jmp	trhnd2		!rest same as for internal trig


_intprio:
	move.l	d1,-(sp)
	move.l	8(sp),d1	!new priority
	lsl.w	#8,d1		!shift in place
	and.w	#0x0700,d1	!all but priority to 0
	move	sr,d0		!get status register
	move.w	d0,-(sp)	!save it
	and.w	#0xf8ff,d0	!interrupt mask to 000
	or.w	d1,d0		!new status word
	move	d0,sr		!transfer to status register
	clr.l	d0
	move.w	(sp)+,d0	!old status
	and.w	#0x700,d0	!all but prio to 0
	lsr.w	#8,d0		!shift prio to lsb for return value
	move.l	(sp)+,d1
	rts


_setfastsample:				!set int vector for fast sampling
	move.w	jump,intr6h		!place jump instruction
	move.l	#_smplh,intr6h+2	!set low word of jump address
					!(high word fixed to 0)
	st	fasts
	rts

_setslowsample:				!set int vector for slow or no sampling
	move.w	jump,intr6h		!place jump instruction
	move.l	#_intdsp,intr6h+2	!set low word of jump address
	clr.b	fasts			!(high word fixed to 0)
	rts

	.sect	.data
	.align	2
jump:	jmp	0.l			!jump instruction code, to be placed
					! at level2 interrupt vector
	.sect	.text

	.sect	.bss
	.align	2
smpcnt:	.space	2			!sample count
smpl0:	.space	2			!sample taken at t=0 (click only)
smpl1:	.space	2			!sample taken at t=40us (10ms click
					! only)
fasts:	.space	1			!fast sampling indication
ana10ms:
	.space	1			!flag for analysis time 10ms
	.align	2
