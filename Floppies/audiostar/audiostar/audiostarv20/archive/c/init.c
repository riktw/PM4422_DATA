#include "extern.h"
#include "6522.h"
#include "froscan.h"
/************************************************************************/
/*									*/
/*	Initialization							*/
/*									*/
/************************************************************************/
initialize()
{
  int x;
  desync = 70;		/* default 7.0% reprate desync			*/
  mainstate=ANALYSIS; acqstate=STOP; simp=OFF; trace4=OFF; print=OFF;
  overloadreject=ON; inputmode=SINGLE; avmode=DIRECT;
  dsplswitch=AVDSPLAY; dispgain=1;
  fro1sens=fro2sens=50;
  frofrequency=500;
  fromode=BAER;

  errorstatus=olderrorstatus=NOERROR;

  textupdate=1;
  ptrinit();
  ledsoff();
  vidini();
  erascreen();
  erapatientid();
  eradate();
  eramrkset();
  mainstate=ACQUISITION;
  setdsplmode();
  restore();
  eraav();
  setactive(0);
  selectmrktrace(0);
  ledon(DIRAVLED);
  movesmplh();	/* move sampling handler code to RAM */
  setslowsample();
  scanini();
  erainput();
  ini6522();
  aciaini();
  itfini();
  olditfstate=itfstate;
  /* set variables of switches that have positions with all switch-bits
   * inactive. This is because such an 'all bits inactive'-position will
   * not be detected as 'new' by the front scanner on start-up and will
   * not cause an entry in the front scan buffer.
   */
  inputbyte=0x0;  /* simulate 'all bits inactive' position */
  setinputchannel();
  setmasklevel();
  setchannelstim();
  settypestim();
  setpolaritystim();  
  setreprate();

  intprio(0);	/* enable interrupts now that environment is set up */
  while (scancount<6); /*wait for frontscan to read initial settings*/
}

ini6522()
{
  register VIA *viaptr=VIAPTR;
/* plotter pen inactive, no preamp strobe */
  (*viaptr).w.outnhrega=0xc0|NAMPSTROBE;
/* which bits output and which input */
  (*viaptr).w.dirrega=DDIRA;
/* no current through plotter stepper motors */
  (*viaptr).w.outregb=0xff;
/* input/output (all output) */
  (*viaptr).w.dirregb=DDIRB;
/* peripheral control */
  (*viaptr).w.pericreg=PERIFIX;
/* auxilliary control */
  (*viaptr).w.auxcreg=AUXFIXS;
/* front scan interrupt timing */
  (*viaptr).w.t2lcount=FSCANTLOW;
  (*viaptr).w.t2hcount=FSCANTHIGH;
/* which interrupts are enabled */
  ienaflags=FSCANINT;
  (*viaptr).w.ienareg=SETFLAG+FSCANINT;
}


erainput()
{
  register int x;
  BIT8 *i1ptr,*i2ptr;
  i1ptr=i1store;
  i2ptr=i2store;
  for (x=0; x<NCHANNELS*SMPSWP; ++x)
  {
    *(i1ptr++)=128;
    *(i2ptr++)=128;
  }
}
