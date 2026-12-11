#include "extern.h"
#include "6840.h"
#include "6522.h"
/************************************************************************/
/*									*/
/*	Parameter setting						*/
/*									*/
/************************************************************************/

char ana10ms, ana20ms, anaslow;	/* flags for trigger intr. handler	*/

int setacqmode(),set1sens(),set2sens(),setinputchannel(),
    setreprate(),setlevelstim(),setmasklevel(),setfrequency(),
    settypestim(),setchannelstim(),setpolaritystim();

int (*paramarr[11])()=
{
  setacqmode,set1sens,set2sens,setinputchannel,
  setreprate,setlevelstim,setmasklevel,setfrequency,
  settypestim,setchannelstim,setpolaritystim
};

setparam()
{
  register int store;
#ifdef CCMPBUG
  if ((unsigned int)inputcontrol>=ACQMODESWITCH && (unsigned int)inputcontrol<=STIMPOLARITYSWITCH)
#else
  if (inputcontrol>=ACQMODESWITCH && inputcontrol<=STIMPOLARITYSWITCH)
#endif CCMPBUG
  {
    distrig();
    (*paramarr[inputcontrol-ACQMODESWITCH])();
    setstimulator();
    for (store=0; store<NSTORES; ++store)
      if (stoerased[store])
        storeparams(store);
    setdsplmode();	/* disabled triggering reenabled here if appropriate */
  }
}


/* partial simulation of setparam for setting new desync	*/
settim3()
{
    distrig();
    setstimulator();
    setdsplmode();	/* disabled triggering reenabled here if appropriate */
}

setacqmode()
{
  fromode=modearray[inputdata];
  setdipparams(fromode);
  modeupdate=1;
}

setdipparams(mode)
{
  register uint smpldel;
  BIT8 smplhdel,smplldel;

  readdip(mode);
  analtime=analtarray[dipanal]*1000;
  ana10ms = (analtime == 10000);
  ana20ms = (analtime == 20000);
  anaslow = (analtime > 20000);
  analtupdate=1;
  hfiltcode=hfiltcarray[diphfil];
  lfiltcode=lfiltcarray[diplfil];
  if (dipswpl)
    sweeplimit=1024;
  else
    sweeplimit=256;
  setpreamp();
  smpldel=800*analtime;
  smpldel/=(SMPSWP*1000);
  smpldel-=2;					/* 6522 needs count -2	*/
  smplldel=smpldel%256;
  smplhdel=smpldel/256;
  (*VIAPTR).w.t1llatch=smplldel;
  (*VIAPTR).w.t1hlatch=smplhdel;
}

unitdippars()		/* on interface close: back to unit values.	*/
{			/* if different: stop acquisition		*/
  int sdipanal,sdiphfil,sdiplfil,sdipswpl;

  if (acqstate==RUN)
  {
    sdipanal=dipanal;
    sdiphfil=diphfil;
    sdiplfil=diplfil;
    sdipswpl=dipswpl;
    readdip(fromode);
    if (sdipanal!=dipanal || sdiphfil!=diphfil
        || sdiplfil!=diplfil || sdipswpl!=dipswpl)
      stopacquisition();
  }
  setdipparams(fromode);
}

set1sens()
{
  setsensitivity(1);
}

set2sens()
{
  setsensitivity(2);
}

setsensitivity(channel)
{
  register char idata=inputdata;
  if (channel==1)  
  {
    fro1sens=sensarray[idata];
    sens1code=sens1carray[idata];
  }
  else
  {
    fro2sens=sensarray[idata];
    sens2code=sens2carray[idata];
  }
  setpreamp();
  sensupdate=1;
}


setinputchannel()
{
  frochannel=inputbyte;
  if (frochannel==IANDII)
  {
    inputmode=DUAL;
  }
  else
    inputmode=SINGLE;

  /* select stores without mainstate test, no screen restore if in ANALYSIS
   * and #traces doesn't change (arithmetic traces must be preserved).
   */
  setact1(selstore,!(mainstate==ANALYSIS && (trace4==ON || avmode==ALTERNATE)));
}


setreprate()
{
  repindex=decode(inputbyte);
  froreprate=reprarray[repindex];
  if (froreprate==0)
    trigsource=EXTERNAL;
  else
    trigsource=INTERNAL;
}


decode(byte)
char byte;
{
  int bitposition;
  bitposition=0;
  while (byte!=0)
  {
    byte>>=1;
    ++bitposition;
  }
  return(bitposition);
}


