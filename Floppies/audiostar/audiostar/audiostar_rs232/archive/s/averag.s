#include "assdef.h"
#include "ass6522.h"
/************************************************************************/
/*									*/
/*	Rejection, averaging, offset removing and sweep limit test	*/
/*									*/
/************************************************************************/

	.sect	.text
	.define	averag,tstovl
averag:
	movem.l	a0/a1/a2/a3/a4/a5/a6/d0/d1/d2/d3/d4/d5/d6/d7,-(sp)
	bsr	selinp		!point a2 to input store, set ichan
	cmp.b	#DUAL,_inputmode+3	!2-channel input?
	beq	dualav		!branch if so
	cmp.b	#DIRECT,_avmode+3	!direct or alternate averaging?
	beq	dirav		!branch if direct

!alternate averaging (always single channel)
altav:	cmp.b	#LOSTORE,_swpsto+3	!which store must sweep be averaged in?
	bne	altav1		!if 2nd sweep of pair, average both sweeps
	move.l	_loactstore,actsto
	bsr	ovl		!set flag for overload LED, may be set reject
	move.b	reject,srejec	!save reject for later (2nd sweep)
	bne	avexit		!if reject, exit
				!copy 1st sweep of pair to intermediate buffer
	pea	altbuf		!address of intermediate buffer
	move.l	a2,-(sp)	!address of input buffer
	bclr	#0,3(sp)	!adjust address in buffer to word boundary
	bsr	_icopy		!copy input buffer
	add.l	#8,sp
	move.b	#HISTORE,_swpsto+3  !next sweep to high store
	cmp.b	#ALTPOL,_fropolarity+3 !if alternate stimulus polarity:
	bne	avexit
	bchg	#0,_swpspol+3	!toggle required sweep starting polarity
	bra	avexit		!no further actions on 1st sweep of pair

altav1:	move.b	#LOSTORE,_swpsto+3  !next sweep to low store
	cmp.b	#ALTPOL,_fropolarity+3 !if alternate stimulus polarity:
	bne	tstrej
	bchg	#0,_swpspol+3	!toggle required sweep starting polarity
tstrej:	move.l	_hiactstore,actsto
	bsr	ovl		!set flag for overload LED, may be set reject
	tst.b	reject		!if 2nd sweep rejected, exit
	bne	avexit
	tst.b	srejec		!if 1st sweep rejected, exit
	bne	avexit
	move.l	a2,-(sp)	!save pointer to input for 2nd sweep
	lea	altbuf,a2	!pointer to saved 1st sweep
	cmp.b	#I,_frochannel+3	!which channel?
	beq	avswp1
	add.l	#1,a2
avswp1:	bsr	avlo
	move.l	(sp)+,a2	!restore pointer to input for 2nd sweep
goavhi:	bsr	avhi
	bsr	avrupd		!update pointers
	bra	avexit

!dual channel (direct) averaging
dualav:	move.l	_loactstore,actsto
	bsr	ovl		!set flag for overload LED, may be set reject
	move.b	reject,srejec	!save reject lower channel
	add.l	#1,a2		! channel 2
	move.b	#1,ichan
	move.l	_hiactstore,actsto
	bsr	ovl
	tst.b	reject		!if either channel rejected, exit
	bne	avexit
	tst.b	srejec
	bne	avexit
	bsr	avhi		!channel 2 to high active store
	bsr	selinp		!point a2 to input buffer, set ichan
	bsr	avlo		!channel 1 to low active store
	cmp.b	#ALTPOL,_fropolarity+3 !if alternate stimulus polarity:
	bne	dualup
	bchg	#0,_swpspol+3	!toggle required sweep starting polarity
dualup:	bsr	avrupd		!update pointers
	bra	avexit

!single channel direct averaging
dirav:	move.l	_loactstore,actsto
	bsr	ovl		!set flag for overload LED, may be set reject
	tst.b	reject		!sweep rejected?
	bne	avexit		!then exit
	bsr	avlo		!to low (single) active store
	cmp.b	#ALTPOL,_fropolarity+3 !if alternate stimulus polarity:
	bne	dirup
	bchg	#0,_swpspol+3	!toggle required sweep starting polarity
dirup:	bsr	avrupd		!update pointers

