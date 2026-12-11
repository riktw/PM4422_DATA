#include "extern.h"
/************************************************************************/
/*									*/
/*	Screen operations						*/
/*									*/
/************************************************************************/

updatescreen()
{
  if (autrep)		/* do cursor operations only (for speed)	*/
  {
    newcursor();
    wcsrtext();
    return;
  }

  setscreenvars();
  if (erascrflag)
  {
    erascreen();
    erascrflag=eragscrflag=0;
  }
  if (eragscrflag)
  {
    eragscreen();
    eragscrflag=0;
  }
  if (errmsgupdate)
  {
    newmessage();
    traceupdate=0;
  }
  if (traceupdate)
  {
    newtraces();
    wcsrtext();
    analtupdate=0;
  }
  if (csrupdate)
    newcursor();
  if (analtupdate)
    wcsrtext();
  if (textupdate)
    newtext();
  updscreenvars();
}


setscreenvars()
{
  ntraces=detntraces();

  textconfig=ntraces/2;

  if (simp==ON)
    areaconfig=0;
  else
    areaconfig=textconfig;
  mrklength=mrklar[areaconfig];

  if (dsplmode==INPUTDSPLAY)
    ptrincr=2;	/* distance to next value of trace in display buffer */
  else
    ptrincr=NTRACES;

  eragscrflag=(oldntraces!=ntraces || oldareaconfig!=areaconfig);
  erascrflag=oldtextconfig!=textconfig;
  csrupdate=(oldcsrposition!=csrposition || eragscrflag || erascrflag);
  stoupdate|=(oldsweepcount!=sweepcount);
  miscelflag=(oldmainstate!=mainstate || oldavmode!=avmode || 
              olddsplmode!=dsplmode || oldsimp!=simp || storeerase ||
              restactive || normactive || aritactive ||
              gainupdate || modeupdate || stoupdate);
  traceupdate=((dsplmode==INPUTDSPLAY && (i1updated || i2updated)) ||
              markerupdate || stoupdate ||  miscelflag ||
              eragscrflag || erascrflag);
  errmsgupdate=(olderrorstatus!=errorstatus || olditfstate!=itfstate ||
              ((errorstatus!=NOERROR || itfstate==ITFOPEN) && traceupdate));
  textupdate=(erascrflag || eragscrflag || csrupdate || pnupdate || dtupdate ||
              mktupdate || sensupdate || miscelflag);
}


detntraces()
{
  if (trace4==ON)
    return(4);
  else
    if (inputmode==DUAL || (avmode==ALTERNATE && dsplmode==AVDSPLAY))
      return(2);
    else
      return(1);
}


eragscreen()
{
  clrgscr();
  csrblank=1;
  wrres();
  yaxis(oldareaconfig);
  wrset();
  yaxis(areaconfig);
  xaxis();
}

erascreen()
{
  clrscr();
  csrblank=textblank=1;
  wrset();
  yaxis(areaconfig);
  xaxis();
}


xaxis()
{
  int division;
  wrset();
  hline(-4,0,GRAPHICXMAX);
  for (division=1; division<XDIVISIONS; ++division)
    vline((256*division)/XDIVISIONS,-3,-1);
}


yaxis(areaconfig)
{
  uint division;

  vline(-3,0,screenheight[areaconfig]-1);
  for (division=1; division<ydivisions[areaconfig]; ++division)
    hline((screenheight[areaconfig]*division)/ydivisions[areaconfig],-2,-1);
}


newmessage()
{
  newtraces();
  if (errorstatus!=NOERROR)
    writemessage(errormsg);
  else if (itfstate==ITFOPEN)
    writemessage(remotemsg);
}


writemessage(message)
char *message[];
{
  int line,y;
  register int x;
  char *msgline;
  for (line=0; line<3; ++line)
  {
    x=0;
    y=MSGYPOS-8*line;
    msgline=message[line];
    wrrep();
    while (msgline!=0 && *msgline!='\0')
    {
       wchar(x,y,(*msgline)-32);
       msgline++;
       x+=8;
    }
    while (x<=248)
    {
      wchar(x,y,' '-32);
      x+=8;
    }
  }
}


newtraces()
{
  if (dsplmode==INPUTDSPLAY)
      newintraces();
  else
  {
    newavtraces();
    if (mainstate==ANALYSIS && simp==OFF)
      wramarkers();
  }
}


newcursor()
{
  wrcmp();
  wtscrblank();
  blankcursor();
  writecursor();
}


blankcursor()
{
  int csrtop;
  if (!csrblank)
  {
    csrtop=screenheight[areaconfig]-1;
    if (errorstatus!=NOERROR || itfstate==ITFOPEN)
      csrtop-=24;
    vline(oldcsrposition,0,csrtop);
    csrblank=1;
  }
}


writecursor()
{
  int csrtop;
  csrtop=screenheight[areaconfig]-1;
  if (errorstatus!=NOERROR || itfstate==ITFOPEN)
    csrtop-=24;
  vline(csrposition,0,csrtop);
  oldcsrposition=csrposition;    
  csrupdate=csrblank=0;
}


