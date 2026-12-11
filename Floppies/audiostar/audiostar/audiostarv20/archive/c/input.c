#include "extern.h"
/************************************************************************/
/*									*/
/*	Input formatting						*/
/*									*/
/************************************************************************/

readinput()
{
  register char *lptr;
  lptr=inrdptr;
  inputtype= *lptr;
  inputcontrol= *(lptr+1);
  inputdata= *(lptr+2);
  inputbyte= *(lptr+3);
  if ((lptr+=4)==inbuf+40)
    lptr-=40;
  inrdptr=lptr; /*setting of inrdptr has to be an undividable operation*/
  swppause2 = (inrdptr != inwrptr);
}
