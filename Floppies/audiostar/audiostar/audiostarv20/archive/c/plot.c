#include "extern.h"
#include "6522.h"
#include "froscan.h"
#include "plotter.h"


int paperfetch(),paxis(),plottraces(),printtext();

int (*explarr[4])()=
{
  paperfetch,paxis,plottraces,printtext
};


plot()
{
  int pfunction;
  pabortflag=0;
  powerup();
  for (pfunction=0; pfunction<4 && !plotabort(); ++pfunction)
    (*explarr[pfunction])();
  eject(200+1100-plotxpos);
  ini6522();
  setdipparams(fromode);
}


powerup()
{
  ini6522();
  (*VIAPTR).w.auxcreg=AUXFIXP;
  curpen=PENDOWN;	/* force pen-up action at start */
  cphasexof=cphaseyof=0;
  plinedu(N1STEPS);	/* move down with pen up */
  plineuu(N2STEPS);	/* move up with pen up */
  plinerd(10);		/* move right with pen down */
  plineud(25);		/* move up with pen down */
  plinerd(25);
  plinedd(25);		/* move down with pen down */
  plineld(25);		/* move left with pen down */
  plinerd(25);
  plineru(10);
  plotxpos=plotypos=0;
}


plotabort()
{
  while (settingchanged())
  {
    readinput();
    if (inputtype==KEYPRESSED && inputcontrol==PRINTOUTKEY)
      pabortflag|=1;
  }
  return(pabortflag);
}


eject(steps)
{
  abspos(plotxpos,0);
  plinedu(N2STEPS);
  plineru(steps);
}

pfeed()
{
  if (mainstate==ANALYSIS)
  {
    ini6522();
    (*VIAPTR).w.auxcreg=AUXFIXP;
    eject(200);
    ini6522();
    setdipparams(fromode);
  }
}


ushort axisargs[12]=
{
  DUP,DRIGHT,DLEFT,	/* y-axis, pos. dir. */
  DRIGHT,DDOWN,DUP,	/* x-axis, pos. dir. */
  DDOWN,DLEFT,DRIGHT,	/* y-axis, neg. dir. */
  DLEFT,DUP,DDOWN	/* x-axis, neg. dir. */
};

paxis()
{
  int axis,division,ndivisions,stepsdiv;
  ushort *argptr;
  for (axis=0; axis<4 && !plotabort(); ++axis)
  {
    argptr=axisargs+3*axis;
    if (axis%2==0)	/* y-axisses */
    {
      ndivisions=ydivisions[areaconfig];
      stepsdiv=plotheight[areaconfig]/ndivisions;
    }
    else		/* x_axisses */
    {
      ndivisions=XDIVISIONS;
      stepsdiv=(PLOTXMUL*GRAPHICXMAX)/XDIVISIONS;
    }
    for (division=1; division<=ndivisions; ++division)
    {
      pline(stepsdiv,*argptr,PENDOWN);
      pline(4,*(argptr+1),PENDOWN);
      pline(4,*(argptr+2),PENDOWN);
    }
  }
}

paperfetch()
{
  plineru(1100);
  plinelu(1100);
}

abspos(x,y)
{
  int xposdif,yposdif;
  xposdif=x-plotxpos;
  yposdif=y-plotypos;
  if (xposdif==0 && yposdif==0)
    return;
  if (xposdif>0)
    plineru(xposdif);
  else
    plinelu(-xposdif);
  if (yposdif>0)
    plineuu(yposdif);
  else
    plinedu(-yposdif);
}

pvline(x,y1,y2)
{
  abspos(x,y1);
  if (y2>y1)
    plineud(y2-y1);
  else
    plinedd(y1-y2);
}

phline(y,x1,x2)
{
  abspos(x1,y);
  if (x2>x1)
    plinerd(x2-x1);
  else
    plineld(x1-x2);
}


plottraces()
{
  register int trace;
  uint x,x2,stepsdiv,yoffset;
  register int marknumber,ntramp,otramp,intramp;
  BIT8 *bufptr;
  stepsdiv=plotheight[areaconfig]/ydivisions[areaconfig];
  for (trace=0; trace<ntraces && !plotabort(); ++trace)
  {
    marknumber=0;
    bufptr=dispbuf+trace;
    yoffset=pareaoffset[areaconfig][trace];
    otramp=yoffset+((*bufptr)*stepsdiv)/DOTS1TARDIV;
    abspos(0,otramp);
    if (markerpos(0,trace,marknumber))
    {
      pmarkline(trace,marknumber);
      pmarknum(trace,marknumber);
      ++marknumber;
      abspos(0,otramp);
    }
    for (x=1; x<SMPSWP; ++x)
    {
      x2=PLOTXMUL*x;
      bufptr+=4;
      ntramp=yoffset+((*bufptr)*stepsdiv)/DOTS1TARDIV;
      intramp=(otramp+ntramp)/2;
      plinerd(PLOTXMUL/2);
      pvline(x2-PLOTXMUL/2,otramp,intramp);
      plinerd(PLOTXMUL-PLOTXMUL/2);
      pvline(x2,intramp,ntramp);
      if (markerpos(x,trace,marknumber))
      {
        pmarkline(trace,marknumber);
        pmarknum(trace,marknumber);
        ++marknumber;
        abspos(x2,ntramp);
      }
      otramp=ntramp;
    }
  }
}


markerpos(x,trace,marknumber)
{
  return(marknumber<nmbofmarkers[trace] && x==markx[trace][marknumber]);
}


pmarkline(trace,marknumber)
{
  int mrky1,mrky2;
  mrky1=(PLOTYMUL*marky[trace][marknumber])/PLOTYDIV;
  mrky2=mrky1+pmrklar[areaconfig];
  if (mrky1<0)
  {
    mrky1= -mrky1;
    mrky2= -mrky2;
  }
  pvline(PLOTXMUL*markx[trace][marknumber],mrky1,mrky2);
}


pmarknum(trace,marknumber)
register int trace,marknumber;
{
  char mrknum;
  if (fromode==BAER)
    mrknum=baernums[nmbofmarkers[trace]-1][marknumber]-32;
  else
    mrknum=marknumber+1+16;
  abspos(PLOTXMUL*mknumx[trace][marknumber]+2,
         (PLOTYMUL*mknumy[trace][marknumber])/PLOTYDIV-12);
  pfchar(mrknum);
}
