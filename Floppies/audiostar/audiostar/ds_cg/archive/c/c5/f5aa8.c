cvhllrefc(offset,size,type,hllrefcnt,reqrtype)
{
	int hllrefcnt;

	hllrefcnt--;
	if (offset>=0)
		hllrefcnt-=2;
	switch(type)
	{
	case 3:
		return(-1);
	case 2:
		if (size!=4 || reqrtype!=2)
			return(-1);
		hllrefcnt*=17;
		break;
	case 1:
		hllrefcnt=hllrefcnt*10+50;
	case 0:
		if (size!=4 || reqrtype==2)
			return(-1);
	}
	return(hllrefcnt);
}
