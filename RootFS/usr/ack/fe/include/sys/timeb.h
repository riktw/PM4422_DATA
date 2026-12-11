/* @(#)timeb.h	1.1 */
/*
 * Structure returned by ftime system call
 */
struct timeb {
	time_t	time;
	ushort	millitm;
	short	timezone;
	short	dstflag;
};
