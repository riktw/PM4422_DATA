#include "extern.h"
setpointers()
{
  BIT16 **avdspptr, **swdspptr, **ofdspptr;
  BIT8 **scdspptr;
  char **ovdspptr;

  if (avupdated==1)
  {
    avupdated=0;
    avselect= !avselect; /*setting of avselect must be undividable operation*/
    if (avselect)
    {
      avdspptr=av2ptr;
      swdspptr=swp2ptr;
      scdspptr=scl2ptr;
      ofdspptr=off2ptr;
      ovdspptr=ovf2ptr;
    }
    else
    {
      avdspptr=av1ptr;
      swdspptr=swp1ptr;
      scdspptr=scl1ptr;
      ofdspptr=off1ptr;
      ovdspptr=off2ptr;
    }

    avptr[loactstore]= *avdspptr;
    sweepcount= *(swpptr[loactstore]= *swdspptr);
    sclptr[loactstore]= *scdspptr;
    offptr[loactstore]= *ofdspptr;
    ovfptr[loactstore]= *ovdspptr;
    stoerased[loactstore]=0;

    if (dualactive)
    {
      avptr[hiactstore]= *(avdspptr+1);
      swpptr[hiactstore]= *(swdspptr+1);
      sclptr[hiactstore]= *(scdspptr+1);
      offptr[hiactstore]= *(ofdspptr+1);
      ovfptr[hiactstore]= *(ovdspptr+1);
      stoerased[hiactstore]=0;
    }
  }
}
