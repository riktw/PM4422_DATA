#include "extern.h"
#include "itf.h"
#include "6522.h"

/*
 * Interface initialization
 */

itfini()
{
  itfvini();
  if ((VIAPTR->r.inrega&0x10)==0x10)
    itfbaudr=19200;
  else
    itfbaudr=9600;
  aciabaud(itfbaudr);
  rxiena();
}

itfvini()
{
  itfstate=ITFCLOSED;
  rxstate=INIT;
  txstate=RDY;
  rxbufwp=rxbufrp=itfrxbuf;
  itfbufp=itfbuf;
}

/*
 * Interface transmit functions
 */

itfsendc(c)				/* send single character	*/
{
  static char cbuf;			/* local 1-character buffer	*/

  cbuf=c;
  txbufp= &cbuf;
  txnbyte=1;
  txstate=NOTRDY;
  if (!xoff)
    txiena();
}

itfsend(p,n)				/* send character stream	*/
char *p;
{
  txbufp=p;
  txnbyte=n;
  txstate=NOTRDY;
  if (!xoff)
    txiena();
}

itftx()				/* transmit interrupt service function	*/
{
  txnbyte--;
  return(*txbufp++);
}

txrdy()				/* actions when all characters are sent	*/
{
  txidis();
  txstate=RDY;
  switch (rxstate)
  {
  case WTP1SENT:	rxnbyte=0;
			itfbufp=itfbuf;
			rxstate=GETCMD;break;
  case WTP2SENT:	rxnbyte=0;
			itfbufp=itfbuf;
			rxstate=GETDAT;break;
  case WTDTSENT:	cmdrdy();
			break;
  }
}

cmdrdy()			/* ready to accept a new command	*/
{
  itfsendc(PROMPT1);
  rxstate=WTP1SENT;
}

/*
 * Interface receive functions
 */

remote()				/* process received characters	*/
{					/* (called from main loop)	*/
  while (!rxbufempty())
    procrxc(rrxbuf());
}

procrxc(c)				/* process received character	*/
{
  if (rxstate==INIT && c=='\r')
  {
    itfopen();
    itfstate=ITFOPEN;
    xoff=0;				/* ignore xoff's sent until now	*/
    cmdrdy();
  }
  else if (rxstate==GETCMD)		/* command expected		*/
  {
    if (++rxnbyte>MAXCMDLEN)
      itferror();
    else
    {
      *itfbufp++=c;
      if (c=='\r')
      {
        rxstate=GOTCMD;
        doitfcmd();
      }
    }
  }
  else if (rxstate==GETP2)		/* secondary prompt expected	*/
  {
    if (c==PROMPT2)			/* ignore all but prompt	*/
    {
      rxstate=WTDTSENT;
      itfsdata();
    }
  }
  else if (rxstate==GETDAT)		/* data expected		*/
  {
    *itfbufp++=c;
#ifdef ITFDEB
    if (c=='\r')
#else
    if (++rxnbyte==itfnelem)
#endif
    {
      rxstate=GOTDAT;
      itfdatrdy();
    }
  }
  else					/* computer sent something when	*/
    itferror();				/* it shouldn't.		*/
}

itfrx(c)			/* receive interrupt service function	*/
{
  if (c==XOFF)
  {
    txidis();
    xoff=1;
  }
  else if (c==XON)
  {
    xoff=0;
    if (txstate==NOTRDY)
      txiena();
  }
  else if (rxstate!=INIT || c=='\r')
    wrxbuf(c);
}

/*
 * Buffer management functions for circular receive buffer
 */

char *advancep();

wrxbuf(c)			/* write character in receive buffer	*/
{
  if (rxbuffull())
    itferror();
  *rxbufwp=c;
  rxbufwp=advancep(rxbufwp);
}

rrxbuf()			/* read character from receive buffer	*/
{
  int c;

/*  while (rxbufempty())
    ;*/
  if (rxbufempty())
    itferror();
  c= *rxbufrp;
  rxbufrp=advancep(rxbufrp);
  return(c);
}

rxbuffull()					/* receive buffer full	*/
{
  return(advancep(rxbufwp)==rxbufrp);
}

rxbufempty()					/* receive buffer empty	*/
{
  return(rxbufrp==rxbufwp);
}

char *advancep(p)			/* advance buffer pointer	*/
char *p;
{
  if (++p==itfrxbuf+RxBUFLEN)
    p=itfrxbuf;
  return(p);
}

/*
 * Higher level functions: command recognition and execution
 */

doitfcmd()
{
  switch(itfbuf[0])
  {
    case 'R':	rxstate=GETP2;break;	/* wait for secondary prompt	*/
    case 'W':	rwargs();		/* # chars to receive (a.o.)	*/
		itfsendc(PROMPT2);	/* send secondary prompt	*/
		rxstate=WTP2SENT;	/* wait until it is sent	*/
		break;
    case 'I':	rxstate=GETP2;break;	/* wait for secondary prompt	*/
    case 'P':	itfbpush();cmdrdy();break;
    case 'X':	itfexit();break;
    default:	itfnocmd();break;
  }
}

itfsdata()
{
  switch(itfbuf[0])
  {
  case 'R':	itfread();break;
  case 'I':	itfident();break;
  }
}

itfexit()
{
  if (itfbuf[1]=='Z')
    itfreset();
  else
    itfclose();
  itfvini();			/* prepare for next interface open	*/
}

itfnocmd()			/* actions to be performed when an	*/
{				/* invalid command has been received.	*/
  cmdrdy();
}

itfdatrdy()
{
  itfwrite();
  cmdrdy();
}

itferror()
{
  itfclose();
}
