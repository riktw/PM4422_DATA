/*
 * Versie voor experimenten met codegenerator
 */
/* host_asld.c					J.Berger 27-maart-1986.
 * Last update: 3-aug-1988			R.Schreuder
 * 
 * assembler/loader for host C-compiler
 * Executes the 68k44 assembler, giving a file in out-
 * format. After that the conversion program `hostconv' is exe-
 * cuted to give the outputfile (default a.out) having the a.out-
 * format.
 */

#include <stdio.h>
#include <signal.h>
#include <errno.h>

extern int errno;
int sigcatch;
  
main(argc,argv)
int argc;
char *argv[];
{
  int i,j,oflg,rstat;
  char *arga[256];		/* arguments for asld */
  char *argh[4];		/* arguments for hostconv */ 

  if (argc>250)
  {
    fputs("host_asld: too many arguments\n",stderr);
    exit(1);
  }
  
  argh[0]="hostconv";
  argh[1]="aa.out";	/* output from asld is input for hostconv */
  argh[4]=(char *)0;	/* end of args */

  for (i=0,j=0; i<argc; i++,j++)	/* copy up to "-o" or end of args */
  {
    oflg=(argv[i][0]=='-' && argv[i][1]=='o');
    if (oflg)
      break;
    else
      arga[j]=argv[i];
  }
  if (oflg)
  {
    arga[j++]=argv[i++];	/* copy "-o" */
    argh[2]=argv[i++];		/* output filename for hostconv */
    arga[j++]="aa.out";
    for (; i<argc; i++,j++)
      arga[j]=argv[i];		/* copy rest of args */
  }
  else
  {
    arga[j++]="-o";		/* append output filespec to asld-args */
    arga[j++]="aa.out";
    argh[2]="a.out";		/* no name specified, take "a.out" */
  }
  arga[j]=(char *)0;		/* end of args */

  rstat=systeem("/usr/ack/68000/asld",arga);
  if (rstat==-1)
    fputs("host_asld: cannot exec /usr/ack/68000/asld\n",stderr);
  if (rstat!= 0 || sigcatch)
  {
    unlink("aa.out");
    exit(1);
  }

  rstat=systeem("hostconv",argh);
  if (rstat==-1)
  {
    fputs("host_asld: cannot exec hostconv\n");
    rstat=1;
  }
  return(rstat);
}

systeem(s,argu)			/* execution of unix commands */
char *s;
char *argu[];
{
  int status,pid,w;
  int (*istat)(), (*qstat)();
  extern sighnd();
  
  if ((pid = fork()) == 0)
  {
    execve(s,argu,(char *)0);     /* start childproces  */
    _exit(127);
  }
  istat = signal(SIGINT, sighnd); /* parent: save signal action */
                                   /* and catch interrupt */
  qstat = signal(SIGQUIT, sighnd);/* save signal action */
                                   /* and catch quit */
  while ((w=wait(&status)) != pid && (w != -1 || errno==EINTR))
    ;	/*  wait until child is done, reissue wait if it was interrupted */
  if (w==-1)
   status = -1;
  signal(SIGINT, istat);           /* restore interrupts for parent*/
  signal(SIGQUIT, qstat);          /* restore quit for parent      */
  return(status);
}

sighnd()
{
  signal(SIGINT,sighnd);
  signal(SIGQUIT,sighnd);
  sigcatch=1;
}
