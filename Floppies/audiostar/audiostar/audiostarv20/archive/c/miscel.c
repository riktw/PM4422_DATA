#include "extern.h"
#include "6522.h"
/************************************************************************/
/*									*/
/*	Execution of miscellaneous commands				*/
/*									*/
/************************************************************************/

int setdsplaygain(),moveleftcursor(),moverightcursor(),ovlrejonoff(),
    inputaverage();

int (*ptr_arr1[5])()=
{
  setdsplaygain,moveleftcursor,moverightcursor,ovlrejonoff,
  inputaverage
};

execmisccmd()
{
#ifdef CCMPBUG
  if ((unsigned int)inputcontrol>=DSPLAYGAINSWITCH && (unsigned int)inputcontrol<=INPUTAVSWITCH)
#else
  if (inputcontrol>=DSPLAYGAINSWITCH && inputcontrol<=INPUTAVSWITCH)
#endif CCMPBUG
  (*ptr_arr1[inputcontrol-DSPLAYGAINSWITCH])();
}


setdsplaygain()
{
  dispgain=gainarray[inputdata];
  gainupdate=1;
}


moveleftcursor()
{
  int x;
  for (x=1; x<=1+(autrep!=0); ++x)
  {
    if (csrposition>=1)
      csrposition-=1;
  }
}


moverightcursor()
{
  int x;
  for (x=1; x<=1+(autrep!=0); ++x)
  {
    if (csrposition<GRAPHICXMAX)
      csrposition+=1;
  }
}


ovlrejonoff()
{
  if (inputbyte==1)
    overloadreject=OFF;
  else overloadreject=ON;
}


inputaverage()
{
  if (inputbyte==0)
    dsplswitch=AVDSPLAY;
  else
    dsplswitch=INPUTDSPLAY;
  setdsplmode();
  if (mainstate==ACQUISITION)
    restore();
  gainupdate=1;
}


setdsplmode()
{
  if (mainstate==ACQUISITION && dsplswitch==INPUTDSPLAY)
    dsplmode=INPUTDSPLAY;
  else
    dsplmode=AVDSPLAY;
  if (mainstate==ACQUISITION)
  {
    enatrig();		/* in ACQUISITION trig.intr. always enabled */
    if (acqstate==RUN)
      sweepena=1;	/* enable sweep in ACQ.RUN */
    else
    {
      if (dsplmode==INPUTDSPLAY)
        sweepena=1;	/* enable sweep in ACQ.STOP/STIM if input display */
      else
        sweepena=0;	/* no sweep in ACQ.STOP/STIM when displaying stores */
    }
  }
  else
    distrig();		/* no trig. intr. in ANALYSIS */
}


enatrig()
{
  int oldprio;
  oldprio=intprio(7);	/* no interrupts now */
  if (trigsource==EXTERNAL)
  {
    /* enable external sweep triggering */
    ienaflags|=TREXTINT;
    (*VIAPTR).w.ienareg=SETFLAG+TREXTINT;
  }
  else
  {
    /* enable internal sweep triggering */
    ienaflags|=TRINTINT;
    (*VIAPTR).w.ienareg=SETFLAG+TRINTINT;
  }
  intprio(oldprio);	/* back to old priority level */
}


distrig()
{
  int oldprio;
  oldprio=intprio(7);	/* no interrupts now */
  sweepena=0;
  ienaflags&= ~(TRINTINT+TREXTINT);
  (*VIAPTR).w.ienareg=RESFLAG+TRINTINT+TREXTINT;
  (*VIAPTR).w.iflagreg=RESFLAG+TRINTINT+TREXTINT;
  intprio(oldprio);	/* back to old priority level */
}
