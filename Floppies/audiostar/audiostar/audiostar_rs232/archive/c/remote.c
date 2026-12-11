#include "extern.h"

itfopen()
{
  scanoff=1;			/* don't scan keys or switches		*/
  sweeppause=1;
  itfscan();			/* scan tables filled by W and P com-	*/
				/* mand, not switch/key tables.		*/
  sweeppause=0;			/* must acquisition really continue??	*/
}

itfident()
{
  itfsend(&deviceid,64);
}

itfclose()
{
  scanoff=1;
  unitscan();			/* scan unit controls, not interface	*/
				/* tables.				*/
}

itfreset()
{
  restart();			/* assembly routine			*/
}

itfread()
{
  rwargs();
  if (itfarray>=1 && itfarray<=4 && acqstate==RUN) /* if store data or	*/
    return;			/* params: wait till end of acquisition	*/
  itfrdata();
  itfsend(itfbuf,txnbyte);
}

itfwrite()
{
  if (itfarray>=1 && itfarray<=4 && acqstate==RUN) /* if store data or	*/
    return;			/* params: wait till end of acquisition	*/
  itfwdata();
}

itfbpush()
{
  int nkeys,key,keynum;
  char kpress,krelse,nmomflg,sign;

  nkeys=pargs();
  kpress=0;
  krelse=0;
  for (key=0; key<nkeys; key++)	/* press/release the specified keys	*/
  {
    keynum=itfkeys[key];
    if (keynum<0)
    {
      sign=1;
      keynum= -keynum;
    }
    else
      sign=0;
    if (keynum==0 || keynum>NKEYS)
      continue;
    nmomflg|= !momentkey(keynum);
    keynum=krcode[keynum];		/* recode to internal key codes	*/
    if (sign)
    {
      keynum= -keynum;
      krelse=1;
    }
    else
      kpress=1;
    keypr(keynum);
  }
  if (kpress && nmomflg)
    while (!settingchanged())	/* If not a momentary function, wait	*/
      ;				/* until change noticed before relea-	*/
				/* sing the key.			*/
  else if (krelse)		/* if released, noticing is not signal-	*/
    waitms(100);		/* led: wait a reasonable time.		*/

  for (key=0; key<nkeys; key++)	/* release the pressed keys that don't	*/
  {				/* have a momentary function.		*/
    keynum=itfkeys[key];
    if (keynum>0 && keynum<=NKEYS && !momentkey(keynum))
      keypr(-krcode[keynum]);
  }
  waitms(100);			/* and wait again			*/
}

char *argp;

rwargs()
{
  argp= &itfbuf[1];
  if (*argp!=' ')
    argp++;
  itfarray=rwarg(0);
  itfselem=rwarg(0);
  itfnelem=rwarg(1);
  itfelind=rwarg(1);
}

rwarg(dflt)
{
  int sign,numflg,argval;

  while (!isdelim(*argp) && *argp!='\r')	/* find last delimiter	*/
    argp++;					/* before value.	*/
  if (*argp=='\r')		/* value not supplied, return default.	*/
    return(dflt);
  sign=0;
  argp++;
  if (*argp=='-')
  {
    sign=1;
    argp++;
  }
  argval=0;
  numflg=0;
  while (!isdelim(*argp) && *argp!='\r')
  {
    if (isdigit(*argp))
    {
      argval=argval*10+*argp-'0';
      numflg=1;
    }
    argp++;
  }
  if (!numflg)			/* if no value or only illegal value	*/
    return(dflt);		/* characters, return default.		*/
  if (sign)
    argval= -argval;
  return(argval);
}

