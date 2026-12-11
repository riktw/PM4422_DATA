#include "assdef.h"
	.sect	vectors
	.base	VECTBEGIN
	.sect	.pwrup
	.base	PWRUPBEGIN
	.sect	.text
	.base	TEXTBEGIN
	.sect	.data
	.sect	.chksum
	.base	ROMBEGIN+ROMLENGTH-4
	.define	chksum
chksum:	.data4	0xffffffff		!filled in externally
	.sect	.bss
	.base	RAMBEGIN
	.sect	.avera
	.base	RAMBEGIN+RAMLENGTH-STACKSIZE-[NCHANNELS+NSTORES+2]*SMPSWP*2
	.define	_i1store,_i2store
	.define	_avstore
_i1store:
	.space	NCHANNELS*SMPSWP
_i2store:
	.space	NCHANNELS*SMPSWP
_avstore:
	.space	[NSTORES+2]*SMPSWP*2
	.align	2
