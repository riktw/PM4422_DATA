#include "extern.h"
#include "6840.h"
#include "6522.h"
/************************************************************************/
/*									*/
/*	Execution of single key commands				*/
/*									*/
/************************************************************************/

int set1active(),set2active(),set3active(),set4active(),seteramarker(),
    setanalysis(),diravmode(),altavmode(),stimstartstop(),acqrunstop(),
    toggltrace4(),togglsimp(),normtraces(),rstorscreen(),
    plotstart(),pfeed();

int (*exskarr[16])()=
{
  set1active,set2active,set3active,set4active,seteramarker,
  setanalysis,diravmode,altavmode,stimstartstop,acqrunstop,
  toggltrace4,togglsimp,normtraces,rstorscreen,
  plotstart,pfeed
};


execskeycmd()
{
#ifdef CCMPBUG
  if ((unsigned int)inputcontrol>=STORE1KEY && (unsigned int)inputcontrol<=PFEEDKEY)
#else
  if (inputcontrol>=STORE1KEY && inputcontrol<=PFEEDKEY)
#endif CCMPBUG
    (*exskarr[inputcontrol-STORE1KEY])();
}


set1active()
{
  setactive(0);
}

set2active()
{
  setactive(1);
}

set3active()
{
  setactive(2);
}

set4active()
{
  setactive(3);
}

setacquisition()
{
  if (mainstate==ANALYSIS && print==OFF)
  {
    settrace4(OFF);
    simp=OFF;
    mainstate=ACQUISITION;
    ledoff(ANALLED);
    setdsplmode();
    restore();
  }
}


setanalysis()
{
  if (mainstate==ACQUISITION && acqstate==STOP)
  {
    mainstate=ANALYSIS;
    ledon(ANALLED);
    setdsplmode();
    restore();
  }
}

setactive(store)
{
  if (mainstate==ACQUISITION && (acqstate==STOP || acqstate==STIM))
    setact1(store,1);	/* set active stores with screen restore */
}

setact1(store,rstflag)
{
  register BIT16 **avdspptr, **swdspptr, **ofdspptr;
  register BIT8 **scdspptr;
  register char **ovdspptr;
  register int lloactsto,lhiactsto;
  if (avselect)
  {
    av2ptr[1]=av1ptr[1];	/*for single active mode: 2nd element of dis-*/
    swp2ptr[1]=swp1ptr[1];	/*play pointer points to free buffer. This   */
    scl2ptr[1]=scl1ptr[1];	/*enables easier transition to dual active. */
    off2ptr[1]=off1ptr[1];	/*(in dual active these assignments are over-*/
    ovf2ptr[1]=ovf1ptr[1];	/*ruled)                                     */
    avdspptr=av2ptr;
    swdspptr=swp2ptr;
    scdspptr=scl2ptr;
    ofdspptr=off2ptr;
    ovdspptr=ovf2ptr;
  }
  else
  {
    av1ptr[1]=av2ptr[1]; 	
    swp1ptr[1]=swp2ptr[1];
    scl1ptr[1]=scl2ptr[1];
    off1ptr[1]=off2ptr[1];	/*(in dual active these assignments are over-*/
    ovf1ptr[1]=ovf2ptr[1];	/*ruled)                                     */
    avdspptr=av1ptr;
    swdspptr=swp1ptr;
    scdspptr=scl1ptr;
    ofdspptr=off1ptr;
    ovdspptr=ovf1ptr;
  }

  selstore=store;
  lostore=selstore-selstore%2;
  histore=lostore+1;
  if (dualactive=(inputmode==DUAL || avmode==ALTERNATE))
  {
    lloactsto=lostore;
    lhiactsto=histore;
  }
  else
    lloactsto=lhiactsto=selstore;

  for (store=0; store<NSTORES; ++store)
    if (store==lloactsto || store==lhiactsto)
    {
      if (stoerased[store])
        storeparams(store);
      ledon(storeleds[store]);
    }
    else ledoff(storeleds[store]);
  loactstore=lloactsto;
  hiactstore=lhiactsto;

  if (rstflag)		/* conditionaly restore the screen */
    restore();

  *avdspptr=avrptr[0]=avptr[lloactsto];
  *swdspptr=swprptr[0]=swpptr[lloactsto];
  *scdspptr=sclrptr[0]=sclptr[lloactsto];
  *ofdspptr=offrptr[0]=offptr[lloactsto];
  *ovdspptr=ovfrptr[0]=ovfptr[lloactsto];
  if (dualactive)
  {
    *(avdspptr+1)=avrptr[1]=avptr[lhiactsto];
    *(swdspptr+1)=swprptr[1]=swpptr[lhiactsto];
    *(scdspptr+1)=sclrptr[1]=sclptr[lhiactsto];
    *(ofdspptr+1)=offrptr[1]=offptr[lhiactsto];
    *(ovdspptr+1)=ovfrptr[1]=ovfptr[lhiactsto];
  }  
  sweepcount= *(swpptr[lloactsto]);
}


diravmode()
{
  if (mainstate==ACQUISITION && (acqstate==STOP || acqstate==STIM) &&
      avmode==ALTERNATE)
  {
    avmode=DIRECT;
    ledoff(ALTAVLED);
    ledon(DIRAVLED);
    setactive(selstore);
  }
}