pargs()
{
  int nkeys,sign,numflg,argval;

  argp= &itfbuf[1];
  nkeys=0;
  while (nkeys<MAXKEYS)
  {
    while (!isdelim(*argp) && *argp!='\r')
      argp++;
    if (*argp=='\r')
      return(nkeys);
    argp++;
    sign=0;
    if (*argp=='-')
    {
      sign=1;
      argp++;
    }
    numflg=0;
    argval=0;
    while (!isdelim(*argp) && *argp!='\r')
    {
      if (isdigit(*argp))
      {
        argval=argval*10+*argp-'0';
        numflg=1;
      }
      argp++;
    }
    if (numflg)
    {
      if (sign)
        argval= -argval;
      itfkeys[nkeys++]=argval;
    }
  }
  return(nkeys);
}

momentkey(keynum)
{
  if (keynum<0)
    keynum= -keynum;
  return(keynum==2 || keynum==3);	/* only cursor keys are momen-	*/
}					/* tary.			*/

isdigit(c)
{
  return(c>='0' && c<='9');
}

isdelim(c)
{
  return((c>=0x20 && c<=0x2f) || (c>=0x3a && c<=0x3f));
}

itfrdata()
{
  int elem,eelem,minelem,maxelem;

  txnbyte=0;
  if (itfarray<0 || itfarray>4)
    return;
  minelem=liml[itfarray];
  maxelem=limh[itfarray];
  eelem=itfselem+itfnelem*itfelind;
#ifdef ITFDEB
  itfbuf[txnbyte++]='\r';
  itfbuf[txnbyte++]='\n';
#endif ITFDEB
  for (elem=itfselem; elem<eelem && elem<=maxelem && elem>=minelem;
        elem+=itfelind)
    sendelem(getelem(itfarray,elem));
#ifdef ITFDEB
  itfbuf[txnbyte++]='\r';
  itfbuf[txnbyte++]='\n';
#endif ITFDEB
}

getelem(array,elem)			/* get parameter/data element	*/
{
  if (array==0)				/* machine set-ups		*/
    return(itfrmachp(elem));
  else if (array<=4)
    return(itfrstopd(array-1,elem));	/* store parameters/data	*/
  else
    return(-1);				/* invalid array		*/
}

sendelem(elval)
{
#ifdef ITFDEB
  int hinib,lonib;

  lonib=(elval&0xf)+'0';
  if (lonib>'9')
    lonib+='A'-'9'-1;
  hinib=((elval>>4)&0xf)+'0';
  if (hinib>'9')
    hinib+='A'-'9'-1;
  itfbuf[txnbyte++]=hinib;
  itfbuf[txnbyte++]=lonib;
  itfbuf[txnbyte++]=' ';
#else
  itfbuf[txnbyte++]=elval;
#endif ITFDEB
}

itfrmachp(elem)
{
  if (elem==0)
    return(-1);				/* invalid element		*/

  if (elem>0)
    return(itfrstmp(elem));		/* stimulation parameters	*/
  else
    return(itfracqp(elem));		/* acquisition parameters	*/
}

itfrstopd(store,elem)			/* store parameters/data	*/
{
  if (elem>=0)
    return(itfrstod(store,elem));	/* store data			*/
  else
    return(itfrstop(store,elem));	/* store parameters		*/
}

itfrstmp(elem)			/* machine stimulation parameters	*/
register int elem;
{
  register int elval;

  if (typestim==CLICK)
    switch(elem)
    {
    case 1:	elval=1;break;			/* click		*/
    case 2:	elval=0;break;			/* duration fixed	*/
    case 3:					/* side			*/
		elval=(chancode==LSTIM)?0:1;break;
    case 4:					/* polarity		*/
		if (fropolarity==POSPOL)
		  elval=0;
		else if (fropolarity==ALTPOL)
		  elval=1;
		else
		  elval=2;
		break;
    case 5:					/* stim level		*/
		elval=index1(frostimlevel,stimlarray,12);break;
    case 6:					/* mask level		*/
		elval=index2(masklevel,masklarray,7);break;
    default:	elval= -1;			/* invalid element	*/
    }
  else
    switch(elem)				/* tone burst		*/
    {
    case 1:	elval=2;break;			/* tone burst		*/
    case 2:					/* duration		*/
    case 7:					/* rise/fall		*/
		elval=(typestim==SHORTTONE)?0:1;break;
    case 3:					/* side			*/
		elval=(chancode==LSTIM)?0:1;break;
    case 4:					/* polarity		*/
		elval=index1(fropolarity,polarray,3);break;
    case 5:					/* stim level		*/
		elval=index1(frostimlevel,stimlarray,12);break;
    case 6:					/* mask level		*/
		elval=index1(frostimlevel,stimlarray,12);break;
    case 8:					/* frequency		*/
		elval=index2(frofrequency,freqarray,6);break;
    default:	elval= -1;			/* invalid element	*/
    }
  return(elval);
}


