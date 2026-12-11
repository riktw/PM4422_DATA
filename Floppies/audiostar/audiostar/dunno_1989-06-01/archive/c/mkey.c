#include "extern.h"
/************************************************************************/
/*									*/
/*	Recognition and execution of multi key commands			*/
/*									*/
/************************************************************************/

buildmkeycmd()
{
  if (!mkeycmdstarted)
  {
    mkeycmdstarted=1;
    bufferpointer= -1;
    cmdrecognized=0;
    recognized=NONEYET;
  }
  curkey=mkeybuffer[++bufferpointer]=inputcontrol;
  parsecommand();
  if (recognized==CMDERROR)
    setcmderror();
  else
    if (cmdrecognized)
    {
      execcommand();
      if (errorstatus==INVALIDCMD)
        recognized=CMDERROR;
      else
        mkeycmdstarted=cmdrecognized=0;
    }
}


int firstkeyrcogn(),erasercogn(),numcmdrcogn(),pnrcogn(),dtrcogn(),
    operdirrcogn(),sourcercogn(),destinrcogn(),errresrcogn();

int (*parsearr[9])()=
{
  firstkeyrcogn,erasercogn,numcmdrcogn,pnrcogn,dtrcogn,operdirrcogn,
  sourcercogn,destinrcogn,errresrcogn
};


#define	DSYNSTART	(ERRORRESET+1)
#define	DSYN		(ERRORRESET+2)
#define	DSYN2		(ERRORRESET+3)
#define	DSYNCMD		(ERRORRESET+4)

parsecommand()
{
/* patch for desync setting (test version only)				*/
  if (recognized == DSYNSTART)
    dsynrcog1();
  else if (recognized == DSYN)
    dsnumrcog();
  else if (recognized == DSYN2)
    dsnumrc2();
  else
/* end patch								*/
    (*parsearr[recognized-NONEYET])();
}

dsynrcog1()
{
  if (curkey == DIRECTIONKEY)
    recognized = DSYN;
  else
    recognized = CMDERROR;
}

int dsnum1, dsnum2;

dsnumrcog()
{
  if (numeric(curkey)) {
    dsnum1 = keychar(curkey) - '0';
    recognized = DSYN2;
  }
  else
    recognized = CMDERROR;
}

dsnumrc2()
{
  if (numeric(curkey)) {
    cmdrecognized = 1;
    dsnum2 = keychar(curkey) - '0';
    recognized = DSYNCMD;
  }
  else
    recognized = CMDERROR;
}

int cancelerase(),erastor1(),eramrkset(),selsetmarkers(),tracearithmetic(),
    donothing(),donothing(),rescmderror();

int (*execarr[8])()=
{
  cancelerase,erastor1,eramrkset,selsetmarkers,tracearithmetic,donothing,
  donothing,rescmderror
};



execcommand()
{
/* desync patch (test version only)	*/
  if (recognized == DSYNCMD)
    setdesync();
  else
/* end patch	*/
  (*execarr[recognized-CANCERACMD])();
}

setdesync()
{
  desync = 10 * dsnum1 + dsnum2;
  settim3();
  errorstatus = INVALIDCMD;		/* to enforce M- response	*/
  errormsg[0] = "NEW REPR DESYNC (%):";
  errbuf[0] = dsnum1 + '0';
  errbuf[1] = '.';
  errbuf[2] = dsnum2 + '0';
  errbuf[3] = 0;
  errormsg[1] = errbuf;
  errormsg[2] = "PRESS M-";
}

firstkeyrcogn()
{ 
  switch (curkey)
  {
    case ERASEKEY:	recognized=ERASTART;ledon(ERALED);break;
    case NUMKEY1:
    case NUMKEY2:
    case NUMKEY3:
    case NUMKEY4:	recognized=NUMSTART;noperators=0;;break;
    case PNKEY:		recognized=PNSTART;erapatientid();break;
    case DTKEY:		recognized=DTSTART;eradate();dateptr=0;break;
/* for desync test purposes	*/
    case DIRECTIONKEY:
			if (romdesync == 0) {
			  recognized = DSYNSTART; break;
			}	/* else fall thru	*/
/* end patch		*/
    default:		mkeycmdstarted=0;
  }      
}


