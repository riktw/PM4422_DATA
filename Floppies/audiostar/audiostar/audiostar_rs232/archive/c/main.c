#include "extern.h"
/************************************************************************/
/*									*/
/*	Main loop							*/
/*									*/
/************************************************************************/
main()
{
  initialize();
  while (TRUE)
  {
    if (acqstate==RUN && swplimreached)
      stopacquisition();
    while (settingchanged() && !autrep)
      processsetting();
    if (settingchanged())
      processsetting();
    paramtest();
    remote();
    updatescreen();
    setpointers();
  }
}
