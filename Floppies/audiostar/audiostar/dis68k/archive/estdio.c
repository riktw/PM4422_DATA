#include <stdio.h>

FILE *efopen(filename,type)
char *filename,*type;
{
	FILE *file;

	if ((file=fopen(filename,type))==NULL)
		faterr("cannot open %s",filename);
	else
		return(file);
}

FILE *efreopen(filename,type,stream)
char *filename,*type;
FILE *stream;
{
	FILE *file;

	if ((file=freopen(filename,type,stream))==NULL)
		faterr("cannot reopen %s",filename);
	else
		return(file);
}

efread(ptr,size,nitemns,stream)
FILE *stream;
{
	int n;

	if ((n=fread(ptr,size,nitemns,stream))==0)
	{
		if (feof(stream))
			faterr("EOF on stream %d",stream-_iob);
		else if (ferror(stream))
			faterr("read error on stream %d",stream-_iob);
	}
	return(n);
}

efseek(stream,offset,ptrname)
FILE *stream;
long offset;
{
	int n;

	if ((n=fseek(stream,offset,ptrname))== -1)
		faterr("seek error on stream %d",stream-_iob);
	return(n);
}

efgetc(stream)
FILE *stream;
{
	int c;

	if ((c=fgetc(stream))==EOF)
		if (ferror(stream))
			faterr("read error on stream %d",stream-_iob);
	return(c);
}
