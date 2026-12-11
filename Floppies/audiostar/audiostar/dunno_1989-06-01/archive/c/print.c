#include "extern.h"
#include "6522.h"
#include "froscan.h"


printtext()
{
  cleartext();
  makegeneral();
  makelatencies();
  if (fromode!=BAER)
    makeamplitudes();
  makestimpars();
  makename();
  printall();
}

cleartext()
{
  register int line,column;
  for (line=0; line<MAXPLINE; ++line)
    for (column=0; column<MAXPCOLUMN; ++column)
      mpbuf.printarray[line][column]=' ';
  plineno= -1;
}


makegeneral()
{
  int reprate;
  char tmpstr[10];
  register int trace;
  register int lpline=plineno;
  register char *tmpptr;

  makeln(++lpline,0,"PATIENT:");
  makeln(lpline,9,patientid);

  makeln(++lpline,0,"DATE   :");
  makeln(lpline,9,date);

  makeln(++lpline,0,"MODE   :");
  makeln(lpline,9,modewords[fromode]);
  itofa(analtime,tmpstr,'s');
  makeln(lpline,15,tmpstr);

  makeln(++lpline,0,"TRACE  :");
  for (trace=0; trace<ntraces; ++trace)
  {
    itoa(trace+1,tmpstr);
    makeln(lpline,15+8*trace,tmpstr);
  }

  makeln(++lpline,0,"PPS    :");
  for (trace=0; trace<ntraces; ++trace)
  {
    tmpptr=tmpstr;
    if (typavtrace[trace]==STOTRACE)
      if ((reprate=storeprate[srcstores[trace][0]])==0)
        tmpptr="   EXT";
      else
        sprintfi(6,reprate,tmpptr);
    else
      tmpptr="   T.A.";
    makeln(lpline,11+8*trace,tmpptr);
  }

  makeln(++lpline,0,"SWEEP  :");
  for (trace=0; trace<ntraces; ++trace)
  {
    tmpptr=tmpstr;
    if (typavtrace[trace]==STOTRACE)
      sprintfi(6,*swpptr[srcstores[trace][0]],tmpptr);
    else
      tmpptr="   T.A.";
    makeln(lpline,11+8*trace,tmpptr);
  }

  makeln(++lpline,0,"DISPLAY:");
  for (trace=0; trace<ntraces; ++trace)
  {
    scrsens(trace);
    makeln(lpline,11+8*trace,csens);
  }

  makeln(++lpline,1,"V/DIV");
  plineno=lpline;
}


makelatencies()
{
  int lat1,lat2,markindex,mrkind1,mrkind2;
  char latspec[2],tmpstr[10];
  register int trace,latency;
  register int lpline=plineno;
  register char *tmpptr;

  makeln(++lpline,0,"LATENCIES:");
  makeln(++lpline,4,"ms");

  for (latency=0; latency<5; ++latency)
  {
    if (fromode==BAER)
      latspec[0]=baernums[4][latency];
    else
      latspec[0]=latency+1+48;
    latspec[1]='\0';
    makeln(++lpline,4,latspec);
    for (trace=0; trace<ntraces; ++trace)
    {
      tmpptr=tmpstr;
      if ((markindex=mrkind(trace,latency))!=255)
      {
        sprintfd(8,
                 ((analtime/10)*markx[trace][markindex])/256,
                 tmpptr);
        makeln(lpline,11+8*trace,tmpptr);
      }
    }
  }

  if (fromode==BAER)
    for (latency=0; latency<3; ++latency)
    {
      switch (latency)
      {
        case 0:	lat1=0;lat2=2;tmpptr="\201 - \203";break;
	case 1: lat1=2;lat2=4;tmpptr="\203 - \205";break;
	case 2:	lat1=0;lat2=4;tmpptr="\201 - \205";break;
      }
      makeln(++lpline,2,tmpptr);
      for (trace=0; trace<ntraces; ++trace)
      {
        tmpptr=tmpstr;
        if ((mrkind1=mrkind(trace,lat1))!=255 &&
            (mrkind2=mrkind(trace,lat2))!=255)
        {
          sprintfd(8,
                   ((analtime/10)*
                     (markx[trace][mrkind2]-markx[trace][mrkind1])
                   )/256,
                   tmpptr);
          makeln(lpline,11+8*trace,tmpptr);
        }
      }
    }
  plineno=lpline;
}

