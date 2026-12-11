#define	MAIN
#include "globdef.h"
#include "estdio.h"
#include <sys/types.h>
#include <signal.h>
#include <a.out.h>
#include <ack/out.h>
#include <setjmp.h>

int gargc,debug,tbegin,tend;
static int avail;
unsigned int pc;
long mbtext,metext,fbtext,ltext,mbdata,medata,fbdata,ldata;
char *progname,**gargv,*ifilenm,*ofilenm,*symfilenm;
char debflg,dataflg,ifflg,addrflg,objflg,bflg,eflg,symflg,stdinflg;
FILE *symfile;
jmp_buf errenv;

char textname[]=".text";
char dataname[]=".data";

extern int availbits;

main(argc,argv)
char *argv[];
{
	if (argc<=0)
		faterr("arg count");
	progname= *argv++;
	argc--;

	gargc=argc;
	gargv=argv;
	options();
	files();
	if (dataflg && !ifflg)
		faterr("data disassembly from a pipe not possible");
	if ((bflg || eflg) && !ifflg)
		faterr("-b and -e option not allowed when reading from a pipe");
	ifparams();
	if (debflg)
		debug=1;
	distext();
	if (ifflg && dataflg)
		disdata();
}

options()
{
	int nopt,opt;

	while (gargc > 0)
	{
		if ((*gargv)[0]!='-')
			break;
		if (stdinflg)		/* no options after stdin spec	*/
			usage();
		gargc--;
		nopt=strlen(*gargv)-1;
		if (nopt==0)
		{
			if (gargc==1)
				stdinflg=1;
			else			/* output file is only	*/
				usage();	/* arg allowed after -	*/
		}
		for (opt=1; opt<=nopt; opt++)
			switch((*gargv)[opt])
			{
			case 'D':	debflg=1;
					break;
			case 'd':	dataflg=1;
					break;
			case 'a':	addrflg=1;
					break;
			case 'o':	objflg=1;
faterr("-o option not implemented yet");
					break;
			case 'b':	if (nopt!=1 || gargc<=0)
						usage();
					gargc--;
					bflg=1;
					tbegin=xtoi(*++gargv);
					break;
			case 'e':	if (nopt!=1 || gargc<=0)
						usage();
					gargc--;
					eflg=1;
					tend=xtoi(*++gargv);
					break;
			case 's':	if (nopt!=1 || gargc<=0)
						usage();
faterr("-s option not implemented yet");
					gargc--;
					symflg=1;
					symfilenm= *++gargv;
					break;
			default:	usage();
					break;
			}
		gargv++;
	}
}

files()
{
	switch(gargc)
	{
	case 0:
		break;
	case 1:
		if (stdinflg)
		{
			ofilenm= *gargv;
			efreopen(ofilenm,"w",stdout);
		}
		else
		{
			ifflg=1;
			ifilenm= *gargv;
			efreopen(ifilenm,"r",stdin);
		}
		break;
	case 2:
		ifflg=1;
		ifilenm= *gargv++;
		efreopen(ifilenm,"r",stdin);
		ofilenm= *gargv;
		efreopen(ofilenm,"w",stdout);
		break;
	default:
		usage();
		break;
	}
	if (symflg)
		symfile=efopen(symfilenm,"r");
}

ifparams()
{	long r_magic();
	if (ifflg)
	{
		switch(r_magic())
		{
		case A_MAGIC1:
		case A_MAGIC2:
		case A_MAGIC3:
		case A_MAGIC4:
				a_outpars();
				break;
		case O_MAGIC:
		case N_MAGIC:
				outpars();
				break;
				
		default:	faterr("input file has bad format");
		}
	}
}

long cnv_long();
ushort cnv_short();

long r_magic()
{
	long lmagic;
	ushort smagic;

	efseek(stdin,0L,0);
	efread(&lmagic,sizeof(long),1,stdin);
	switch(lmagic)
	{
	case A_MAGIC1:
	case A_MAGIC2:
	case A_MAGIC3:
	case A_MAGIC4:
			return(lmagic);
	}
	efseek(stdin,0L,0);
	efread(&smagic,sizeof(ushort),1,stdin);
	efseek(stdin,0L,0);
	smagic=cnv_short(smagic);
	switch(smagic)
	{
	case O_MAGIC:
	case N_MAGIC:
			return(smagic);
	}
	return(-1);
}

a_outpars()
{
	struct exec filehdr;

	efseek(stdin,0L,0);
	efread(&filehdr,sizeof(filehdr),1,stdin);
	mbtext=filehdr.a_stext;
	fbtext=sizeof(filehdr);
	ltext=filehdr.a_text;
	metext=mbtext+ltext;
	mbdata=filehdr.a_sdata;
	fbdata=fbtext+ltext;
	ldata=filehdr.a_data;
	medata=mbdata+ldata;
}

struct sectpars
{
	int sectno;
	long base,flen,foff;
};

