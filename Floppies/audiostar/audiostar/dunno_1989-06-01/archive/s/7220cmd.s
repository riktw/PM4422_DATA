!************************************************************************
!*									*
!*	Commands for NEC 7220 Graphics Display Controller		*
!*									*
!************************************************************************
!
!
!
	.sect	.data
incmdt:	.data1	syncc					!SYNC command
	.data1	8					!# parameters
	.data1	gramod+norefr+noflsh+nointl		!P1
	.data1	aw-2					!P2
	.data1	[hs-1]+[[vs & 0b00000111] << 5]		!P3
	.data1	[[hfp-1]<<2]+[[vs & 0b11111] >>3 ]	!P4
	.data1	[hbp-1] & 0b00111111			!P5
	.data1	vfp & 0b00111111			!P6
	.data1	al & 0xff				!P7
	.data1	[vbp << 2]+[al>>8]			!P8
!
	.data1	vsyncc+[[[vsyncm==master]*on]&mstmod]	!VSYNC + mode
	.data1	0					!no parameters
!
	.data1	ccharc					!CCHAR command
	.data1	1					!# parameters
	.data1	csroff					!no cursor display
!
	.data1	zoomc					!ZOOM command
	.data1	1					!# parameters
	.data1	[chrzmf-1]+[[diszmf-1]<<4]		!P1
!
	.data1	pramc					!PRAM command
	.data1	4					!# parameters
	.data1	sad1 & 0xff				!P1
	.data1	[sad1>>8] & 0xff			!P2
	.data1	[[len1 & 0x0f]<<4]+[sad1>>16]		!P3
	.data1	wd1+im1+[[len1>>4]&0x3f]		!P4
!
	.data1	pitchc					!PITCH command
	.data1	1					!# parameters
	.data1	aw
!
	.data1	startc					!START command
	.data1	0					!no parameters
!
pram8:	.data1	pramc+8					!PRAM byte 8
	.data1	2					!# parameters
	.data1	0xff,0xff				!pattern
!
	.data1	0xff					!END OF TABLE
!
!
!
drawt:
	.data1	figsc					!FIGS command
	.data1	0xff,2					!2 indirect parameters
!
	.data1	gchrdc					!GCHRD command
	.data1	0					!# parameters
!
	.data1	pramc+8					!PRAM byte 8
	.data1	2					!# parameters
	.data1	0xff,0xff				!pattern
!
	.data1	0xff					!END OF TABLE
!
setcsr:	.data1	cursc					!CURS command
	.data1	0xff,3					!3 indirect parameters
!
clcolt:	.data1	maskc					!MASK command
	.data1	2					!# parameters
	.data2	0xffff					!mask reg to all 1's
!
	.data1	figsc					!FIGS command
	.data1	3					!# parameters
	.data1	drwdwn					!draw down
	.data1	[al-1] & 0xff				!DC low
	.data1	[[al-1] >> 8] & 0xff			!   high
!
	.data1	wdatc+resmod				!WDAT reset
	.data1	2					!# parameters
	.data2	0xffff					!reset all pixels
!
	.data1	0xff					!END OF TABLE
!
wdatst:	.data1	wdatc+setmod				!WDAT set mode
	.data1	0					!no parameters
!
!
wdatrs:	.data1	wdatc+resmod				!WDAT reset mode
	.data1	0					!no parameters
!
wdatcp:	.data1	wdatc+cmpmod				!WDAT complement
	.data1	0					!no parameters
!
wdatrp:	.data1	wdatc+rplmod				!WDAT replace
	.data1	0					!no parameters
!
