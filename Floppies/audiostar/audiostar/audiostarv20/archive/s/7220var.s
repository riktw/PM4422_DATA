#include "define.ah"
!************************************************************************
!*									*
!*	Application dependent parameters for NEC 7220 GDC		*
!*	application:	Audiostar					*
!*									*
!************************************************************************
!
!
!************************************************************************
!*									*
!*	Absolute GDC addresses						*
!*									*
!************************************************************************
!
vidbas	=	GDCADDR		!GDC base address
!
vidsta	=	vidbas+1	!status register
vidpar	=	vidbas+1	!parameter into fifo
vidrd	=	vidbas+3	!fifo read
vidcmd	=	vidbas+3	!command into fifo
!
!************************************************************************
!*									*
!*	General (true values)						*
!*									*
!************************************************************************
!
aw	=	84	!active words per line
hs	=	6	!horizontal sync width
vs	=	3	!vertical sync width
hfp	=	4	!horizontal front porch
hbp	=	16	!horizontal back porch
vfp	=	14	!vertical front porch
vbp	=	39	!vertical back porch
al	=	264	!active display lines per video field
!
!
vsyncm	=	master	!vsync mode: master/slave
dspmod	=	gra	!display mode: gra/chr/mix
!
!
lrchar	=	0	!lines per character row
csrtop	=	0	!cursor top line number in the row
csrbot	=	0	!cursor bottom line number in the row
blrate	=	0	!cursor blink rate
!
!
chrzmf	=	1	!zoom factor for graphics character writing
diszmf	=	1	!display zoom factor
!
!
! Display partition parameters
!
sad1	=	0	!starting memory address of display partition area 1
len1	=	264	!length in lines of display partition area 1
widem1	=	off	!wide display mode: on/off
grchm1	=	graph	!graphics/character display mode: graph/char
!
wd1	=	wide & widem1
im1	=	[[dspmod==mix && grchm1==graph]*on] & grarea