makeamplitudes()
{
  int mrkind1,mrkind2;
  char tmpstr[10];
  register int trace,amplitude;
  register int lpline=plineno;
  register char *tmpptr;

  makeln(++lpline,0,"AMPLITUDES:");
  makeln(++lpline,4,"uV");

  for (amplitude=0; amplitude<4; ++amplitude)
  {
    itoa(amplitude+1,tmpstr);
    makeln(++lpline,2,tmpstr);
    makeln(lpline,4,"-");
    itoa(amplitude+2,tmpstr);
    makeln(lpline,6,tmpstr);
    for (trace=0; trace<ntraces; ++trace)
    {
      tmpptr=tmpstr;
      if ((mrkind1=mrkind(trace,amplitude))!=255 &&
          (mrkind2=mrkind(trace,amplitude+1))!=255)
      {
        sprintfd(8,
                   (
                    avxampli(trace,markx[trace][mrkind2])
                    -avxampli(trace,markx[trace][mrkind1])
                   )/10000,
                 tmpptr);
        makeln(lpline,11+8*trace,tmpptr);
      }
    }
  }
  plineno=lpline;
}


makestimpars()
{
  int pmasklevel;
  char tmpstr[10];
  register int trace;
  register int lpline=plineno;
  register char *tmpptr;

  makeln(++lpline,0,"STIM     :");
  for (trace=0; trace<ntraces; ++trace)
  {
    tmpptr=tmpstr;
    if (typavtrace[trace]==STOTRACE)
      sprintfi(6,stostimlevel[srcstores[trace][0]],tmpptr);
    else
      tmpptr="   T.A.";
    makeln(lpline,11+8*trace,tmpptr);
  }

  makeln(++lpline,0,"MASK     :");
  for (trace=0; trace<ntraces; ++trace)
  {
    tmpptr=tmpstr;
    if (typavtrace[trace]==STOTRACE)
      if ((pmasklevel=stomasklevel[srcstores[trace][0]])== -150)
        tmpptr="   OFF";
      else
        sprintfi(6,pmasklevel+stostimlevel[srcstores[trace][0]],tmpptr);
    else
      tmpptr="   T.A.";
    makeln(lpline,11+8*trace,tmpptr);
  }

  makeln(++lpline,0,"FREQ     :");
  for (trace=0; trace<ntraces; ++trace)
  {
    tmpptr=tmpstr;
    if (typavtrace[trace]==STOTRACE)
    {
      if (stotypestim[srcstores[trace][0]]==CLICK)
        tmpptr="  CLICK";
      else
        sprintfi(6,stofrequency[srcstores[trace][0]],tmpptr);
    }
    else
      tmpptr="   T.A.";
    makeln(lpline,11+8*trace,tmpptr);
  }

  makeln(++lpline,0,"POLARITY :");
  for (trace=0; trace<ntraces; ++trace)
  {
    if (typavtrace[trace]==STOTRACE)
      switch (stopolarity[srcstores[trace][0]])
      {
        case POSPOL:	tmpptr=" +";break;
        case NEGPOL:    tmpptr=" -";break;
        case ALTPOL:    tmpptr="ALT";break;
      }
    else
      tmpptr="T.A.";
    makeln(lpline,14+8*trace,tmpptr);
  }

  makeln(++lpline,0,"L/R EAR  :");
  for (trace=0; trace<ntraces; ++trace)
  {
    if (typavtrace[trace]==STOTRACE)
      if (stoleftright[srcstores[trace][0]]==LSTIM)
        tmpptr=" L";
      else
        tmpptr=" R";
    else
      tmpptr="T.A.";
    makeln(lpline,14+8*trace,tmpptr);
  }

  makeln(++lpline,0,"REJECTS  :");
  for (trace=0; trace<ntraces; ++trace)
  {
    tmpptr=tmpstr;
    if (typavtrace[trace]==STOTRACE)
      sprintfi(6,storejects[srcstores[trace][0]],tmpptr);
    else
      tmpptr="   T.A.";
    makeln(lpline,11+8*trace,tmpptr);
  }
  plineno=lpline;
}