erasercogn()
{
  switch (curkey)
  {
    case ERASEKEY:	recognized=CANCERACMD;cmdrecognized=1;break;
    case STORE1KEY:
    case STORE2KEY:
    case STORE3KEY:
    case STORE4KEY:	mstore=curkey-STORE1KEY;
			recognized=ERASTOCMD;cmdrecognized=1;break;
    case MARKERKEY:	recognized=ERAMRKSCMD;cmdrecognized=1;break;
    default:		recognized=CMDERROR;break;
  }
}


numcmdrcogn()
{
  switch (curkey)
  {
    case MARKERKEY:		recognized=SLSETMRKCMD;
				mtrace=keynum(mkeybuffer[0])-1;
				cmdrecognized=1;break;
    case ADDITIONKEY:
    case SUBTRACTIONKEY:	recognized=ARITHOPERATOR;
				noperators=1;break;
    case DIRECTIONKEY:		recognized=ARITHDIRECTION;break;
    default:			recognized=CMDERROR;
  }
}


operdirrcogn()
{
  switch (curkey)
  {
    case ADDITIONKEY:
    case SUBTRACTIONKEY:	if (++noperators<=MAXAROPRND-1)
				  recognized=ARITHOPERATOR;
				else
				  recognized=CMDERROR;
				break;
    case DIRECTIONKEY:		recognized=ARITHDIRECTION;break;
    default:			recognized=CMDERROR;
  }
}


sourcercogn()
{
  if (numrcogn())
    recognized=ARITHSOURCE;
  else recognized=CMDERROR;
}


destinrcogn()
{
  if (numrcogn())
  {
    recognized=ARITHCMD;
    cmdrecognized=1;
  }
  else recognized=CMDERROR;
}


errresrcogn()
{
  if (curkey==ERASEKEY)
  {
    recognized=ERRORRESET;
    cmdrecognized=1;
  }
  else
    --bufferpointer;
}


numrcogn()
{
  if (curkey>=1 && curkey<=4)
    return(1);
  else
    return(0);
}


pnrcogn()
{
  if (numeric(curkey))
  {
    if (bufferpointer<=PNLENGTH)
    {
      patientid[bufferpointer-1]=keychar(mkeybuffer[bufferpointer]);
      pnupdate=1;
    }
    if (bufferpointer==PNLENGTH)
    {
      recognized=PNCMD;
      cmdrecognized=1;
    }
  }
  else
  {
    erapatientid();
    recognized=CMDERROR;
  }
}


dtrcogn()
{
  if (numeric(curkey))
  {
    if (bufferpointer<=DTLENGTH)
    {
      date[dateptr++]=keychar(mkeybuffer[bufferpointer]);
      if (dateptr==2 || dateptr==5)
        date[dateptr++]='/';
      dtupdate=1;
    }
    if (bufferpointer==DTLENGTH)
    {
      recognized=DTCMD;
      cmdrecognized=1;
    }
  }
  else
  {
    eradate();
    recognized=CMDERROR;
  }
}


cancelerase()
{
  ledoff(ERALED);
}


eraav()
{
  int store;
  for (store=0; store<NSTORES; ++store)
    erastore(store);
}


erastor1()
{
  erastore(mstore);
}


erastore(store)
register int store;
{
  int i;
  BIT16 *lavptr;
  if (mainstate==ACQUISITION && acqstate!=RUN)
  {
    lavptr=avptr[store];
    for (i=0; i<SMPSWP; ++i)
      *(lavptr++)=0;
    *(swpptr[store])=0;
    *(offptr[store])=0;
    *(ovfptr[store])=0;
    sweepcount= *(swpptr[loactstore]);
    stoerased[store]=1;
    storeerase=1;
    storeparams(store);
    sensupdate=1;
  }
  else setcmderror();
  ledoff(ERALED);
}


eramrkset()
{
  int trace;
  if (mainstate==ANALYSIS && print==OFF && simp==OFF)
    for (trace=0; trace<NTRACES; ++trace)
    {
      nmbofmarkers[trace]=0;
      markerupdate=1;
    }
  else setcmderror();
  ledoff(ERALED);
}


