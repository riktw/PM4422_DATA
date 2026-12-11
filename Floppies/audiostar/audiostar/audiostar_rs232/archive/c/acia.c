/************************************************************************/
/*									*/
/*	Functions for the 6551 Asynchronous Communication Interface	*/
/*	Adapter (ACIA).							*/
/*									*/
/************************************************************************/
#include "extern.h"
#include "6551.h"

char rxenabl,txenabl;

aciaini()				/* device initialization	*/
{
  register char *aciaptr=ACIAPTR;

  aciaptr[ACIA_RES]=0;			/* programmed reset		*/
  aciaptr[ACIA_CTRL]=CTRLFIX;
  aciaptr[ACIA_CMD]=CMDFIX|RxIDIS|TxIDIS;
  if (aciaptr[ACIA_RDR])		/* empty rx data register	*/
    ;
  if (aciaptr[ACIA_SR])			/* reset DSR/DCD interrupt	*/
    ;
}

aciabaud(baudr)
{
  int bdcode;

  if (baudr==19200)
    bdcode=BD_19K2;
  else
    bdcode=BD_9600;
  ACIAPTR[ACIA_CTRL]=(ACIAPTR[ACIA_CTRL]&~BAUD)|bdcode;
}

aciaintr()				/* interrupt service routine	*/
{
  status=ACIAPTR[ACIA_SR];
  if (status&(PARERR|FRMERR|OVRERR|RxDCD|RxDSR))
    itferror();				/* interface error handling	*/
  if (rxenabl && (status&RxDRF))
    itfrx(ACIAPTR[ACIA_RDR]);		/* interface receiver		*/
  if (txenabl && (status&TxDRE))
  {
    if (txnbyte==0)
      txrdy();				/* transmitter ready		*/
    else
      ACIAPTR[ACIA_TDR]=itftx();	/* interface sender		*/
  }
}

rxiena()				/* enable receive interrupt	*/
{
  ACIAPTR[ACIA_CMD]&= ~RxIDIS;
  rxenabl=1;
}

rxidis()				/* disable receive interrupt	*/
{
  rxenabl=0;
  ACIAPTR[ACIA_CMD]|=RxIDIS;
}

txiena()				/* enable transmit interrupt	*/
{
  ACIAPTR[ACIA_CMD]=(ACIAPTR[ACIA_CMD]&~TxINTR)|TxIENA;
  txenabl=1;
}

txidis()				/* disable transmit interrupt	*/
{
  txenabl=0;
  ACIAPTR[ACIA_CMD]=(ACIAPTR[ACIA_CMD]&~TxINTR)|TxIDIS;
}
