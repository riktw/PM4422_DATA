do_eff(format,effaddr,size)
{
	int mode,reg;

	mode=effaddr>>3;
	reg=effaddr&7;

	switch(format)
	{
	case 0:
		if (mode==7 && reg>4)
			error("do_eff failure");
		else
			eff_addr(effaddr,size);
		break;
	case 1:
		if (mode==7 && reg>1)
			error("do_eff failure");
		else
			eff_addr(effaddr,size);
		break;
	case 2:
		if (mode==1)
			error("do_eff failure");
		else
			eff_addr(effaddr,size);
		break;
	case 3:
		if (mode<2 || (mode==7 && reg>1))
			error("do_eff failure");
		else
			eff_addr(effaddr,size);
		break;
	case 4:
		if (mode==1 || (mode==7 && reg>1))
			error("do_eff failure");
		else
			eff_addr(effaddr,size);
		break;
	case 5:
		if ((mode<5 && mode!=2) || (mode==7 && reg>3))
			error("do_eff failure");
		else
			eff_addr(effaddr,size);
		break;
	case 6:
		if (mode<2 || mode==3 || (mode==7 && reg>1))
			error("do_eff failure");
		else
			eff_addr(effaddr,size);
		break;
	case 7:
		if (mode<2 || mode==4 || (mode==7 && reg>3))
			error("do_eff failure");
		else
			eff_addr(effaddr,size);
		break;
	case 8:
		if (mode==1 || (mode==7 && reg>3))
			error("do_eff failure");
		else
			eff_addr(effaddr,size);
		break;
	default:
		error("no do_eff");
		break;
	}
}
