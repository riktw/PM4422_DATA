/*	state variables		*/
extern int mainstate,acqstate,simp,trace4,print,overloadreject;
extern int dsplswitch,dsplmode,inputmode,avmode;
extern int dualactive;
extern int sweepactive;
extern int dsplactive;
extern int sweepena,sweeppause,swppause2;
extern uint sweepcount,sweeplimit,swplimreached;
extern uint analtime;						/* us */

/*	front parameters	*/
extern int fromode;
extern int fro1sens,fro2sens;					/* uV/DIV */
extern int frochannel;
extern int froreprate;						/* pps */
extern int frostimlevel;
extern int fropolarity;
extern int frofrequency;					/* Hz */
extern int freqindex,repindex,typeindex;
extern int trigsource;


/*	extra frequency variables	*/
extern int tfrequency, tfreqindex, tfreqcode;
/*	extra polarity variables	*/
extern int tpolarity, tpolcode;
/*	reprate desync percentage	*/
extern int desync;

/*	DIP-parameters	*/
extern int dipanal,diphfil,diplfil,dipswpl;


/*	averager stores		*/
extern BIT16 avstore[NSTORES+2][SMPSWP]; /* 2 extra for update during */
extern BIT16 stosweep[NSTORES+2];	 /* display */
extern BIT8 stoscale[NSTORES+2];
extern BIT16 stooffset[NSTORES+2];
extern char  stoovflw[NSTORES+2];

/*	pointers to av-stores, used for av-update during display	*/
extern BIT16 *avptr[NSTORES];
extern BIT16 *av1ptr[2],*av2ptr[2],*avrptr[2];
extern BIT16 *swpptr[NSTORES],*swp1ptr[2],*swp2ptr[2],*swprptr[2];
extern BIT16 *offptr[NSTORES],*off1ptr[2],*off2ptr[2],*offrptr[2];
extern BIT8 *sclptr[NSTORES], *scl1ptr[2],*scl2ptr[2],*sclrptr[2];
extern char *ovfptr[NSTORES],*ovf1ptr[2],*ovf2ptr[2],*ovfrptr[2];
extern int avselect,avupdate;


/*	averager store parameters	*/
extern BIT8 storeprate[NSTORES],stostimlevel[NSTORES];
extern BIT8 stosens[NSTORES],stomode[NSTORES];
extern BIT8 stoerased[NSTORES];
extern BIT16 storejects[NSTORES];
extern short stomasklevel[NSTORES];
extern BIT16 stoleftright[NSTORES];
extern ushort stofrequency[NSTORES];
extern BIT8 stopolarity[NSTORES];
extern int stofillmode[NSTORES];
extern int stotypestim[NSTORES];
extern char stochannel[NSTORES];
extern char stoavmode[NSTORES];
extern char stolfilt[NSTORES],stohfilt[NSTORES],stoanalt[NSTORES];

/*	displaybuffers		*/
extern BIT8 dispbuf[NTRACES*SMPSWP];
extern int ptrincr;


/*	input stores	*/
extern BIT8 i1store[NCHANNELS*SMPSWP],i2store[NCHANNELS*SMPSWP];
extern int i1updated,i2updated,iselect;


/*	multi-key commands	*/
extern int mkeycmdstarted,recognized;
extern int cmdrecognized,bufferpointer,noperators;
extern BIT8 mkeybuffer[12];
extern int curkey;
extern int dateptr;
extern int mstore,mtrace;


/*	active store selection	*/
extern int selstore,lostore,histore,loactstore,hiactstore;


/*	screen related variables	*/
extern int oldmainstate,oldavmode,olddsplmode,oldsimp;
extern int oldsweepcount,oldcsrposition,oldntraces,oldareaconfig;
extern int oldtextconfig,olderrorstatus;
extern int olditfstate;
extern uint oldanalt;
extern int ntraces;
extern int eragscrflag,erascrflag,miscelflag;
extern int csrblank,textblank;
extern int areaconfig,textconfig;
extern int textupdate,traceupdate,errmsgupdate,markerupdate,csrupdate;
extern int pnupdate,dtupdate,mktupdate,sensupdate,gainupdate,modeupdate;
extern int analtupdate,stoupdate;
extern int restactive,normactive,aritactive,storeerase;
extern uint csrposition;
extern uint dispgain;
extern char patientid[PNLENGTH+1],date[DTLENGTH+3];
extern char ctime[9],camplitude[9],csens[9],cswpcnt[9];
extern int mfacarr[NTRACES][MAXAROPRND],mscaarr[NTRACES][MAXAROPRND];
extern int offsarr[NTRACES];

/*	markers			*/
extern int mrktrace;
extern int mrklength;
extern BIT8 nmbofmarkers[NTRACES],markx[NTRACES][MAXMARKERS],
            mknumx[NTRACES][MAXMARKERS];
extern short marky[NTRACES][MAXMARKERS],mknumy[NTRACES][MAXMARKERS];
extern int rmark,lmark,nmark;


/*	trace arithmatic	*/
extern BIT8 nsources[NTRACES],srcstores[NTRACES][MAXAROPRND];
extern BIT8 typavtrace[NTRACES];
extern char operators[NTRACES][MAXAROPRND];


/*	error handling		*/
extern int errorstatus;
extern char *errormsg[3],errbuf[32];


/*	global interrupt enables	*/
extern char ienaflags;


/*	front scanning		*/
extern char inbuf[BUFLEN],*inrdptr,*inwrptr;
extern char inputtype,inputcontrol,inputdata,inputbyte;
extern ushort scancount;
extern int autrep;


/*	LED control	*/
extern BIT16 leddipword;


/*	preamplifier	*/
extern sens1code,sens2code,lfiltcode,hfiltcode;


/*	stimulator	*/
extern int typestim,masklevel;
extern BIT16 stimlrcode,stimllcode;
extern BIT16 typecode,polcode,freqcode,chancode,stimword,ostimword;
extern int curpol,swpspol,swpsto;
extern BIT8 tim2nl;
extern char stimidata;


/*	plotter		*/
extern char cphasexof,cphaseyof;
extern int plotxpos,plotypos;
extern char curpen;
extern int pabortflag;

/*	printout	*/
extern int plineno;

/*	multi-purpose buffer	*/
extern union
{
/*  BIT8 altbuf[NCHANNELS*SMPSWP]; /* buffer for 1st sweep in alt. averaging */
  int intbuf[SMPSWP];		/* intermediate buffer for display */
  char printarray[MAXPLINE][MAXPCOLUMN]; /* buffer for printout */
} mpbuf;

/*	acia			*/
extern int status;
extern char *aciardptr;

/*	computer interface	*/
#include "itf.h"
extern int itfstate,rxstate,txstate,itfcmd,itfbaudr;
extern int txnbyte,rxnbyte;
extern char *rxbufwp,*rxbufrp,*txbufp,*itfbufp;
extern char scanoff,scanitf,xoff,itferr,itfbflg;
extern int itfarray,itfselem,itfnelem,itfelind;
extern int itfsnelem,itfrnelem;
extern int itfkeys[MAXKEYS];
extern char itfbuf[RxBUFLEN];
extern char itfrxbuf[RxBUFLEN];
extern struct itfdip
{
  int anal,hfil,lfil,swpl;
} itfdips[NMODES];