selsetmarkers()
{
  if (mainstate==ANALYSIS && print==OFF && simp==OFF)
  {
    if (mtrace>=detntraces())
    {
      setcmderror();
      return;
    }
    selectmrktrace(mtrace);
    if (csronmarker())
      eramarker();
    else
      if (nmbofmarkers[mrktrace]==MAXMARKERS)
        setcmderror();
      else setmarker();
    xmrknumbers();
  }
  else setcmderror();
}


selectmrktrace(trace)
{
  mrktrace=trace;
  mktupdate=1;
}


setmarker()
{
  register int i,index;
  register int lmrktra=mrktrace;
  index=mrkindex();
  for (i=nmbofmarkers[lmrktra]; i>index; --i)
    markx[lmrktra][i]=markx[lmrktra][i-1];
  markx[lmrktra][index]=csrposition;
  nmbofmarkers[lmrktra]++;
  markerupdate=1;
}


eramarker()
{
  register int i,index;
  register int lmrktra=mrktrace;
  index=mrkindex();
  for (i=index; i<nmbofmarkers[lmrktra]-1; ++i)
    markx[lmrktra][i]=markx[lmrktra][i+1];
  nmbofmarkers[lmrktra]--;
  markerupdate=1;
}


mrkindex()
{
  int i;
  for (i=0; (i<nmbofmarkers[mrktrace] &&
         markx[mrktrace][i]<csrposition);i++)
	;
  return(i);
}


csronmarker()
{
  int index;
  index=mrkindex();
  return(index<nmbofmarkers[mrktrace] &&
      markx[mrktrace][index]==csrposition);
}


tracearithmetic()
{
  register int i,dsttrace;
  if (mainstate==ANALYSIS)
  {
    dsttrace=keynum(mkeybuffer[2*noperators+2])-1;
    typavtrace[dsttrace]=ADDTRACE;
    for (i=0; i<=noperators; ++i)
    {
      srcstores[dsttrace][i]=keynum(mkeybuffer[2*i])-1;
      if (i==0)
        operators[dsttrace][0]=ADDITIONKEY;
      else
        if ((operators[dsttrace][i]=mkeybuffer[2*i-1])!=ADDITIONKEY)
          typavtrace[dsttrace]=SUBTRACE;
    }
    nsources[dsttrace]=noperators+1;
    aritactive=1;
  }
  else
    setcmderror();
}


erapatientid()
{
  int i;
  for (i=0; i<PNLENGTH; ++i)
    patientid[i]=' ';
  patientid[PNLENGTH]='\0';
  pnupdate=1;
}


eradate()
{
  int i;
  for (i=0; i<DTLENGTH+2; ++i)
    date[i]=' ';
  date[DTLENGTH+2]='\0';
  dtupdate=1;
}


donothing()
{
/* at recognition of command "set patient id" and "set date" no actions */
}


rescmderror()
{
  errorstatus=NOERROR;
}


keychar(numkey)
char numkey;
{
  return(keynum(numkey)+'0');
}


keynum(numkey)
char numkey;
{
  if (!numeric(numkey))
    return(-1);
  else
    return(numkey);
}


numeric(keycode)
{
  if (keycode>=0 && keycode<10)
    return(1);
  else
    return(0);
}

setcmderror()
{
  int key,curkey;
  register int errptr;
  register char *wordptr;
  errorstatus=INVALIDCMD;
  errormsg[0]="INVALID COMMAND";
  errormsg[2]="PRESS M-";
  errptr=0;
  ledoff(ERALED);
  for (key=0; key<=bufferpointer; ++key)
  {
    curkey=mkeybuffer[key];
    if (curkey<NCKEYS)  /* keycodes are lower than switch codes */
    {
      wordptr=keywords[curkey];
      while (*wordptr!='\0')
        errbuf[errptr++]= *(wordptr++);
    }
    else
      errbuf[errptr++]='?';
    errbuf[errptr++]=' ';
  }
  errbuf[errptr]='\0';
  errormsg[1]=errbuf;
}
