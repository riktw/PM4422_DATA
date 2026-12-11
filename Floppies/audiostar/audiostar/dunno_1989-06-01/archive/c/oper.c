#include "extern.h"
/************************************************************************/
/*									*/
/*	Operational mode						*/
/*									*/
/************************************************************************/

settingchanged()
{
  return(inrdptr!=inwrptr);
}

processsetting()
{
  readinput();
  switch (inputtype)
  {
    case PARAMSETTING:		if (acqstate==RUN)
				{
				  stopacquisition();
				  setparam();
				  paramcompare();
				}
				else
				  setparam();
				if (mkeycmdstarted)
				  buildmkeycmd();
				break;
    case MISCELCOMMAND:		execmisccmd();
				if (mkeycmdstarted)
				  buildmkeycmd();
				break;
    case KEYPRESSED:		buildmkeycmd();
				if (recognized==NONEYET)
				  execskeycmd();
				break;
  }
}