newtext()
{
  if (textblank)
    walltext();
  else
    wseltext();
  textblank=0;
}


walltext()
{
  wfixtext();
  writellm(247,patientid);
  writellm(223,date);
  wswptext();
  wsenstext();
  wcsrtext();
  wmrktext();
}

wswptext()
{
  int i,sweep;
  sweep=sweepcount;
  cswpcnt[5]='\0';
  for (i=0; i<=4; ++i)
    cswpcnt[i]=' ';
  do
  {
    cswpcnt[--i]=sweep%10+'0';
  } while ((sweep/=10)>0);
  writeline(-48,183,cswpcnt);
}


wseltext()
{
  wcsrtext();
  wswptext();
  if (pnupdate)
    writellm(247,patientid);
  if (dtupdate)
    writellm(223,date);
  if (sensupdate || gainupdate || aritactive || restactive)
    wsenstext();
  if (mktupdate || miscelflag)
    wmrktext();
}

wfixtext()
{
  int trace,txtypos;
  writellm(255,"PATIENT:");
  writellm(231,"DATE:");
  writellm(183,"SWP:");
  writellm(207,"CURSOR:");
  for (trace=0; trace<ntraces; ++trace)
  {
    txtypos=255-textoffset[textconfig][trace];
    writellm(txtypos,"---------");
    writeline(-48,txtypos-=32,"/DIV");
  }
}


wsenstext()
{
  int trace,ysenstxt;
  for (trace=0; trace<ntraces; ++trace)
  {
    ysenstxt=231-textoffset[textconfig][trace];
    scrsens(trace);
    writellm(ysenstxt,csens);
  }
}


wcsrtext()
{
  int trace,ycsrtxt;
  xtime(csrposition);
  writellm(199,ctime);
  for (trace=0; trace<ntraces; ++trace)
  {
    ycsrtxt=247-textoffset[textconfig][trace];
    if (dsplmode==AVDSPLAY)
      avxampli(trace,csrposition);
    else
      inxampli(trace,csrposition);
    writellm(ycsrtxt,camplitude);
  }
}


wmrktext()
{
  int trace,ymrktxt;
  for (trace=0; trace<ntraces; ++trace)
  {
    ymrktxt=239-textoffset[textconfig][trace];
    if (trace==mrktrace && mainstate==ANALYSIS && simp==OFF)
      writellm(ymrktxt,"********");
    else
      writellm(ymrktxt,"        ");
  }
}


avxampli(trace,x)
register int trace;
uint x;
{
  register int source;
  int mfactor,mscale,trtype,amplitude,intvar,trnsrc;
  BIT16 *avpointer;
  intvar=0;
  trnsrc=nsources[trace];
  trtype=typavtrace[trace];
  for (source=0; source<trnsrc; ++source)
  {
    avpointer=avptr[srcstores[trace][source]];
    mfactor=mfacarr[trace][source];
    mscale=mscaarr[trace][source];
    if (operators[trace][source]==ADDITIONKEY || trtype==STOTRACE)
        intvar+=(int) ((*(avpointer+x)*mfactor)>>mscale);
    else
        intvar-=(int) ((*(avpointer+x)*mfactor)>>mscale);
  }
  amplitude=(((intvar*2-offsarr[trace])*(1000000>>7))>>8)*estabsensmax(trace);
  if (trtype==NRMTRACE)
     amplitude/=trnsrc;
  itofa(amplitude,camplitude,'V');
  return(amplitude);
}

inxampli(trace,x)
{
  int sens,amplitude;

  if (trace==0)
    sens=fro1sens;
  else
    sens=fro2sens;
  amplitude=((dispbuf[trace+2*x]-128)*1000000)/DOTS1TARDIV;
  amplitude*=sens;
  itofa(amplitude, camplitude,'V');
}


scrsens(trace)
{
  int dispsens;
    dispsens=10000*estabsensmax(trace);
  if (dsplmode==AVDSPLAY)
    dispsens/=dispgain;
  itofa(dispsens*100,csens,'V');
}


xtime(x)
{
  uint time;
  time=(analtime*x)/256;
  itofa((int) time,ctime,'s');
}


itofa(value,string,entity)
char string[],entity;
{
  int i,sign,scale;
  for (i=0; i<=7; ++i)
    string[i]=' ';
  string[i]='\0';
  string[--i]=entity;
  if (value==0)
  {
    string[5]='0';
    return;
  }
  if ((sign=value)<0)
    value= -value;
  if (entity=='V')
    scale=2;
  else
    /*entity=='s'*/
    scale=8;
  while (value>=1000)
  {
    value/=10;
    ++scale;
  }
  string[--i]="pnum kM"[scale/3];
  string[--i]=' ';
  while (value>0)
  {
    if (i==scale%3+3 && i!=5)
      string[--i]='.';
    string[--i]=value%10+'0';
    value/=10;
  }
  if (sign<0)
    string[--i]='-';
  else
    string[--i]=' ';
}


