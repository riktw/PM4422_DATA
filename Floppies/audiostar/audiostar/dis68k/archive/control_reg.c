control_reg(arg)
{
	switch(arg)
	{
	case 0:
		printf("%or",4);
		break;
	case 1:
		printf("%or",5);
		break;
	case 0x800:
		printf("%or",6);
		break;
	case 0x801:
		printf("%or",7);
		break;
	default:
		error("control_reg failure");
		break;
	}
}
