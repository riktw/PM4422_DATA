	.define	_restart
	.extern	inisp,inipc

	.sect	.text

_restart:
	move.w	#0x2700,sr
	move.l	inisp,sp
	move.l	inipc,a0
	jmp	(a0)
