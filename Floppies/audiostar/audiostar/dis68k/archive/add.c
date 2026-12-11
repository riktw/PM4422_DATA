#include "globdef.h"

add()
{
  int opm01,opmode,reg1,effaddr,size,opm2,mode,reg2;

  reg1=getinstrbits(3);
  opmode=getinstrbits(3);
  effaddr=getinstrbits(6);
  opm2=opmode>>2;
  opm01=opmode&3;
  mode=effaddr>>3;
  reg2=effaddr&7;

  if (opm2==1 && mode<2 && opm01<3)
  {
    if (mode==0)
      printf("%s%s\t%s,%s",mnems.addx,sizestr[opm01],regs.d[reg2],regs.d[reg1]);
    else
      printf("s%s\t-(%s),-(%s)",mnems.addx,sizestr[opm01],regs.a[reg2],regs.a[reg1]);
  }
  else
  {
    if (opmode==3)
      size=1;
    else
      size=2;

    if (opmode==3 || opmode==7)
    {
      printf("%s%s\t",mnems.adda,sizestr[size]);
      do_eff(0,effaddr,size);
      printf(",%s",regs.a[reg1]);
    }
    else if (opmode>3)
    {
      printf("%s%s\t%s,",mnems.add,sizestr[opm01],regs.d[reg1]);
      do_eff(3,effaddr,opm01);
    }
    else
    {
      printf("%s%s\t",mnems.add,sizestr[opm01]);
      do_eff(0,effaddr,opm01);
      printf(",%s",regs.d[reg1]);
    }
  }
}
