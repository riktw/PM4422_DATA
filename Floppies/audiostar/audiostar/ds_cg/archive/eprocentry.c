/************************************************************************/
/*									*/
/*	This module is dependent on certain compiler characteristics!	*/
/*									*/
/************************************************************************/

#include <stdio.h>

/*
 * Separate I & D program under Unix, where we can't read the instruction
 * codes to determine #args and whether a value is returned.
 */
#define	SEPID

int level;

procentry(name)
char *name;
{
	int llev,i,narg;
	short *retadr;

	llev=level++;
	fprintf(stderr,"%-*cEntering %s\n",llev*2,'\0',name);

#ifndef SEPID
	retadr= *(*((short ***)(&name-2))+1); /* addr. `name' returns to */
	if (*retadr==0x4fef)		/* lea x(sp),sp to pop args off stack */
		narg= *(retadr+1)/4;	/* if so: 2nd word is 4*narg */
	else if (*retadr==0x588f)	/* addq.l #4,sp to pop 1 arg off stack */
		narg=1;
	else if (*retadr==0x508f)	/* addq.l #8,sp to pop 2 args off stack */
		narg=2;
	else
		narg=0;
	if (narg>0)			/* print argument values */
	{
		fprintf(stderr,"%-*cArgument(s):	",llev*2,'\0');
		for (i=0; i<narg; i++)
			fprintf(stderr,"0x%x ",((long **)(&name-2))[0][2+i]);
		fprintf(stderr,"\n");
	}
#else
	fprintf(stderr,"%-*cPoss. argument(s):	",llev*2,'\0');
	for (i=0; i<5; i++)
		fprintf(stderr,"0x%x ",((long **)(&name-2))[0][2+i]);
	fprintf(stderr,"\n");
#endif SEPID
}

procexit(name)
char *name;
{
	int llev;
	short *retadr;

	llev= --level;
	fprintf(stderr,"%-*cLeaving %s\n",llev*2,'\0',name);

#ifndef SEPID
	retadr= *((short **)(&name-1));		/* addr. procexit returns to */
	if (*(retadr+1)==0x201f)		/* next instr. move.l (sp)+,d0 ? */
						/* if so: a value is returned */
		fprintf(stderr,"%-*cReturn value: 0x%x\n",llev*2,
			'\0',*(long *)(&name+1));
#else						/* With separate I & D we can't */
						/* read the instruction codes	*/
	fprintf(stderr,"%-*cPoss. return value:	0x%x\n",llev*2,
		'\0',*(long *)(&name+1));
#endif SEPID
	fprintf(stderr,"%-*cReturning to: 0x%x\n",llev*2,
		'\0',((long **)(&name-2))[0][1]);
}
