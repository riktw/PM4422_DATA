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
! General comment
!
! Addition of the computer interface has complicated the interrupt server
! structure considerably. Main causes are:
! 1. We must be able to handle full speed interface reception in all cir-
!    cumstances because we can't flow control the sender and the protocol
!    has no way of indicating to the sender that an overrun occurred.
! 2. While taking in a 10ms-sweep we can't do normal processing because of
!    the short interrupt latency required. This conflicts strongly with
!    requirement 1.
! 3. We can't simply throw away a sweep in which an interface intr. occur-
!    red: data coming in on the interface while it is closed may not in-
!    fluence the behaviour of the machine greatly.
! 4. There is no hardware interrupt level encoding. Each interrupt source
!    controls 1 bit of the interrupt level code. This means that combina-
!    tions of interrupt requests must be dealt with explicitly.
! All this results in a lot of undesirable coupling between the various
! interrupt servers, which doesn't make program reading (or debugging for
! that matter) any easier.

	.sect	.text
	.define	_intprio,intr1h,intr2h,_intdsp,_smplh,_setslowsample
	.define	_setfastsample,_movesmplh,intr4h,intr6h
	.define	_getprio

intr1h:	rte			!not used


intr2h:
	movem.l	d0/d1/d2/a0/a1/a2,-(sp)
	bsr	_aciaintr	!computer interface interrupt
	movem.l	(sp)+,d0/d1/d2/a0/a1/a2
	rte

! Interrupt levels 4 and 6 are both caused by a VIA-interrupt.
! Interrupt on level 6 occurs if VIA- and ACIA-interrupt are active
! at the same time. It is handled as a level 4 interrupt. When
! the VIA-intr. has been serviced, the interrupt drops to level 2. This
! level 2 interrupt is handled after return from the level 6 exception.
! One problem remains: if intr 4 is caused by a sample intr. and an ACIA-
! intr. takes over before level is set to 6, the sample is taken too late.
! Therefore, a sweep is thrown away if this situation occurred.

intr4h:	move.w	#0x2600,sr	!level 6, so that intf. intr. will not
				!cause a new level 6 intr.
	jmp	intr6h

	.sect	.bss		!interrupt handler will be moved to RAM and
	.align	2		!execute from there

intr6h:	.space	6		!instruction and appropriate handler address
	.align	2		! dispatcher or sample handler) patched in.
	.sect	.text

! Sample intr. must be tested first, not so much because of required response
! time (intdsp only used with analysis times >= 100 ms), but to avoid that
! when trigger intr. and sample intr. are active simultaneously the trigger
! server is executed first.
_intdsp:move.l	d0,-(sp)
	move.b	VIAADDR+IFLAGREG,d0	!interrupt dispatcher (only used when
	and.b	VIAADDR+IENAREG,d0	! sweep inactive and in slow sampling
					! modes)
	btst	#SAMPIBIT,d0		!sample interrupt?
	beq	tsttrg
	move.l	(sp)+,d0		!restore d0
	jmp	_smplh