newavtraces()
{
  fladispbufs();
  updtraces();
}


newintraces()
{
  dsplactive=1;
  if (iselect)
  {
    if (i2updated)
    {
      icopy(i2store,dispbuf);
      i2updated=0;
      dsplactive=0;
      updtraces();
    }
  }
  else
  {
    if (i1updated)
    {
      icopy(i1store,dispbuf);
      i1updated=0;
      dsplactive=0;
      updtraces();
    }
    else
      if (olderrorstatus!=errorstatus || olditfstate!=itfstate)
        updtraces();
  }
  dsplactive=0;
}


fladispbufs()
{
  int trace;
  for (trace=0; trace<ntraces; ++trace)
    fldispbuf(trace);
  posmarkers();
}


fldispbuf(trace)
{
  int x,source,sensmax,store,trtype,trnsrc,intvar;
  int maxval,minval;
  uint mscale,dfactor;
  char addtra;
  register uint mfactor;
  register int offset;
  register BIT16 *avpointer;
  register BIT8  *bufptr;
  register int *ibufptr;
  ibufptr=mpbuf.intbuf;
  for (x=0; x<SMPSWP; ++x)
      *(ibufptr++)=0;
  sensmax=estabsensmax(trace);
  trnsrc=nsources[trace];
  for (source=0; source<trnsrc; ++source)
  {
    store=srcstores[trace][source];
    avpointer=avptr[store];
    trtype=typavtrace[trace];
    maxval=0x80000000;	/* largest negative integer */
    minval=0x7fffffff;	/* largest positive integer */
    mscale=17;
    mfactor=(stosens[store]<<(mscale+*sclptr[store]))/sensmax;
    if ((dfactor=(*swpptr[store]))!=0)
      mfactor/=dfactor;
    while (mfactor>0x10000)
    {
      mfactor>>=1;
      --mscale;
    }
    mscale-=8;
    mfacarr[trace][source]=mfactor;  /* save scaling for amplitude display */
    mscaarr[trace][source]=mscale;
    ibufptr=mpbuf.intbuf;
    addtra=(operators[trace][source]==ADDITIONKEY || trtype==STOTRACE);
    for (x=0; x<SMPSWP; ++x)
    {
      intvar= *ibufptr;
      if (addtra)
          intvar+=(int) ((*(avpointer++)*mfactor)>>mscale);
      else
          intvar-=(int) ((*(avpointer++)*mfactor)>>mscale);
/* ignore 1st 10% and last 20% of sweep for trace centring		*/
      if (x > SMPSWP/10 && x < (SMPSWP*8)/10)
      {
        if (intvar>maxval)
          maxval=intvar;
        if (intvar<minval)
          minval=intvar;
      }
      *(ibufptr++)=intvar;
    }
  }
  offset=maxval+minval;
  offsarr[trace]=offset;	/* save offset for amplitude display */
  offset/=2;
  if (trtype==NRMTRACE)
    offset/=trnsrc;
  bufptr=dispbuf+trace;
  ibufptr=mpbuf.intbuf;
  for (x=0; x<SMPSWP; ++x)
  {
    if (trtype==NRMTRACE)
      (*ibufptr)/=trnsrc;
    intvar=128+(((*(ibufptr++)-offset)*DOTS1TARDIV*(int)dispgain)>>14);
    if (intvar>255)
      intvar=255;
    else
      if (intvar<0)
        intvar=0;
   *bufptr=intvar;
   bufptr+=NTRACES;
  }
}


estabsensmax(trace)
{
  int sensmax,source,sens;
  if (dsplmode==INPUTDSPLAY)
  {
    switch (frochannel)
    {
      case I:		sensmax=fro1sens;break;
      case II:		sensmax=fro2sens;break;
      case IANDII:	if (trace==0)
                          sensmax=fro1sens;
			else
			  sensmax=fro2sens;
			break;
    }
  }
  else
  {
    sensmax=0;
    for (source=0; source<nsources[trace]; ++source)
    {
      sens=stosens[srcstores[trace][source]];
      sensmax=(sensmax>sens) ? sensmax : sens;
    }
  }
  return(sensmax);
}


updscreenvars()
{
  oldmainstate=mainstate; oldavmode=avmode;
  olderrorstatus=errorstatus; oldsweepcount=sweepcount;
  olditfstate=itfstate;
  oldntraces=ntraces; oldareaconfig=areaconfig; oldtextconfig=textconfig;
  olddsplmode=dsplmode;
  oldsimp=simp;
  oldanalt=analtime;
  storeerase=0;restactive=0;normactive=0;aritactive=0;
  pnupdate=0;dtupdate=0;markerupdate=0;mktupdate=0;sensupdate=0;
  gainupdate=0;modeupdate=0;analtupdate=0;stoupdate=0;
}