avexit:	movem.l	(sp)+,a0/a1/a2/a3/a4/a5/a6/d0/d1/d2/d3/d4/d5/d6/d7
	rts

avlo:	move.l	#0,d0		!offset for pointers
	bra	avlohi

avhi:	move.l	#4,d0		!offset for pointers

avlohi:	lea	_avrptr,a0	!pointer to low av_store to read
	lea	_swprptr,a3	!pointer to low parameters to read
	lea	_sclrptr,a5
	move.l	#_offrptr,d1
	move.l	#_ovfrptr,d2
	tst.b	_avselect+3	!test which av_buffer set should be written
	bne	avwri1
	lea	_av2ptr,a1	!screen handler displays *av1ptr, write to
	lea	_swp2ptr,a4	! *av2ptr
	lea	_scl2ptr,a6
	move.l	#_off2ptr,d3
	move.l	#_ovf2ptr,d4
	bra	setptr
avwri1:	lea	_av1ptr,a1	!screen handler displays *av2ptr, write to
	lea	_swp1ptr,a4	! *av1ptr
	lea	_scl1ptr,a6
	move.l	#_off1ptr,d3
	move.l	#_ovf1ptr,d4

setptr:	move.l	0(a0,d0),a0	!av-store to read
	move.l	0(a3,d0),a3	!sweep count to read
	move.l	0(a5,d0),a5	!store scale to read
	move.l	0(a1,d0),a1	!av-store to write
	move.l	0(a4,d0),a4	!sweep count to write
	move.l	0(a6,d0),a6	!store scale to write
	exg	d0,a0
	move.l	a1,-(sp)	!we need a1
	move.l	0(a0,d1.l),a1	!ptr to offset of av-store to read
	move.w	(a1),offset	!offset of av-store to read
	move.l	0(a0,d2.l),a1	!ptr to overflow flag of av-store to read
	move.b	(a1),ovflag	!overflow flag of av-store to read
	move.l	(sp)+,a1	!restore a1
	move.l	0(a0,d3.l),-(sp)	!ptr to offset to write
	move.l	0(a0,d4.l),-(sp)	!ptr to overflow flag to write
	exg	d0,a0
	bsr	av		!average av_store pointed to
	add.l	#8,sp
	rts


av:	clr.b	d7		!clear overflow flag
	move.l	#SMPSWP-1,d0	!loop count for sweep
	move.w	#0,d1		!initialize high byte of input value
	move.w	#0xffff,d3	!           minimum value
	move.w	(a3),(a4)	!copy sweep count to new buffer
	move.b	(a5),d5		!scale factor for input
	move.l	#0,d4		!scale factor for reading old avstore
	tst.b	ovflag		!overflow threat detected in previous av?
	beq	toffs
	move.l	#1,d4		!if overflow, scale during reading
	add.l	d4,d5		!and scale input accordingly
toffs:	move.w	offset,d6	!offset in avstore caused by previous av
	move.b	d5,(a6)		!copy scale factor to new buffer
avlp1o:	move.b	(a2),d1		!input value
	lsr.b	d5,d1		!scale input
	add.l	#2,a2		!point to next sample
	move.w	(a0)+,d2	!old average value
	sub.w	d6,d2		!remove offset
	lsr.w	d4,d2		!scale av depending on overflow threat
	add.w	d1,d2		!new average value
	bpl	mints1		!branch if no overflow threat now (high bit 0)
	move.b	#1,d7		!set overflow flag
mints1:	cmp.w	d2,d3		!< current minimum?
	bls	nwav1o
	move.w	d2,d3		!if so: new minimum
nwav1o:	move.w	d2,(a1)+	!store in new av_store
	dbf	d0,avlp1o
offovf:	move.l	4(sp),a1	!pointer to new overflow flag
	move.b	d7,(a1)		!write overflow flag
	move.l	8(sp),a1	!pointer to new av-offset
	move.w	d3,(a1)		!write av-offset, to be removed in next av
	add.w	#1,(a4)		!increment sweep count
	move.w	(a4),sweepc	!keep for sweep limit test
	rts


