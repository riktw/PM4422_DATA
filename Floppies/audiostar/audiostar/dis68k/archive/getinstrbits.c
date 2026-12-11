int availbits;
static int instrbyte;

getinstrbits(reqbits)
{
  int bits;

  bits=0;
  while (reqbits>0)
  {
    if (reqbits<=availbits)
    {
      availbits-=reqbits;
      bits=(bits<<reqbits) + ((instrbyte>>availbits) & ~((-1)<<reqbits));
      reqbits=0;
      continue;
    }
    bits=(bits<<availbits) + ((~((-1)<<availbits)) & instrbyte);
    reqbits-=availbits;
    instrbyte=getinstrbyte();
    if (instrbyte== -1)
    {
      availbits=0;
      return(bits);
    }
    availbits=8;
    if (reqbits>8)
    {
      bits=(bits<<8)+(instrbyte&0xff);
      reqbits-=8;
      availbits=0;
    }
  }
  return(bits);
}

ungetibits(bits,nbits)
{
	if (availbits+nbits>sizeof(int)*8)
		error("too much pushback");
	instrbyte|=bits<<availbits;
	availbits+=nbits;
}