setlevelstim()
{
  char idata=inputdata;
  stimidata=idata;	/* save data for use by settypestim() */
  frostimlevel=stimlarray[idata];
  setstcode(idata);
}


settypestim()
{
  typestim=typearray[inputbyte];
  typecode=typecarray[inputbyte];
  settfreq();
  settpol();
  if (typestim==LONGTONE)
    typeindex=0;
  else
    typeindex=1;
  setstcode(stimidata);
}


settfreq()
{
  if (typestim == CLICK) {
    tfrequency = 8000;
    tfreqindex = 5;
    tfreqcode = FREQ8K;
  }
  else {
    tfrequency = frofrequency;
    tfreqindex = freqindex;
    tfreqcode =  freqcode;
  }
}

setstcode(idata)
char idata;
{
 int offset=3;
 if (typestim==CLICK)
    offset++;	/* click gives 10dB lower output than tone for same code */
  stimlrcode=attrarray[offset+=idata];
  stimllcode=attlarray[offset];
}


setchannelstim()
{
  if (inputbyte)
    chancode=LSTIM;
  else
    chancode=RSTIM;
}


setpolaritystim()
{
  fropolarity=polarray[inputbyte];
  polcode=polcarray[inputbyte];
  settpol();
}


settpol()
{
  if (typestim == CLICK) {
    tpolarity = fropolarity;
    tpolcode = polcode;
  }
  else {
    tpolarity = VARPOL;
    tpolcode = STIMPOS;
  }
}

setmasklevel()
{
  masklevel=masklarray[decode(inputbyte)];
}


setfrequency()
{
  char idata=inputdata;
  freqindex=idata;
  frofrequency=freqarray[idata];
  freqcode=freqcarray[idata];
  settfreq();
}


#define tim3n(repr)	((CLK6800 * 100 * (1000 + desync)) / (1600 * repr) - 1)
setstimulator()
{
  int tim3val;
  register TIMER *timptr=TIMPTR;
  register int maskindex;
  register int lfreqindex = tfreqindex;
  BIT16 maskllcode,masklrcode;  

  stimword=tfreqcode | typecode | tpolcode | chancode;
  maskindex=(frostimlevel+30+masklevel)/10;
  if (maskindex<0)
    maskindex=0;
  if (maskindex>15)
    maskindex=15;
  if (chancode==RSTIM)
  {
    maskllcode=attlarray[maskindex];
    stimword|=stimlrcode|maskllcode;
  }
  else
  {
    masklrcode=attrarray[maskindex];
    stimword|=stimllcode|masklrcode;
  }
  stopstimulation();
  waitms(20);		/* wait 20ms for long tone decay */
  if (!rreldown())	/* if relays switch to higher attenuation, wait	*/
    ratten();		/* for relay switch completion before going to	*/
  if (!lreldown())	/* lower electronic attenuation (else an inter-	*/
    latten();		/* mediate state with too little attenuation	*/
			/* occurs).					*/
  rrelays();		/* switch relays.				*/
  lrelays();
  waitms(30);		/* wait till relays have switched.		*/
  ratten();		/* (possibly already done)			*/
  latten();
  if (tpolcode==STIMPOS)
    curpol=0;	/* current stim polarity */
  else
    curpol=1;
  swpspol=curpol;	/* required stim polarity for sweep */
  (*timptr).w.wrcreg2=WCR2FIX+SELCR3;
  tim3val = (froreprate == 0) ? 0xffff : tim3n(froreprate);
  (*timptr).w.wrmsbuf=tim3val/256;
  (*timptr).w.wrtim3=tim3val%256;
  (*timptr).w.wrcreg13=WCR3FIX;
  tim2nl=tim2narray[typeindex]%256;
  (*timptr).w.wrmsbuf=tim2narray[typeindex]/256;
  (*timptr).w.wrtim2=tim2nl;
  (*timptr).w.wrcreg2=WCR2FIX+SELCR1;
  (*timptr).w.wrmsbuf=0;
  (*timptr).w.wrtim1= (TCLICK * CLK6800) / 1000;
  if (acqstate==STIM)
     startstimulation();
}

rreldown()	/* returns 1 if right channel relays must switch to	*/
{		/* higher attenuation, 0 if not.			*/
  int relcode,orelcode;

  relcode=((!(stimword&RREL_80DB))<<1)+!(stimword&RREL_40DB);
  orelcode=((!(ostimword&RREL_80DB))<<1)+!(ostimword&RREL_40DB);
  return(relcode>orelcode);
}