avrupd:	lea	_avrptr,a0
	lea	_swprptr,a1
	lea	_sclrptr,a2
	move.l	#_offrptr,d1
	move.l	#_ovfrptr,d2
	tst.b	_avselect+3	!test which av_buffer(s) is (are) written
	bne	avrup1
	lea	_av2ptr,a3	!this buffer(s) should be read next time
	lea	_swp2ptr,a4
	lea	_scl2ptr,a5
	move.l	#_off2ptr,d3
	move.l	#_ovf2ptr,d4
	bra	stavup
avrup1:	lea	_av1ptr,a3
	lea	_swp1ptr,a4
	lea	_scl1ptr,a5
	move.l	#_off1ptr,d3
	move.l	#_ovf1ptr,d4

stavup:	move.l	(a3),(a0)	!low pointers:	avstore read
	move.l	(a4),(a1)	!		sweep read
	move.l	(a5),(a2)	!		scale read
	move.l	4(a3),4(a0)	!high pointers:	avstore read
	move.l	4(a4),4(a1)	!		sweep read
	move.l	4(a5),4(a2)	!		scale read
	movem.l	d1-d4,-(sp)	!exchange contents of addr and data regs
	movem.l	(sp)+,a0-a3
	move.l	(a2),(a0)	!low pointers:	offset read
	move.l	(a3),(a1)	!		overflow read
	move.l	4(a2),4(a0)	!high pointers:	offset read
	move.l	4(a3),4(a1)	!		overflow read

	move.b	#1,_avupdate+3	!indicate update to screen handler
	move.w	sweepc,d0	!get sweep count
	divu	_sweeplimit+2,d0	!integer multiple of sweep limit?
	swap	d0		!quotient to lower word
	tst.w	d0
	bne	avupex		!branch if no multiple
	bclr	#TRINTIBIT,_ienaflags	!disable and clear trigger interrupts
	bclr	#TREXTIBIT,_ienaflags
	move.b	#RESFLAG+TRINTINT+TREXTINT,d0
	move.b	d0,VIAADDR+IFLAGREG
	move.b	d0,VIAADDR+IENAREG
	st	_swplimreached+3	!indicate sweep limit reached to main loop
avupex:	clr.b	reject
	rts


selinp:	tst.l	_iselect	!point to newest input store
	beq	selin2
	lea	_i1store,a2
	bra	chasel
selin2:	lea	_i2store,a2
chasel:	move.b	#0,ichan
	cmp.b	#DUAL,_inputmode+3	!2-channel input?
	beq	seliex
	cmp.b	#I,_frochannel+3	!get input channel
	beq	seliex		!branch if channel 1
	add.l	#1,a2		!else point to channel 2
	move.b	#1,ichan
seliex:	rts


!Separate overload test, used when no averaging takes place.
tstovl:	move.l	a2,-(sp)
	bsr	selinp		!point a2 to input store, set ichan
	move.l	(sp)+,a2
	bsr	ovl		!test for selected channel
	cmp.b	#DUAL,_inputmode+3 !if 2 channels, other one too
	bne	tstovx
	add.b	#1,ichan
	bsr	ovl
tstovx:	rts


!if overload on active channel(s), set flag(s) for overload LED's
!if overload reject also ON, set reject
ovl:	tst.b	ichan		!which input channel?
	bne	ovl2		!jump if channel 2
	move.b	ovlflg,ovrlod	!copy channel 1 overload flag to LED flag
	bra	rejtst		!test wether sweep must be rejected
ovl2:	move.b	ovlflg+1,ovrlod+1 !copy channel 2 overload flag to LED flag
rejtst:	sne	reject		!if copied flag(s) not zero, set reject
	beq	ovlex
	cmp.b	#ON,_overloadreject+3 !overload reject on?
	beq	storej
	clr.b	reject		!if not, reset reject again
ovlex:	rts

storej:	cmp.b	#RUN,_acqstate+3
	bne	storex
	lea	_storejects,a0
	move.l	actsto,d0
	lsl.l	#1,d0
	add.w	#1,0(a0,d0.l)
storex:	rts



	.sect	.bss
actsto:	.space	4
offset:	.space	2
sweepc:	.space	2
ovflag:	.space	1
reject:	.space	1
srejec:	.space	1
ichan:	.space	1
ovload:	.space	1
	.define	ovlflg
	.align	2
ovlflg:	.space	2
	.define	ovrlod
ovrlod:	.space	2

	.align	2
altbuf:	.space	NCHANNELS*SMPSWP
	.align	2
