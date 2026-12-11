/*
 * Versie voor experimenten met codegenerator
 */
/* hostconv.c				J.Berger  27-maart-1986
 * last update: 20-aug-86		R.Schreuder
 *
 * Conversion of ACK-assembler outputfile to Unix format.
 * Usage: hostconv ackfile unixfile
 */

#include <sys/types.h>
#include <stdio.h>
#include <signal.h>
#include <a.out.h>
#include <ack/out.h>

FILE *fo;				/* global because sighnd() needs it */
char *oname;				/* name of outputfile */

main(argc,argv)
int  argc;
char *argv[];
{
  FILE *fi;
  struct exec o_fhdr;			/* file header in a.out format */
  struct outhead i_fhdr;		/* file header in out format */
  struct outsect i_shdr;		/* section header in out format */
  long size[10],base[10],foff[10],flen[10];
  int i,j,nsect,endsec;
  char ch, *cptr;
  extern sighnd();

  if ((fi=fopen(argv[1],"r"))==NULL)
    error("hostconv: can't open inputfile\n");
  if (fread(&i_fhdr,sizeof(i_fhdr),1,fi) == 0)
    error("hostconv: error on inputfile\n");

  nsect=i_fhdr.oh_nsect;
  for (i=0; i<nsect; i++)
  {
    if (fread(&i_shdr,sizeof(i_shdr),1,fi)==0)
      error("hostconv: error on inputfile\n");

    size[i]=cnv_long(i_shdr.os_size);
    base[i]=cnv_long(i_shdr.os_base);
    foff[i]=cnv_long(i_shdr.os_foff);
    flen[i]=cnv_long(i_shdr.os_flen);
  }

  cptr=(char *)&o_fhdr;
  for (i=0; i<sizeof(o_fhdr); i++)		/* clear output file header */
    *(cptr++) = 0;

  o_fhdr.a_magic=0x0109;		/* separate I & D */
  o_fhdr.a_text=size[0];
  o_fhdr.a_data=size[1]+size[2]+size[3]+size[4]+size[5];
  o_fhdr.a_stext=base[0];
  o_fhdr.a_sdata=base[1];
  o_fhdr.a_entry=o_fhdr.a_stext;
  o_fhdr.a_bss=size[6];

  oname=argv[2];
  if ((fo=fopen(oname,"w"))==NULL)		/* open outputfile */
    error("hostconv: can't open outputfile\n");

  signal(SIGINT,sighnd);		/* remove outputfile if interrupted */
  signal(SIGQUIT,sighnd);

  if (fwrite(&o_fhdr,sizeof(o_fhdr),1,fo)==0) /* write output header to file */
    error("hostconv: error on outputfile\n");

  for (i=0; i<nsect; i++)		/* write sections to outputfile */
  {
    fseek(fi,foff[i],0);		/* begin of section in inputfile */
    if (flen[i]>size[i])
      endsec=size[i];
    else
      endsec=flen[i];
    for (j=0; j<endsec; j++)
    {
      if ((ch=fgetc(fi))==EOF)
        error("hostconv: error on inputfile\n");
      if (fputc(ch,fo)==EOF)
        error("hostconv: error on outputfile\n");
    }
    if (i!=6)			/* pad to machine size, except for bss */
    {
      ch='\0';
      for (; j<size[i]; j++)
        if (fputc(ch,fo)==EOF)
          error("hostconv: error on outputfile\n");
    }
  }

  fclose(fi); fclose(fo);

  if ((chmod(argv[2],00755))== -1) /* set file mode */
    error("hostconv: can't change mode of outputfile\n");

  return(0);
}  

cnv_long(waarde)
{
  return(cnv_short(((ulong)waarde)>>16)
         +(cnv_short(waarde&0xffff)<<16));
}

cnv_short(waarde)
{
  return(((waarde&0xff)<<8)+(waarde>>8));
}

error(message)
char *message;
{
  fputs(message,stderr);
  exit(1);
}

sighnd()
{
  fclose(fo);
  unlink(oname);		/* remove outputfile */
  exit(1);
}