itfracqp(elem)			/* machine acquisition parameters	*/
register int elem;
{
  register int elval;

  if (elem<=-1 && elem>=-22)		/* miscellaneous parameters	*/
    switch(elem)
    {
    case -1:					/* channel 1 gain	*/
		elval=index1(fro1sens,sensarray,6);break;
    case -2:					/* channel 2 gain	*/
		elval=index1(fro2sens,sensarray,6);break;
    case -3:	elval=255;break;		/* reserved		*/
    case -4:	elval=255;break;		/* reserved		*/
    case -5:					/* high filter		*/
		elval=index1(hfiltcode,hfiltcarray,4);break;
    case -6:					/* low filter		*/
		elval=index1(lfiltcode,lfiltcarray,4);break;
    case -7:					/* architecture		*/
		if (frochannel==I)
		  elval=0;
		else if (frochannel==IANDII)
		  elval=1;
		else
		  elval=2;
		break;
    case -8:					/* analysis time	*/
		elval=index2(analtime/1000,analtarray,8);break;
    case -9:	elval=255;break;		/* reserved		*/
    case -10:					/* sweep limit		*/
		elval=(sweeplimit==1024);break;
    case -11:					/* repetition rate	*/
		elval=index1(froreprate,reprarray,9);break;
    case -12:	elval=(acqstate==STIM);break;	/* stim continuous	*/
    case -13:					/* auto reject		*/
		elval=(overloadreject==ON);break;
    case -14:					/* display gain		*/
		elval=index1(dispgain,gainarray,6);break;
    case -15:					/* averaging type	*/
		elval=avmode;break;
    case -16:					/* mode			*/
		elval=index1(fromode,modearray,4);break;
    case -17:					/* interface baud rate	*/
		elval=(itfbaudr==9600)?0:1;
    case -18:	elval=0;break;			/* hardware status	*/
    case -20:	elval=csrposition;break;	/* cursor  pos lo byte	*/
    case -21:	elval=255;break;		/* spare		*/
    case -22:	elval=255;break;		/* spare		*/
    }
    else if (elem<=-23 && elem>=-42)		/* marker positions	*/
    {
      int mark,trace;

      elem= -elem-23;
      mark=elem/4;
      trace=elem%4;
      if (mark<nmbofmarkers[trace])		/* if marker set	*/
        elval=markx[trace][mark];
      else
        elval= -1;				/* unset: -1		*/
    }
    else
      elval= -1;				/* invalid element	*/
  return(elval);
}

itfrstop(store,elem)			/* store parameters		*/
register int store,elem;
{
  register int elval;

  if (elem<-11)
    return(-1);

  switch(elem)
  {
  case -1:
  case -2:	elval= *swpptr[store];		/* average count	*/
		if (elem==-1)
		  elval>>=8;			/* high byte		*/
		else
		  elval&=0xff;			/* low byte		*/
		break;
  case -3:					/* amplifier gain	*/
		elval=index1(stosens[store],sensarray,6);break;
  case -4:					/* high filter		*/
		elval=stohfilt[store];break;
  case -5:					/* low filter		*/
		elval=stolfilt[store];break;
  case -6:					/* analysis time	*/
  case -7:
		elval=stoanalt[store];break;
  case -8:					/* repetition rate	*/
		elval=index1(storeprate[store],reprarray,9);break;
  case -9:	elval=stoavmode[store];break;	/* averaging type	*/
  case -10:					/* architecture		*/
		elval=stochannel[store];
		if (elval==I)
		  elval=0;
		else if (elval==II)
		  elval=2;
		else
		  elval=1;
		break;
  case -11:	elval= *sclptr[store];break;	/* scale factor		*/
  }
  return(elval);
}

