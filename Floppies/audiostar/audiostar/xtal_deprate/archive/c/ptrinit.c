#include "extern.h"
/* Not used. Actually used is a hand-optimized assembler version of
 * this function: s/ptrini.s
 */
ptrinit()
{
  int x;
  for (x=0; x<NSTORES; ++x)
  {
    avptr[x]=avstore[x];
    swpptr[x]= &stosweep[x];
    sclptr[x]= &stoscale[x];
    offptr[x]= &stooffset[x];
    ovfptr[x]= &stoovflw[x];
  }
  av1ptr[0]=avstore[0];
  av1ptr[1]=avstore[1];
  av2ptr[0]=avstore[4];
  av2ptr[1]=avstore[5];
  avrptr[0]=avstore[0];
  avrptr[1]=avstore[1];
  swp1ptr[0]= &stosweep[0];
  swp1ptr[1]= &stosweep[1];
  swp2ptr[0]= &stosweep[4];
  swp2ptr[1]= &stosweep[5];
  swprptr[0]= &stosweep[0];
  swprptr[1]= &stosweep[1];
  scl1ptr[0]= &stoscale[0];
  scl1ptr[1]= &stoscale[1];
  scl2ptr[0]= &stoscale[4];
  scl2ptr[1]= &stoscale[5];
  sclrptr[0]= &stoscale[0];
  sclrptr[1]= &stoscale[1];
  off1ptr[0]= &stooffset[0];
  off1ptr[1]= &stooffset[1];
  off2ptr[0]= &stooffset[4];
  off2ptr[1]= &stooffset[5];
  offrptr[0]= &stooffset[0];
  offrptr[1]= &stooffset[1];
  ovf1ptr[0]= &stoovflw[0];
  ovf1ptr[1]= &stoovflw[1];
  ovf2ptr[0]= &stoovflw[4];
  ovf2ptr[1]= &stoovflw[5];
  ovfrptr[0]= &stoovflw[0];
  ovfrptr[1]= &stoovflw[1];
}
