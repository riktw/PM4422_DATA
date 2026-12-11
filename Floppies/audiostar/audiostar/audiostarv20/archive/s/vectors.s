#include "assdef.h"

	.define	inisp,inipc

	.sect	vectors
inisp:	.data4	RAMBEGIN+RAMLENGTH	!initial stack pointer
inipc:	.data4	PWRUPBEGIN		!initial program counter
buserv:	.data4	_syserr		!all errors handled by same routine
				!(present only during debugging)
adderv:	.data4	_syserr
illinv:	.data4	_syserr
zerodv:	.data4	_syserr
chkv:	.data4	_syserr
trapvv:	.data4	_syserr
priviv:	.data4	_syserr
tracev:	.data4	_syserr
l1010v:	.data4	_syserr
l1111v:	.data4	_syserr
resrv0:	.data4	_syserr
resrv1:	.data4	_syserr
resrv2:	.data4	_syserr
resrv3:	.data4	_syserr
resrv4:	.data4	_syserr
resrv5:	.data4	_syserr
resrv6:	.data4	_syserr
resrv7:	.data4	_syserr
resrv8:	.data4	_syserr
resrv9:	.data4	_syserr
resrva:	.data4	_syserr
resrvb:	.data4	_syserr
spuriv:	.data4	_syserr
intl1v:	.data4	intr1h
intl2v:	.data4	intr2h
intl3v:	.data4	_syserr
intl4v:	.data4	intr4h
intl5v:	.data4	_syserr
intl6v:	.data4	intr6h
intl7v:	.data4	_syserr