altavmode()
{
  if (mainstate==ACQUISITION && (acqstate==STOP || acqstate==STIM) &&
      avmode==DIRECT && inputmode==SINGLE)
    {
      avmode=ALTERNATE;
      ledoff(DIRAVLED);
      ledon(ALTAVLED);
      setactive(selstore);
    }
}


stimstartstop()
{
  if (mainstate==ACQUISITION)
    switch (acqstate)
    {
      case STOP:	acqstate=STIM;
			startstimulation();
			break;
      case STIM:	acqstate=STOP;
			stopstimulation();
			break;
    }
    setdsplmode();
}


acqrunstop()
{
  if (mainstate==ACQUISITION)
    switch (acqstate)
    {
      case STOP:
      case STIM:	
			paramcompare();
			if (errorstatus==NOERROR)
			  startacquisition();
			break;
      case RUN:		stopacquisition();
			break;
    }
  else
    setacquisition();
}


startacquisition()
{
  if (acqstate==STOP)
    startstimulation();
  swplimreached=0;
  swpsto=LOSTORE;	/* store sweep must be averaged in in alt.av.*/
  acqstate=RUN;
  stofillmode[loactstore]=stofillmode[hiactstore]=fillmode();
  setdsplmode();
  ledon(RUNLED);
}


fillmode()
{
  int mode;
  if (dualactive)
  {
    if (inputmode==DUAL)
      mode=DUALFILL;
    else
      mode=ALTFILL;
  }
  else
    mode=SINGLEFILL;
  return(mode);
}


stopacquisition()
{
  acqstate=STOP;
  stopstimulation();
  setdsplmode();
  ledoff(RUNLED);
}


startstimulation()
{
  register TIMER *timptr=TIMPTR;
  if (trigsource==INTERNAL)
  {
    /* start internal stimulation */
    if (typestim==CLICK)
    {
      (*timptr).w.wrcreg2=WCR2FIX+SELCR1+TOUTDI;
      (*timptr).w.wrcreg13=WCR1FIX+TMOPER+TOUTEN;
    }
    else
    {
      (*timptr).w.wrcreg2=WCR2FIX+SELCR1+TOUTEN;
      (*timptr).w.wrcreg13=WCR1FIX+TMOPER+TOUTDI;
    }
  }
}


stopstimulation()
{
  /* stop internal stimulation */
  (*TIMPTR).w.wrcreg2=WCR2FIX+SELCR1+TOUTDI;
  (*TIMPTR).w.wrcreg13=WCR1FIX+TMOPER+TOUTDI;
  abortsweep();
}


abortsweep()
{
  register VIA *viaptr=VIAPTR;
  int oldprio;
  oldprio=intprio(7);	/* no interrupts now */
  ienaflags&= ~SAMPINT;
  ienaflags|=FSCANINT;
  (*viaptr).w.ienareg=RESFLAG+SAMPINT;
  (*viaptr).w.ienareg=SETFLAG+FSCANINT;
  (*viaptr).w.iflagreg=RESFLAG+SAMPINT;
  setslowsample();
  sweepactive=0;
  intprio(oldprio);		/* back to old priority level */
}


toggltrace4()
{
  if (mainstate==ANALYSIS && print==OFF)
  {
    if (trace4==OFF)
      settrace4(ON);
    else
      settrace4(OFF);
    restore();
  }
}


settrace4(state)
{
  trace4=state;
  if (state==OFF && mrktrace>dualactive)
    mrktrace=0;
}


togglsimp()
{
  if (mainstate==ANALYSIS && print==OFF)
  {
    if (simp==OFF)
      simp=ON;
    else
      simp=OFF;
  }
}


normtraces()
{
  register int trace;
  for (trace=0; trace<NTRACES; ++trace)
    if (typavtrace[trace]==ADDTRACE)
      typavtrace[trace]=NRMTRACE;
  normactive=1;
}


rstorscreen()
{
  if (mainstate==ANALYSIS && print==OFF)
    restore();
}


restore()
{
  register int trace;
  for (trace=0; trace<NTRACES; ++trace)
  {
    typavtrace[trace]=STOTRACE;
    nsources[trace]=1;
    srcstores[trace][0]=trace;
    restactive=1;
  }
  if (trace4==OFF)
  {
    srcstores[0][0]=loactstore;
    if (dualactive)
      srcstores[1][0]=hiactstore;
  }
}


seteramarker()
{
  if (mainstate==ANALYSIS && print==OFF && simp==OFF)
  {
    if (csronmarker())
      eramarker();
    else
#ifdef CCMPBUG
      if ((unsigned int)nmbofmarkers[mrktrace]<MAXMARKERS)
#else
      if (nmbofmarkers[mrktrace]<MAXMARKERS)
#endif CCMPBUG
        setmarker();
    xmrknumbers();
  }
}


plotstart()
{
  if (mainstate==ANALYSIS && print==OFF)
  {
    print=ON;
    /*
     * Abort plot prematurely if front setting is changed after pushing of
     * PRINT key. Otherwise these changes would be lost during scanning
     * for plot abort. Once print==ON, the front scan routine only processes
     * key pressing and the danger of losing a switch change no longer
     * exists. (Keys other than PRINT are ignored during plot, so no problem
     * there.)
     */
    if (!settingchanged())
    {
      ledon(PRINTLED);
      plot();
      ledoff(PRINTLED);
    }
    print=OFF;
  }
}
