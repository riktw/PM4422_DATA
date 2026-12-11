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

readdip(mode)
{
  char dipbyte;
  leddipword|=0xc000;	/* deselect DIP-switches */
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
  dipbsh(&dipbyte,mode);	/* bit shuffle in assembly routine */
  dipanal=(dipbyte>>5)&0x7; /*0b00000111*/
  diplfil=(dipbyte>>3)&0x3; /*0b00000011*/
  diphfil=(dipbyte>>1)&0x3; /*0b00000011*/
  dipswpl=dipbyte&0x1;      /*0b00000001*/
}