itfrstod(store,elem)				/* store data		*/
{
  int elval;

  if (elem>=SMPSWP*2)
    return(-1);
  elval= ((char *)avrptr[store])[elem];
  return(elval);
}

itfwdata()
{
  int elem,ielem,eelem,minelem,maxelem,elval;

  if (itfarray<0 || itfarray>4)
    return;
  minelem=liml[itfarray];
  maxelem=limh[itfarray];
  eelem=itfselem+itfnelem*itfelind;
  rxnbyte=0;
  for (elem=itfselem; elem<eelem && elem<=maxelem && elem>=minelem;
        elem+=itfelind)
  {
    elval=recelem();
    putelem(itfarray,elem,elval);
/*
 * If writing store data with element index not 1, interpolate by
 * repeating the value.
 */
    if (itfarray>=1 && itfarray<=4 && elem>=0 && itfelind!=1)
      for (ielem=elem;
           ielem<elem+itfelind && ielem<=maxelem && ielem>=minelem; ielem++)
        putelem(itfarray,ielem,elval);
  }
}

putelem(array,elem,elval)		/* get parameter/data element	*/
{
  if (array==0)				/* machine set-ups		*/
    itfwmachp(elem,elval);
  else if (array<=4)
    itfwstopd(array-1,elem,elval);	/* store parameters/data	*/
}

recelem()
{
  int hinib,lonib,elval;

#ifdef ITFDEB
  hinib=itfbuf[rxnbyte++]-'0';
  if (hinib>9)
    hinib-='A'-'0'-10;
  lonib=itfbuf[rxnbyte++]-'0';
  if (lonib>9)
    lonib-='A'-'0'-10;
  elval=(hinib<<4)+lonib;
  rxnbyte++;
#else
  elval=itfbuf[rxnbyte++];
#endif ITFDEB
  return(elval);
}

itfwmachp(elem,elval)
{
  if (elem==0)
    return;				/* invalid element		*/

  if (elem>0)
    itfwstmp(elem,elval);		/* stimulation parameters	*/
  else
    itfwacqp(elem,elval);		/* acquisition parameters	*/
}

itfwstopd(store,elem,elval)		/* store parameters/data	*/
{
  if (elem>=0)
    itfwstod(store,elem,elval);		/* store data			*/
  else
    itfwstop(store,elem,elval);		/* store parameters		*/
}

itfwstmp(elem,elval)		/* machine stimulation parameters	*/
register int elem,elval;
{
  if (acqstate==RUN)
    stopacquisition();
  if (typestim==CLICK)
    switch(elem)
    {
    case 1:	if (elval==2)			/* stim type		*/
			wrswi(16,1);		/* tone burst 1		*/
		break;
    case 3:	wrswi(18,elval);break;		/* side			*/
    case 4:	wrswi(19,elval);break;		/* polarity		*/
    case 5:     wrswi(20,elval);break;		/* stim level		*/
    case 6:	wrswi(21,elval);break;		/* mask level		*/
    }
  else
    switch(elem)				/* tone burst		*/
    {
    case 1:	if (elval==1)			/* stim type		*/
			wrswi(16,0);		/* click		*/
		break;
    case 2:					/* duration		*/
		if (elval==0)
		  wrswi(16,1);			/* tone burst 1		*/
		else if (elval==1)
		  wrswi(16,2);			/* tone burst 2		*/
		break;
    case 3:	wrswi(18,elval);break;		/* side			*/
    case 4:	wrswi(19,elval);break;		/* polarity		*/
    case 5:     wrswi(20,elval);break;		/* stim level		*/
    case 6:	wrswi(21,elval);break;		/* mask level		*/
    case 8:	wrswi(23,elval);break;		/* frequency		*/
    }
}