outpars()
{
	int i,sectno,tnmlen,dnmlen;
	long foff,nfoff;
	char textfound,datafound;
	struct outhead filehdr;
	struct outsect secthdr;
	struct outname namehdr;
	struct sectpars tsect,dsect,*sect1p,*sect2p;

	textfound=0;
	datafound=0;
	efseek(stdin,0L,0);
	efread(&filehdr,sizeof(filehdr),1,stdin);
	efseek(stdin,SZ_HEAD + filehdr.oh_nsect*SZ_SECT
			+ cnv_long(filehdr.oh_nemit)
			+ cnv_short(filehdr.oh_nrelo)*SZ_RELO,0);
	tnmlen=strlen(textname);
	dnmlen=strlen(dataname);
	while (filehdr.oh_nsect>0 && filehdr.oh_nname>0 &&
		(!textfound || (dataflg && !datafound)))
	{
		efread(&namehdr,sizeof(namehdr),1,stdin);
		filehdr.oh_nname--;
		if (cnv_short(namehdr.on_type) & S_SCT)
		{
			filehdr.oh_nsect--;
			sectno=(cnv_short(namehdr.on_type)&S_TYP)-2;
			foff=ftell(stdin);
			efseek(stdin,cnv_long(namehdr.on_foff),0);
			nfoff=ftell(stdin);
			if (!textfound)
			{
				for (i=0; i<tnmlen; i++)
					if (textname[i]!=efgetc(stdin))
						break;
				textfound=(i==tnmlen) && efgetc(stdin)=='\0';
				tsect.sectno=sectno;
			}
			if (dataflg && !datafound)
			{
				efseek(stdin,nfoff,0);
				for (i=0; i<dnmlen; i++)
					if (dataname[i]!=efgetc(stdin))
						break;
				datafound=(i==dnmlen) && efgetc(stdin)=='\0';
				dsect.sectno=sectno;
			}
			efseek(stdin,foff,0);
		}
	}
	if (!textfound)
		faterr("text section not found");
	if (dataflg && !datafound)
		faterr("data section not found");

	if (dataflg && dsect.sectno<tsect.sectno)
	{
		sect1p= &dsect;
		sect2p= &tsect;
	}
	else
	{
		sect1p= &tsect;
		sect2p= &dsect;
	}
	efseek(stdin,SZ_HEAD,0);
	for (sectno=0; sectno<=sect1p->sectno; sectno++)
		efread(&secthdr,sizeof(secthdr),1,stdin);
	sect1p->base=cnv_long(secthdr.os_base);
	sect1p->flen=cnv_long(secthdr.os_flen);
	sect1p->foff=cnv_long(secthdr.os_foff);
	mbtext=tsect.base;
	fbtext=tsect.foff;
	ltext=tsect.flen;
	metext=mbtext+ltext;
	if (dataflg)
	{
		for (; sectno<=sect2p->sectno; sectno++)
			efread(&secthdr,sizeof(secthdr),1,stdin);
		sect2p->base=cnv_long(secthdr.os_base);
		sect2p->flen=cnv_long(secthdr.os_flen);
		sect2p->foff=cnv_long(secthdr.os_foff);
		mbdata=dsect.base;
		fbdata=dsect.foff;
		ldata=dsect.flen;
		medata=mbdata+ldata;
	}
}

long cnv_long(value)
{
  return(cnv_short(((ulong)value)>>16)
         +(cnv_short(value&0xffff)<<16));
}

ushort cnv_short(value)
{
  return(((value&0xff)<<8)+(value>>8));
}

distext()
{
	if (bflg)
	{
		if (tbegin<mbtext || tbegin>=metext)
			faterr("begin address not in text segment");
		else
		{
			fbtext+=tbegin;
			mbtext+=tbegin;
		}
	}
	if (eflg)
	{
		if (tend<mbtext || tend>metext)
			faterr("end address < begin address or not in text segment");
		else
			metext=tend;
	}
	if (ifflg)
		efseek(stdin,fbtext,0);
	pc=mbtext;
	setjmp(errenv);
	while (pc<metext || (!ifflg && !feof(stdin)))
		disinstr();
}

disdata()
{
	efseek(stdin,fbdata,0);
	printf("!!! data disassembly not yet implemented !!!");
}

getinstrbyte()
{
	static int word;

	if (avail)
	{
		avail=0;
		return(word&0xff);
	}
	else
	{
		word=efgetw(stdin);
		pc+=2;
		if (word==EOF)
			exit(0);
		else
		{
			avail=1;
			return((word>>8)&0xff);
		}
	}
}

efgetw(stream)
FILE *stream;
{
	int w;

	w=efgetc(stream)<<8;
	if (feof(stream))
		return(EOF);
	else
	{
		w|=efgetc(stream);
		if (feof(stream))
			return(EOF);
		else
			return(w);
	}
}

error(s)
char *s;
{
	printf("\t%s\n",s);
	avail=0;
	availbits=0;
	longjmp(errenv,1);
}

faterr(s1,s2,s3)
char *s1,*s2,*s3;
{
	fprintf(stderr,"%s: ",progname);
	fprintf(stderr,s1,s2,s3);
	fprintf(stderr,"\n");
	exit(-1);
}

usage()
{
	fprintf(stderr,"usage: %s [-Dado] [-b baddr] [-e eaddr] \
[-s symfile] [ifile | ifile ofile]\n",progname);
	exit(-1);
}

xtoi(s)
char *s;
{
	register int c,i;
	register char *p;

	p=s;
	i=0;
	while (*p==' ' || *p=='\t')
		p++;
	while (*p!='\0')
	{
		c= *p++;
		if (c>='0' && c<='9')
			c-='0';
		else if (c>='a' && c<='f')
			c-='a'-10;
		else if (c>='A' && c<='F')
			c-='A'-10;
		else
			faterr("illegal hex number %s",s);
		i=i*16+c;
	}
	return(i);
}
