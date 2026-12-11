/* @(#)types.h	1.1 */
typedef unsigned char	byte;
typedef unsigned int	uint;
typedef unsigned short	ushort;
typedef unsigned long	ulong;

typedef long	daddr_t;  	/* disk address */
typedef char *	caddr_t;  	/* core address */
typedef ushort	ino_t;     	/* i-node number */
typedef long	time_t;   	/* a time */
typedef int	label_t[13]; 	/* program status */
typedef short	dev_t;		/* device code */
typedef long	off_t;    	/* offset in file */
typedef ushort	clka_t;		/* click address */
typedef ushort	swpa_t;		/* swap address */

/*
 * selectors and constructor for device code
 */
#define	major(x)  	(byte)((ushort)(x)>>8)
#define	minor(x)  	(byte)((x)&0xFF)
#define	makedev(x,y)	(dev_t)((x)<<8|(y))
