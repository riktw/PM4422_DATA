#include "extern.h"
/************************************************************************/
/*									*/
/*	Front LED control and DIP-switch reading			*/
/*									*/
/************************************************************************/

ledon(ledid)
{
  leddipword&=~ledid;
  *LEDPTR=leddipword;
}


ledoff(ledid)
{
  leddipword|=ledid;
  *LEDPTR=leddipword;
}

ledsoff()
{
  leddipword|=0x3fff; /* don't affect DIP-switch selection */
  *LEDPTR=leddipword;
}

readdip(mode)		/* read DIP-switch params (unit or interface)	*/
{
  if (scanitf)
    readidip(mode);
  else
    readudip(mode);
}

readudip(mode)			/* read unit DIP-switch parameters	*/
{
  char dipbyte;

  leddipword|=0xc000;			/* deselect DIP-switches	*/
  if (mode==BAER || mode==CERA)
    leddipword&=0xbfff;
  else
    leddipword&=0x7fff;
  *LEDPTR=leddipword;
  if (mode==BAER || mode==ECOCHG)
    dipbyte= ~*DIPRPTR;
  else
    dipbyte=~((*DIPRPTR)>>8);
  leddipword|=0xc000;
  *LEDPTR=leddipword;
  dipbsh(&dipbyte,mode);	/* bit shuffle in assembly routine	*/
  dipanal=(dipbyte>>5)&0x7; /*0b00000111*/
  diplfil=(dipbyte>>3)&0x3; /*0b00000011*/
  diphfil=(dipbyte>>1)&0x3; /*0b00000011*/
  dipswpl=dipbyte&0x1;      /*0b00000001*/
}

readidip(mode)			/* read interface DIP-switch parameters	*/
{
  int index;
  struct itfdip *dipptr;

  dipptr= &itfdips[dipmoind(mode)];
  dipanal=dipptr->anal;
  diphfil=dipptr->hfil;
  diplfil=dipptr->lfil;
  dipswpl=dipptr->swpl;
}

wrtidip()			/* write interface DIP-switch parameter	*/
{
  cpydipps(fromode);
  setdipparams(fromode);
}

dipuicpy()		/* copy unit DIP-switch params to intf. struct	*/
{
  readudip(BAER);
  cpydipps(BAER);
  readudip(CERA);
  cpydipps(CERA);
  readudip(MLR);
  cpydipps(MLR);
  readudip(ECOCHG);
  cpydipps(ECOCHG);
  readudip(fromode);		/* restore params to original values	*/
}

cpydipps(mode)	/* copy current DIP-switch params to intf. struct.	*/
{
  struct itfdip *dipptr;

  dipptr= &itfdips[dipmoind(mode)];
  dipptr->anal=dipanal;
  dipptr->hfil=diphfil;
  dipptr->lfil=diplfil;
  dipptr->swpl=dipswpl;
}

dipmoind(mode)		/* translate mode to index in intf. DIP struct	*/
{
  switch(mode)
  {
  case BAER:	return(0);
  case CERA:	return(1);
  case MLR:	return(2);
  case ECOCHG:	return(3);
  }
}