lreldown()
{
  int relcode,orelcode;

  relcode=((!(stimword&LREL_80DB))<<1)+!(stimword&LREL_40DB);
  orelcode=((!(ostimword&LREL_80DB))<<1)+!(ostimword&LREL_40DB);
  return(relcode>orelcode);
}

#define	STIMPTR	((BIT16 *) LATCH1ADDR)

ratten()	/* set new non-relay attenuation for right channel	*/
{
  ostimword=(stimword&~(RRELAYS|LRELAYS|LATTEN))|(ostimword&(RRELAYS|LRELAYS|LATTEN));
  *STIMPTR=ostimword;
}

latten()
{
  ostimword=(stimword&~(LRELAYS|RRELAYS|RATTEN))|(ostimword&(LRELAYS|RRELAYS|RATTEN));
  *STIMPTR=ostimword;
}

rrelays()		/* switch right channel relays to new setting	*/
{
  char both;

  both=rbothrel();	/* if both relays must switch, do it in an	*/
  if (rreldown())	/* order with an intermediate state (unavoida-	*/
  {			/* ble because of different switching delays)	*/
    rrel80db();		/* with too much attenuation, not with too	*/
			/* little.					*/
    if (both)
      waitms(30);	/* wait for stable intermediate state		*/
    rrel40db();
  }
  else
  {
    rrel40db();
    if (both)
      waitms(30);
    rrel80db();
  }
}

lrelays()
{
  char both;

  both=lbothrel();
  if (lreldown())
  {
    lrel80db();
    if (both)
      waitms(30);
    lrel40db();
  }
  else
  {
    lrel40db();
    if (both)
      waitms(30);
    lrel80db();
  }
}

rrel80db()	/* switch right channel -80dB relay to new setting	*/
{
  ostimword=(stimword&RREL_80DB)|(ostimword&~RREL_80DB);
  *STIMPTR=ostimword;
}

rrel40db()
{
  ostimword=(stimword&RREL_40DB)|(ostimword&~RREL_40DB);
  *STIMPTR=ostimword;
}

lrel80db()
{
  ostimword=(stimword&LREL_80DB)|(ostimword&~LREL_80DB);
  *STIMPTR=ostimword;
}

lrel40db()
{
  ostimword=(stimword&LREL_40DB)|(ostimword&~LREL_40DB);
  *STIMPTR=ostimword;
}

rbothrel()	/* returns 1 if both right channel relays must switch,	*/
{		/* 0 if not.						*/
  return(((stimword^ostimword)&(RREL_80DB|RREL_40DB))==(RREL_80DB|RREL_40DB));
}

lbothrel()
{
  return(((stimword^ostimword)&(LREL_80DB|LREL_40DB))==(LREL_80DB|LREL_40DB));
}

setpreamp()
{
  register VIA *viaptr=VIAPTR;
  char amp1byte,amp2byte;
  abortsweep();
  amp1byte=sens2code;
  amp2byte=sens1code|lfiltcode|hfiltcode|INNOSHORT;
  (*viaptr).w.shiftreg=amp1byte;
  delay();
  (*viaptr).w.shiftreg=amp2byte;
  delay();
  (*viaptr).w.outnhrega=0xc0|AMPSTROBE;
  (*viaptr).w.outnhrega=0xc0|NAMPSTROBE;
}


delay()
{
  int x;
  for (x=0; x<5; ++x);
}


storeparams(store)
register int store;
{
  *(swpptr[store])=storejects[store]=0;
  *(sclptr[store])=0;
  *(offptr[store])= *(ovfptr[store])=0;
  stomode[store]=fromode;
  storeprate[store]=froreprate;
  stostimlevel[store]=frostimlevel;
  stomasklevel[store]=masklevel;
  stofrequency[store]=tfrequency;
  stopolarity[store]=fropolarity;
  stoleftright[store]=chancode;
  stotypestim[store]=typestim;
  if ((inputmode==DUAL  && (store%2)) || frochannel==II)
    stosens[store]=fro2sens;
  else
    stosens[store]=fro1sens;
  stochannel[store]=frochannel;
  stoavmode[store]=avmode;
  stolfilt[store]=diplfil;
  stohfilt[store]=diphfil;
  stoanalt[store]=dipanal;
}


/************************************************************************/
/*									*/
/*	Parameter tests							*/
/*									*/
/************************************************************************/

paramtest()
{
  int errorflag;
  if (errorstatus!=INVALIDCMD)
  {
    errorflag=alt2chancheck();
    errorflag=errorflag || actfilltest();
    errorflag=errorflag || modecompare();
    if (errorstatus!=NOERROR && !errorflag)
      if (!(errorflag=paramcompare()))
        errorstatus=NOERROR;
  }
  else
    errorflag=0;
  return(errorflag);
}


