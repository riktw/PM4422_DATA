/************************************************************************/
/*									*/
/*	Functions for the 6551 Asynchronous Communication Interface	*/
/*	Adapter (ACIA).							*/
/*									*/
/************************************************************************/
#include "extern.h"
#include "6551.h"

static char rxenabl,txenabl;
char in_aciaintr, swabflg;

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
/*
 * Indicate that an instance of aciaintr() is active.
 * This means that the trigger interrupt server and the sample interrupt
 * server are not allowed to do certain things (see intrh.s).
 */
  in_aciaintr = 1;
  status=ACIAPTR[ACIA_SR];

/*
 * If we are on level 6, this means that we interrupted a VIA intr. server.
 * This may mean that a sample intr. is delayed because of this. To be on
 * the safe side, a sweep is thrown away in this case.
 */
  if (getprio() == 6)
    swabflg = 1;

/*
 * More than 1 instance of aciaintr() can be active at the same time. This
 * is caused by the fact that in intrh.s for some actions the intr. prio
 * level is lowered below the acia intr. level. If such an action inter-
 * rupted aciaintr() then the lowered prio level will cause a 2nd acia
 * intr. If the IRQ-bit is low, this means that another instance that oc-
 * curred before setting in_aciaintr has handled the intr. already.
 */
  if (status & IRQ) {
    if (status&(PARERR|FRMERR|OVRERR|RxDCD|RxDSR))
      itferror();			/* interface error handling	*/
    if (rxenabl && (status&RxDRF))
      itfrx(ACIAPTR[ACIA_RDR]);		/* interface receiver		*/
    if (txenabl && (status&TxDRE)) {
      if (txnbyte==0)
	txrdy();			/* transmitter ready		*/
      else
        ACIAPTR[ACIA_TDR]=itftx();	/* interface sender		*/
    }
  }
  in_aciaintr = 0;
}

/*
 * During a 10ms-sweep there is not enough time to handle ACIA-intrs nor-
 * mally. The ACIA is polled while waiting for the end of the sweep. Any
 * ACIA-event, indicated by the IRQ-flag, is temporarily stored as ACIA-
 * status and data. When the sweep has ended, these values are "replayed"
 * through aciareplay(), so that higher levels can take appropriate action.
 */

aciareplay()
{
  char status, data;

  status = *aciardptr++;
  data = *aciardptr++;
  if (status&(PARERR|FRMERR|OVRERR|RxDCD|RxDSR))
    itferror();				/* interface error handling	*/
  if (rxenabl && (status&RxDRF))
    itfrx(data);			/* interface receiver		*/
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
