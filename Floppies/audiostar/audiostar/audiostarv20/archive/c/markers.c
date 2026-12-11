#include "extern.h"
xmrknumbers()
{
  register int trace,mark;
  register BIT8 *mknump,*markp;
  for (trace=0; trace<NTRACES; ++trace)
  {
    mknump=mknumx[trace];
    markp=markx[trace];

    for (mark=0; mark<nmbofmarkers[trace]; ++mark,++mknump,++markp)
    {
      *mknump= *markp-4;
#ifdef CCMPBUG			/* 68k44 compiler char compare bug	*/
      if ((unsigned int)*markp<4)
        *mknump=0;
      if ((unsigned int)*markp>252)
        *mknump=248;
#else
      if (*markp<4)
        *mknump=0;
      if (*markp>252)
        *mknump=248;
#endif CCMPBUG
    }

   while (mark=xoverlap(trace))
      xshftmknums(trace,mark-1);
  }
}


xoverlap(trace)
{
  for (rmark=0; rmark<nmbofmarkers[trace]; ++rmark)
    if (roverlap(trace))
      return(rmark+1);
  return(0);
}


loverlap(trace)
{
  register BIT8 *mknump;
  if (lmark==0)
    return(0);
  else
  {
    mknump=mknumx[trace]+lmark;
    if (*mknump-*(mknump-1)<8)
    {
      lmark-=1;
      nmark+=1;
      return(1);
    }
    else
      return(0);
  }
}


roverlap(trace)
{
  register BIT8 *mknump;
  if (rmark>=nmbofmarkers[trace]-1)
    return(0);
  else
  {
    mknump=mknumx[trace]+rmark;
    if (*(mknump+1)-*mknump<8)
    {
      rmark+=1;
      nmark+=1;
      return(1);
    }
    else
      return(0);
  }
}


xshftmknums(trace,mark)
{
  lmark=rmark=mark;
  nmark=1;
  while (loverlap(trace) || roverlap(trace))
    xshftset(trace);
}


xshftset(trace)
{
  int rldist,needdist,shldist,shrdist,mark;
  register BIT8 *lmarkp,*rmarkp,*lnump,*rnump;
  lmarkp=(rmarkp=markx[trace])+lmark;
  rmarkp+=rmark;
  lnump=(rnump=mknumx[trace])+lmark;
  rnump+=rmark;
  rldist= *rmarkp-*lmarkp+1;
  needdist=8*nmark;
  shldist=(needdist-rldist)/2;
  if (*lmarkp<shldist)
    shldist= *lmarkp;
  shrdist=needdist-rldist-shldist;
  if (GRAPHICXMAX+1-8-*rmarkp<shrdist)
    shldist=needdist-GRAPHICXMAX-1+*lmarkp;
  *(lnump++)= *lmarkp-shldist;
   for (; lnump<=rnump; ++lnump)
    *lnump= *(lnump-1)+8;
}



posmarkers()
{
  int yoffset,dotsdiv,tramp,bufindex;
  register int trace,marker;
  for (trace=0; trace<ntraces; ++trace)
  {
    yoffset=areaoffset[areaconfig][trace];
    dotsdiv=screenheight[areaconfig]/ydivisions[areaconfig];
    for (marker=0; marker<nmbofmarkers[trace]; ++marker)
    {
      bufindex=trace+markx[trace][marker]*ptrincr;
      tramp=((dispbuf[bufindex]*dotsdiv)/DOTS1TARDIV)+yoffset;
#ifdef CCMPBUG
      if ((unsigned int)dispbuf[bufindex]>127)
#else
      if (dispbuf[bufindex]>127)
#endif
      {
        marky[trace][marker]= -tramp;
        mknumy[trace][marker]= tramp-mrklength-4;
      }
      else
      {
        marky[trace][marker]=tramp;
        mknumy[trace][marker]=tramp+mrklength+11;
      }
    }
  }
}


wramarkers()
{
  wrcmp();
  blankcursor();
  wrmklins();
  wrmknums();
  wrcmp();
  writecursor();
}


wrmknums()
{
  register int trace,mark;
  char mrknum;
  wrrep();
  for (trace=0; trace<ntraces; ++trace)
  {
    for (mark=0; mark<nmbofmarkers[trace]; ++mark)
    {
      if (fromode==BAER)
        mrknum=baernums[nmbofmarkers[trace]-1][mark]-32;
      else
        mrknum=mark+1+16;
      wchar(mknumx[trace][mark],mknumy[trace][mark],mrknum);
    }
  }
}


wrmklins()
{
  register int trace,mark,mrky1,mrky2;
  wrrep();
  for (trace=0; trace<ntraces; ++trace)
  {
    for (mark=0; mark<nmbofmarkers[trace]; ++mark)
    {
      mrky1=marky[trace][mark]+1;
      mrky2=mrky1+mrklength-1;
      if (mrky1<1)
      {
        mrky1= -mrky1;
        mrky2= -mrky2;
      }
      vline(markx[trace][mark],mrky1,mrky2);
    }
  }
}