itfwacqp(elem,elval)		/* machine acquisition parameters	*/
register int elem,elval;
{
  if (elem<=-1 && elem>=-22)		/* miscellaneous parameters	*/
  {
    if (acqstate==RUN)
      stopacquisition();
    switch(elem)
    {
    case -1:	wrswi(0,elval);break;		/* channel 1 gain	*/
    case -2:	wrswi(1,elval);break;		/* channel 2 gain	*/
    case -5:					/* high filter		*/
		diphfil=elval;wrtidip();break;
    case -6:					/* low filter		*/
		diplfil=elval;wrtidip();break;
    case -7:	wrswi(6,elval);break;		/* architecture		*/
    case -8:					/* analysis time	*/
		dipanal=elval;wrtidip();break;
    case -10:					/* sweep limit		*/
		dipswpl=elval;wrtidip();break;
    case -11:	wrswi(10,elval);break;		/* repetition rate	*/
    case -12:	if ((elval==0 && acqstate==STIM)/* stim continuous	*/
		    || (elval==1 && acqstate==STOP))
		  stimstartstop();		/* stim continuous	*/
    case -13:	wrswi(12,elval);break;		/* auto reject		*/
    case -14:	wrswi(13,elval);break;		/* display gain		*/
    case -15:					/* averaging type	*/
                if (elval==0)
		  diravmode();			/* direct averaging	*/
		else if (elval==1)
		  altavmode();			/* alternate averaging	*/
		break;
    case -16:	wrswi(15,elval);break;		/* mode			*/
    }
  }
}

itfwstop(store,elem,elval)		/* store parameters		*/
register int store,elem,elval;
{
  if (acqstate==RUN && (store==loactstore || store==hiactstore))
    stopacquisition();
  switch(elem)
  {
  case -1:					/* av.count, hi byte	*/
  case -2:					/* av.count, lo byte	*/
		((char *)swpptr[store])[-elem-1]=elval;
		sweepcount= *swpptr[loactstore];
		break;
  case -3:					/* sensitivity		*/
		stosens[store]=sensarray[elval];
		sensupdate=1;
		break;
  case -4:					/* high filter		*/
		stohfilt[store]=elval;break;
  case -5:					/* low filter		*/
		stolfilt[store]=elval;break;
  case -6:					/* analysis time	*/
		stoanalt[store]=elval;
		analtupdate=1;
		break;
  case -8:					/* repetition rate	*/
		storeprate[store]=reprarray[elval];break;
  case -9:					/* averaging type	*/
		stoavmode[store]=elval;break;
  case -10:					/* architecture		*/
		stochannel[store]=elval;break;
  case -11:					/* store scale factor	*/
		*sclptr[store]=elval;
		stoupdate=1;
		break;
  }
  stoerased[store]=0;
}

itfwstod(store,elem,elval)			/* store data		*/
{
  if (elem>=SMPSWP*2)
    return;
  if (acqstate==RUN && (store==loactstore || store==hiactstore))
    stopacquisition();
  ((char *)avptr[store])[elem]=elval;
  stoerased[store]=0;
  stoupdate=1;
}

index1(parval,valarr,nelem)		/* find index in char array	*/
register char *valarr;
{
  int index;

  for (index=0; index<nelem; index++)
    if (valarr[index]==parval)
      return(index);
  return(-1);
}

index2(parval,valarr,nelem)		/* find index in short array	*/
register short *valarr;
{
  int index;

  for (index=0; index<nelem; index++)
    if (valarr[index]==parval)
      return(index);
  return(-1);
}
