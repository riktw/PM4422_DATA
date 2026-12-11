f6b94(arg1,arg2)
register unsigned int arg1,arg2;
{
	register unsigned int d7;

	do
	{
		d7=arg1%arg2;
		arg1=arg2;
		arg2=d7;
	} while (d7!=0);
	return(arg1);
}
