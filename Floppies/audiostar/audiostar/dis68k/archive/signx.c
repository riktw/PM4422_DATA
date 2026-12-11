signx(displ,size)
{
	return(((displ>>(size-1)) ? (-1)<<size : 0) | displ);
}
