imm_data(size)
{
	int data;

	if (size==0)
		data=getinstrbits(16) & 0xff;
	else if (size==1)
		data=getinstrbits(16);
	else
		data=getinstrbits(32);
	return(data);
}