modecompare()
{
  int stoparm,store;
  char *mword,*strcat();
  for (store=0; store<NSTORES; ++store)
    if ((stoparm=stomode[store])!=fromode)
    {
      mword=modewords[stoparm];
      errormsg[0]=strcat("SET MODE TO ",mword,errbuf);
      errormsg[1]="OR ERASE ALL STORES";
      errormsg[2]="";
      errorstatus=MODECONFLICT;
      return(1);
    }
  return(0);
}


paramcompare()
{
  int stoparm;
  char tmpstr[10],*strcat();
  register int lloactsto=loactstore;
  register int lhiactsto=hiactstore;
  errormsg[1]="OR ERASE ACTIVE STORE(S)";
  errormsg[2]="";

  if (
       (inputmode==DUAL && (tst1sens(lloactsto) || tst2sens(lhiactsto))) ||
       (frochannel==I && tst1sens(lloactsto)) ||
       (frochannel==II && tst2sens(lloactsto))
     )
    return(1);

  if ((stoparm=storeprate[selstore])!=froreprate)
  {
    itoa(stoparm,tmpstr);
    errormsg[0]=strcat(REPRSTR,tmpstr,errbuf);
    errorstatus=REPRCONFLICT;
    return(1);
  }

  if ((stoparm=stostimlevel[selstore])!=frostimlevel)
  {
    itoa(stoparm,tmpstr);
    errormsg[0]=strcat(STIMLSTR,tmpstr,errbuf);
    errorstatus=STIMLCONFLICT;
    return(1);
  }

  if (dualactive && *(swpptr[lloactsto]) != *(swpptr[lhiactsto]))
  {
    errormsg[0]="ERASE ACTIVE STORES";
    errormsg[1]="";
    errormsg[2]="";
    errorstatus=ACTSTORESCONFLICT;
    return(1);
  }

  return(0);
}


tst1sens(store)
{
  int stoparm;
  char tmpstr[10],*strcat();
  if ((stoparm=stosens[store])!=fro1sens)
  {
    itoa(stoparm,tmpstr);
    errormsg[0]=strcat(SENS1STR,tmpstr,errbuf);
    errorstatus=SENS1CONFLICT;
    return(1);
  }
  return(0);
}


tst2sens(store)
{
  int stoparm;
  char tmpstr[10],*strcat();
  if ((stoparm=stosens[store])!=fro2sens)
  {
    itoa(stoparm,tmpstr);
    errormsg[0]=strcat(SENS2STR,tmpstr,errbuf);
    errorstatus=SENS2CONFLICT;
    return(1);
  }
  return(0);
}


alt2chancheck()
{
  if (frochannel==IANDII && avmode==ALTERNATE)
  {
    errormsg[0]="NO 2 CHANNEL ALTERNATE AVERAGING";
    errormsg[1]="";
    errormsg[2]="";
    errorstatus=ALT2CHANCONFLICT;
    return(1);
  }
  else return(0);
}


actfilltest()
{
  int fmode;
  fmode=fillmode();
  if (dualactive &&
     !(
       (stoerased[loactstore] || stofillmode[loactstore]==fmode) &&
       (stoerased[hiactstore] || stofillmode[hiactstore]==fmode)
      ))
  {
    errormsg[0]="ERASE ACTIVE STORES";
    errormsg[1]="";
    errormsg[2]="";
    errorstatus=ACTSTORESCONFLICT;
    return(1);
  }
  else
    return(0);
}


itoa(value,ostring)
char ostring[];
{
  char c,*o1ptr,*o2ptr,*o3ptr;
  o1ptr=o2ptr=ostring;
  do
  {
    *(o1ptr++)=value%10+'0';
  } while ((value/=10)>0);
  o3ptr=o1ptr;
  while (o1ptr>o2ptr)
  {
    c= *(--o1ptr);
    *o1ptr= *o2ptr;
    *(o2ptr++)=c;
  }
  *o3ptr='\0';
}


char *strcat(istr1,istr2,ostr)
char istr1[],istr2[],ostr[];
{
  char *iptr,*optr;
  iptr=istr1;
  optr=ostr;
  while (*iptr!='\0')
    *(optr++)= *(iptr++);
  iptr=istr2;
  while (*iptr!='\0')
    *(optr++)= *(iptr++);
  *optr='\0';
  return(ostr);
}