makename()
{
#ifdef	GSI
  makeln(++plineno,0,"GSI 50");
#else
#ifdef MADSEN
  makeln(++plineno,0,"MADSEN  AUDIOSTAR");
#else
  makeln(++plineno,0,"MEDELEC  AUDIOSTAR");
#endif
#endif
}


sprintfd(width,ivalue,ostring)
char *ostring;
{
  char tmpstr[10],decpoint,blast,last;
  int nfracs,i;
  register char *tmpptr;
  sprintfi(width-1,ivalue,ostring);
  tmpptr=ostring+width-3;
  for (i=0; i<2; ++i)
  {
    if (*tmpptr=='-')
    {
      ostring[width-5]='-';
      *tmpptr='0';
    }
    if (*(tmpptr--)==' ')
      *(tmpptr+1)='0';
  }
  blast= *(tmpptr+2);
  last= *(tmpptr+3);
  if (ivalue<0)
    ivalue= -ivalue;
  ivalue/=100;
  nfracs=2;
  while ((ivalue/=10)>0)
    --nfracs;
  tmpptr=ostring;
  while (*(tmpptr++)!='\0')
    ;
  decpoint='.';
  if (nfracs<2)
    last=' ';
  if (nfracs==0)
    blast=decpoint=' ';
  tmpptr-=3;
  *(tmpptr++)=decpoint;
  *(tmpptr++)=blast;
  *(tmpptr++)=last;
  *(tmpptr++)='\0';
}


sprintfi(width,ivalue,ostring)
char *ostring;
{
  int i,j,negflag;
  char tmpstr[10];
  if ((negflag=(ivalue<0)))
    ivalue= -ivalue;
  itoa(ivalue,tmpstr);
  j= -1;
  while (tmpstr[++j]!='\0')
    ;
  for (i=0; i<width-j; ++i)
    *(ostring++)=' ';
  if (negflag)
    *(ostring-1)='-';
  for (j=0; i<width; ++i)
    *(ostring++)=tmpstr[j++];
  *ostring='\0';
}

char mrkindar[MAXMARKERS+1][MAXMARKERS]=
{
  {255,255,255,255,255},
  {255,255,255,255,0},
  {255,255,0,255,1},
  {0,255,1,255,2},
  {0,1,2,255,3},
  {0,1,2,3,4}
};

mrkind(trace,marker)
{
  if (fromode!=BAER)
  {
    if (marker<nmbofmarkers[trace])
      return(marker);
    else
      return(255);
  }
  else
    return(mrkindar[nmbofmarkers[trace]][marker]);
}


makeln(line,column,strptr)
int line,column;
char *strptr;
{
  char pchar;
  while ((pchar= *(strptr++))!='\0')
    mpbuf.printarray[line][column++]=pchar;
}


printall()
{
  int maxpline,yposition,eol;
  char *yposdcrp;
  register int line,column;

  if (fromode==BAER)
  {
    maxpline=MAXBPLINE;
    yposdcrp=baerypos;
  }
  else
  {
    maxpline=MAXNBPLINE;
    yposdcrp=nbaerypos;
  }
  yposition=470;
  for (line=0; line<maxpline && !plotabort(); ++line)
  {
    eol=findeol(line);
    if (line%2 == 0)
    {
      abspos(525,(yposition-= *(yposdcrp+line)));
      for (column=0; column<=eol; ++column)
        pfchar(mpbuf.printarray[line][column]-32);
    }
    else
    {
      abspos(525+(eol+1)*PCHARWIDTH,(yposition-= *(yposdcrp+line)));
      for (column=eol; column>=0; --column)
        prchar(mpbuf.printarray[line][column]-32);
    }
  }
}

findeol(line)
{
  register int column;
  column=MAXPCOLUMN-1;
  while (mpbuf.printarray[line][column--]==' ')
	;
  return(column+1);
}
