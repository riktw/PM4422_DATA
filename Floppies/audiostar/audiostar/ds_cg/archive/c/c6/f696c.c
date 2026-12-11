#include "../../headers.h"

main(argc,argv)
char **argv;
{
	unsigned int d7;
	progname= *argv;

	while (--argc!=0 && (++argv)[0][0]=='-')
	{
		switch(argv[0][1])
		{
		case 'd':
				debug=1;
				break;
		case 'p':
				lookahead=atoi(*argv+2);
				break;
		case 'w':
				d7=atoi(*argv+2);
				e82bc*=d7;
				e82c0*=50;
				e82c4*=100-d7;
				e82c8*=50;
				d7=f6b94(e82bc,e82c0);
				e82bc/=d7;
				e82c0/=d7;
				d7=f6b94(e82c4,e82c8);
				e82c4/=d7;
				e82c8/=d7;
				break;
		case 'Y':
				segname(*argv+2);
				break;
		case 'f':
				setflttype(*argv+2);
				break;
		default:
				error("Unknown flag %c",(*argv)[1]);
				break;
		}
	}
	if (argc<=0 || argc>2)
		error("Usage: %s [-d] [-pN] [-wN] ifile [ofile]",progname);
	openifile(argv[0]);
	openout(argv[1]);
	codegen(0,lookahead,1,0x7fff,0);
	nop();
	if (!eofflg)			/* Did we meet EOF on input?	*/
		error("Bombed out of codegen");
	closeout();
	exit(0);
}