! Note: d0 not restored, must be done in trinth, trexth, fronth
tsttrg:	btst	#TRINTIBIT,d0		!internal trigger interrupt?
	bne	trinth
	btst	#TREXTIBIT,d0		!external trigger interrupt?
	bne	trexth
	btst	#FSCANIBIT,d0		!front scan interrupt?
	bne	fronth
	move.l	(sp)+,d0		!restore d0
	rte				!unidentified interrupt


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
	move.w	LATCH2ADDR.l,_i2store.l	!put sample in input store (can also be
	add.w	#2,stosmp+8.l	!dest addr of previous instr. modified in place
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
stosmp:	move.w	LATCH2ADDR.l,0.l	!put sample in input store (dummy)
	add.w	#2,stosmp+8.l	!dest addr of previous instr. modified in place
	sub.w	#1,smpcnt.l	!update sample counter
	bne	smpexi		!if sweep not full, exit (relative, pos.indep.)
	jmp	endswp		!else stop sweep
smpexi:	rte
	.align	2

	.sect	.text

ovflgs:	movem.l	a0/d0/d1/d2,-(sp)
	lea	_i1store+[SMPSWP/10]*2,a0
	tst.b	_iselect+3
	bne	ovfl2
	lea	_i2store+[SMPSWP/10]*2,a0
ovfl2:	move.l	#[SMPSWP-SMPSWP/5]/2-1,d1
	move.l	#0,d2
ovflp:	move.w	(a0)+,d0
	add.b	#1,d0		!shift 00, ff to 01, 00
	cmp.b	#1,d0
	bhi	ovft2		!if >01: no overload on channel 2
	bset	#1,d2		!indicate overload on channel 2
ovft2:	add.w	#0x100,d0
	cmp.w	#0x200,d0	!if 00.. or 01..: overload on channel 1
	bcc	ovfelp
	bset	#0,d2
ovfelp:	dbf	d1,ovflp
	btst	#0,d2
	beq	ovfs0
	st	ovlflg
ovfs0:	btst	#1,d2
	beq	ovfex
	st	ovlflg+1
ovfex:	movem.l	(sp)+,a0/d0/d1/d2
	rts

endswp10:			!end of a 10ms-sweep. Jumped to from wait loop
	movem.l	a0/a1,-(sp)	!after ACIA events have been replayed.
	move.l	#VIAADDR+IENAREG,a0
	move.l	#_ienaflags,a1
	bra	fswpen

endswp:	movem.l	a0/a1,-(sp)
	move.l	#VIAADDR+IENAREG,a0
	move.l	#_ienaflags,a1
	bclr	#SAMPIBIT,(a1)
	move.b	#RESFLAG+SAMPINT,(a0)			!disable sampling
	bsr	_setslowsample				!set intr vector
	tst.b	wait10ms	!if we were waiting for end of 10ms sweep, we
	bne	endsex2		!must handle end of sweep there.
fswpen:	bset	#FSCANIBIT,(a1)
	move.b	#SETFLAG+FSCANINT,(a0)	!enable front scanning
	cmp.b	#ACQUISITION,_mainstate+3 !trigger reenabling in ACQ only
	bne	smpl01
	cmp.b	#INTERNAL,_trigsource+3	!internal or external triggering?
	bne	enaext
	bset	#TRINTIBIT,(a1)
	move.b	#SETFLAG+TRINTINT,(a0)	!enable internal trig
	bra	smpl01
enaext:	bset	#TREXTIBIT,(a1)
	move.b	#SETFLAG+TREXTINT,(a0)	!enable external trig
smpl01:	tst.b	_anaslow		!if slow sampling, input buffer ok
	bne	runtst
	lea	_i1store,a0		!point to buffer just updated
	tst.b	_iselect+3
	bne	s01toi
	lea	_i2store,a0
! Insertion of programmatcaly taken samples into the sweep
! Conversion of 1st sample started 40 us after start of click, read into
! smpl0. In 10ms and 20 ms the sample that should have been started at t=0
! is faked by using the value of smpl0
s01toi:	move.w	smpl0,(a0)		!in 10ms and 20ms, fake 1st sample
	tst.b	_ana10ms
	beq	ins20
	move.w	smpl0,2(a0)		!in 10ms, add 1st real sample
	move.w	smpl1,4(a0)		!in 10ms, add 2nd sample
	bra	runtst
ins20:	move.w	smpl1,2(a0)		!in 20ms, add 2nd sample
! Averaging and overload test must be performed on prio level 0, because else
! ACIA-intr. latency may become too large, resulting in receiver overrun. On
! the other hand, if the last sample intr. occurred during the service of an
! ACIA-intr, the lowered prio may cause a new ACIA-intr for the same ACIA-
! event that is being served already. To avoid this, the sweep just ended is
! silently thrown away if an ACIA-intr. is being serviced.
runtst:	tst.b	_in_aciaintr
	bne	endsex
! If the possibility exists, that a sample intr. was delayed by an ACIA-intr
! then a sweep is thrown away.
	tst.b	_swabflg
	bne endsex
	move.w	#0x2000,sr		!allow intrs during averaging or
					!overload test
	bsr	ovflgs			!set overload flags
	cmp.b	#RUN,_acqstate+3	!if RUN, average
	beq	av
	bsr	tstovl			!else do overload test only
	bra	iupdat
av:	bsr	averag
iupdat:	tst.b	_iselect+3	!which input store was filled?
	beq	updat2
	st	_i1updated+3	!indicate input buffer updated to screen
	bra	endsex		! routines
updat2:	st	_i2updated+3
endsex:	clr.w	_sweepactive+2	!indicate sweep is over (enabling the trigger
				! servers to start a new sweep if limit not
				! reached)
	clr.b	_swabflg
endsex2:
	movem.l	(sp)+,a0/a1
	rte


fronth:	move.l	a0,-(sp)
	move.l	#VIAADDR,a0
	move.b	#RESFLAG+FSCANINT,IENAREG(a0)	!disable front scan
							! interrupt
	move.b	#255,T2LCOUNT(a0)	!reload timer,clear interrupt
	move.b	#90,T2HCOUNT(a0)
! Frscan must be done with prio 0, because else the ACIA-intr latency may
! become too large, resulting in receiver overrun. On the other hand, if the
! front scan intr. occurred during the service of an ACIA-intr, the lowered
! prio may cause a new ACIA-intr for the same ACIA-event that is being served
! already. To avoid this, the front scan is not performed if an ACIA-intr. is
! being serviced.
	tst.b	_in_aciaintr
	bne	enafi
	move.w	#0x2000,sr		!allow intrs during front scan
	bsr	_frscan
enafi:	move.b	_ienaflags,-(sp)	!enables back to global setting
	add.b	#SETFLAG,(sp)
	move.b	(sp)+,IENAREG(a0)	!reenable interrupt
	move.l	(sp)+,a0
	move.l	(sp)+,d0		!d0 was saved in intdsp
	rte

! No need to save d0: was done in intdsp already
trinth:	movem.l	a0/a1/d1,-(sp)
	move.l	#VIAADDR,a0
	move.b	#RESFLAG+FSCANINT,IENAREG(a0) !disable frontscan temporarily
	move.b	#TRINTINT,IFLAGREG(a0)	!clear interrupt
trhnd2:	tst.b	_sweepactive+3		!if sweep not active, start 1st con-
	bne	sprio3			! version now (only used for click)
! Time: 40 us from start of click
	move.w	LATCH2ADDR,-4(sp)	!dummy ADC-read to start conversion
sprio3:	move.w	#0x2300,sr		!allow VIA-intrs, not ACIA-intrs
	cmp.b	#ALTPOL,_fropolarity+3	!alternating stim polarity?
	beq	rvstim			!if so, go reverse stim
	bsr	sswconds		!test start sweep conditions
	tst.b	d0
	beq	trinte			!branch if sweep start not allowed
	bsr	starts
	bra	trinte

rvstim:	cmp.b	#CLICK,_typestim+3	!click or tone stimulus?
	bne	rvtone
	bsr	acstrt			!start sweep if pol. ok and sweep on
	tst.b	d0			!if a sweep started, this took some
	bne	revclk			!time and click is over now
	bsr	wclick			!wait till current click is over
revclk:	bsr	revpol			!reverse polarity for next click
	bra	trinte
rvtone:	bsr	revpol			!reverse polarity of current tone
	bsr	acstrt			!start sweep if pol. ok and sweep on
trinte:	move.b	_ienaflags,d0		!enables back to global setting
	add.b	#SETFLAG,d0
	move.b	d0,IENAREG(a0)
	tst.b	wait10ms		!was a wait for the end of a 10ms
					!sweep interrupted?
	bne	trine2			!if so, return and let interrupted
					!wait continue
	tst.b	fasts			!fast sampling started?
	beq	trine			!if not, exit
	tst.b	_ana10ms		!if 10ms, wait for sweep to end
	beq	trine
	st	wait10ms		!indicate we're in a wait state
! When a 10ms sweep is started, we can't resume normal activities be-
! cause of the short interrupt latency that is required in this case.
! The only thing we can (and must) do is to put any character received
! via the computer interface in the receive buffer, deferring its in-
! terpretation until after the sweep. We must do this because other-
! wise a receiver overrun can occur, which is not acceptable. The re-
! ceiver is polled and serviced by use of a selected series of in-
! structions with short execution times so that the latency of the
! sample interrupt is minimized.
! The ACIA rx-interrupt stays enabled, but is not acknowledged because
! of processor priority level. This way we need only test the IRQ-bit
! in the ACIA status register to decide if an interface event occurred.
#define	ABUFSZ	60
! Acia buffer size: at 19.2 kBd less than 20 chars can be received du-
! ring a 10ms-sweep. This takes 40 bytes. Some extra for receiving chars
! while replaying.
	lea	ACIAADDR,a0
	move.b	#CMDFIX|RxIENA|TxIDIS,ACIA_CMD(a0) !disable Tx intr.
	move.w	#0x2300,sr		!allow sample interrupts, not acia-
					!interrupts
	lea	aciabuf,a1
	move.l	a1,_aciardptr		!for replay later on
	clr.b	aciaflg
	clr.b	litferr
	clr.l	d0			!acia save count
wtlp:	move.b	ACIA_SR(a0),d1
	btst	#IRQBIT,d1		!RS232-event?
	beq	wtlp2			!if not, test end of sweep
	cmp.b	#ABUFSZ,d0		!buffer full?
	blt	wtsav			!save if not
	st	litferr			!local error flag
	bra	wtlp2			!no save
wtsav:	move.b	d1,(a1)+		!save status
	move.b	ACIA_RDR(a0),(a1)+	!save data
	add.l	#2,d0
	st	aciaflg			!acia replay flag, hold sweeps
wtlp2:	tst.b	fasts			!sweep over?
	bne	wtlp			!if not, keep polling
	tst.b	litferr			!if error occurred: don't replay
	bne	sitfer
	tst.b	aciaflg			!acia data saved?
	beq	endwt			!if not, return
	movem.l	d0/a0/a1,-(sp)		!replay 1 save (don't need to save d1,
					! it may be destroyed)
	bsr	_aciareplay		!(read pointer updated)
	movem.l	(sp)+,d0/a0/a1
	sub.l	#2,d0
	bne	wtlp			!poll while still data saved
	clr.b	aciaflg			!sweeps allowed again
endwt:	cmp.b	#NOTRDY,_txstate+3	!reenable tx-interrupt if necessary
	bne	tsterr
	move.b	#CMDFIX|RxIENA|TxIENA,ACIA_CMD(a0)
tsterr:	tst.b	litferr
	beq	reswtf
sitfer:	clr.b	litferr
	bsr	_itferror
reswtf:	clr.b	wait10ms
! On exit d0 (saved in intdsp) must be restored
	movem.l	(sp)+,a0/a1/d1
	move.l	(sp)+,d0
	move.w	#0x2000,sr
	jmp	endswp10		!do end-of-sweep actions
trine:	movem.l	(sp)+,a0/a1/d1
	move.l	(sp)+,d0
	rte

trine2:	movem.l	(sp)+,a0/a1/d1		!separate to provide breakpoint
	move.l	(sp)+,d0
	rte				!for debugging

	.sect	.bss
	.align	2
aciabuf:
	.space	ABUFSZ
aciaflg:
	.space	1
litferr:
	.space	1
wait10ms:
	.space	1
	.align	2

	.sect	.text
!Acstrt returns 1 in low byte of d0 if it started a sweep, 0 otherwise
	.sect	.text
acstrt:	bsr	sswconds		! test general sweep start conditions
	tst.b	d0
	beq	cstexi
	cmp.b	#RUN,_acqstate+3	!if not RUN, start no matter what pol.
	bne	astart
	move.b	_swpspol+3,d0		!current polarity right?
	cmp.b	_curpol+3,d0
	beq	astart
	move.l	#0,d0
cstexi:	rts
astart:	bsr	starts
	move.l	#1,d0
	rts

! Uses d0 and d1 without saving them!
sswconds:				!test conditions for sweep start
	move.l	#0,d0
	move.l	d0,d1
	tst.b	_sweepena+3		!sweep enabled?
	beq	sswcoe			!exit if not
! Don't start a sweep if an ACIA-intr. is being served. A 10ms sweep polls
! the ACIA, so we want it in a clean state to start with.
	or.b	_in_aciaintr,d1		!ACIA-intr. being serviced?
	or.b	_sweeppause+3,d1	!sweep paused?
	or.b	_swppause2+3,d1		!no sweep if interface command
	or.b	_itfbflg,d1		!no sweep if interface receive buffer
	or.b	aciaflg,d1		!no sweep if acia data waiting
	or.b	_sweepactive+3,d1	!start sweep if not yet active
	or.b	_autrep+3,d1		!auto repeat cursor move
	bne	sswcoe
	move.l	#1,d0
sswcoe:	rts

!1st sample-read on timer interrupt can only be done some 80us after begin
!of click-stimulus, because of administration overhead in the trigger server.
!Therefore, in order to obtain a more accurate timing, in fast sampling modes
!with click-stimulus the first 1 or 2 samples are read by the trigger server
!(software timing of server instructions) and stored separately. After the
!end of the sweep, these samples are inserted in the appropriate input buffer.

starts:	
	move.b	#RESFLAG+FSCANINT+TRINTINT+TREXTINT,IENAREG(a0)
					!disable all interrupts
	tst.b	_anaslow
	bne	sslow
clrien:	clr.b	_ienaflags
	bsr	_setfastsample		!set interrupt vector
	bra	tdsact
sslow:	bsr	_setslowsample
	move.b	_ienaflags,d0		!enables back to previous setting
	add.b	#SETFLAG,d0
	move.b	d0,IENAREG(a0)
! Time: 100 us from start of click (fixed pol.)
!	120 us			   (alt. pol.)
tdsact:	move.w	LATCH2ADDR,smpl0	!time now is appr. 40us, read sample
					!taken at t=0 in trinth prolog and
					!start new conversion.
					!sample now read is only used in 10ms
					!and 20ms.
	move.b	_iselect+3,d1		!(iselect == 0 selects i2store)
	move.b	_i2updated+3,d0
	tst.b	_i1updated+3		!if display active and both input
	beq	tstup2			! buffers updated, stick to current
	tst.b	d0			! input buffer (other one being copied)
	beq	swtoun			!if 1 buffer updated, go fill unupdated
	tst.b	_dsplactive+3		!if 0 buffers updated, go fill i2store
	bne	selbuf			!if 2 buffers updated, display not
	not.b	d1			!active, toggle buffer switch
	bra	selbuf
tstup2:	tst.b	d0
	bne	swtoun
	clr.b	d1
	bra	selbuf
swtoun:	move.b	d0,d1			!switch to unupdated input store
selbuf:	move.b	d1,_iselect+3
	tst.b	d1
	beq	selin2
	move.l	#_i1store+6,d1		!initialize sample pointer (assume
	bra	inicnt			!10 ms sweep (2 samples taken in
selin2:	move.l	#_i2store+6,d1		!trigger server and 1 dummy)
inicnt:	move.w	#SMPSWP-3,d0		!initialize sample count (10 ms)
	tst.b	_ana10ms		!values ok for 10ms sweep
	bne	inismp
	sub.l	#2,d1			!in 20ms sweep, only 1 sample taken in
	add.w	#1,d0			!trigger server and 1 dummy
	tst.b	_ana20ms
	bne	inismp
	sub.l	#4,d1			!for other sweep times all samples
	add.w	#2,d0			!are taken on sample intr.
inismp:	move.b	T1HLATCH(a0),T1HCOUNT(a0)	!start sample timer
	move.b	#RESFLAG+SAMPINT,IFLAGREG(a0)	!**** reset any pending sample intr.
	bset	#SAMPIBIT,_ienaflags
	move.w	d0,smpcnt
	move.l	d1,stosmp+6
	move.b	#1,_sweepactive+3	!indicate that sweep has started
	move.b	#SETFLAG+SAMPINT,IENAREG(a0)	!enable sample intr
! Time: 155 us from start of click (fixed pol.)
!	165 us			   (alt. pol.)
	move.w	LATCH2ADDR,smpl1	!time now is appr. 80us. read sample
					!taken at t=40us (only used in 10ms
					!click) and start new conversion.
					!From now on, samples are read on
					!timer interrupt.
	clr.w	ovlflg			!clear overload flags
	clr.b	_swabflg		!clear abort flag
	rts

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

CLDEL	=	30
wclick:	move.w	#CLDEL,d0
sublp:	sub.w	#1,d0
	bne	sublp
	rts

! No need to save d0: was done in intdsp already
trexth:	movem.l	a0/a1/d1,-(sp)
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

_getprio:			!get interrupt prio level
	move.l	#0,d0
	move.w	sr,d0
	lsr.w	#8,d0		!shift to lsb
	and.b	#0x7,d0		!all but prio to 0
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
	.align	2
