/* @(#)out.h	1.10 */
/*
 * output format for ACK assemblers
 */

#ifndef ushort
#define ushort unsigned short	/* for old sources */
#endif

struct outhead {
	ushort 	oh_magic;	/* magic number */
	ushort 	oh_stamp;	/* version stamp */
	ushort	oh_flags;	/* several format flags */
	char	oh_nsect;	/* number of outsect structures */
	char	oh_nsegm;	/* number of segments used */
	ushort	oh_nrelo;	/* number of outrelo structures */
	ushort	oh_nname;	/* number of outname structures */
	long	oh_nemit;	/* sum of all os_flen */
	long	oh_nchar;	/* size of string area */
};

#define O_MAGIC	0x0201		/* magic number for target load file */
#define N_MAGIC	0x0202		/* magic number for object file */
#define	O_STAMP	1		/* version stamp */

#define	HF_BREV	0x0001		/* high order byte lowest address */
#define	HF_WREV	0x0002		/* high order word lowest address */
#define	HF_LINK	0x0004		/* unresolved references left */
#define	HF_8086	0x0008		/* os_base specially encoded */

struct outsect {
	long 	os_base;	/* startaddress in machine */
	long	os_size;	/* section size in machine */
	long	os_foff;	/* startaddress in file */
	long	os_flen;	/* section size in file */
	long	os_lign;	/* section alignment */
};

struct outrelo {
	char	or_type;	/* type of reference */
	char	or_sect;	/* referencing section */
	ushort	or_nami;	/* referenced symbol index */
	long	or_addr;	/* referencing address */
};

/*
 * relocation type bits
 *
 * +--------------------------------+
 * | size | pos | pc rel | mach dep |
 * +--------------------------------+
 *  0      2     4        5
 *
 * size    : size of relocatable item (2 bits)
 * pos     : position of relocatable item
	     in original relocated value (2 bits)
 * pc rel  : pc relative indication (1 bit)
 * mach dep: reserved for machine dependant purposes (2 bits)
 */

#define RELSZ	0x07		/* relocation length */

/* sizes (bit 0/1 values) */
#define RELO1	0x00		/* 1 byte */
#define RELO2	0x01		/* 2 bytes */
#define RELO4	0x02		/* 4 bytes */
#define RELSS	0x03		/* special size (machine dependant) */

/* positions (bit 2/3 values) */
#define RELP0	0x00		/* no byte selection */
#define RELP1	0x04		/* least significant byte/word
				 * (byte 0, word 0)
				 */
#define RELP2	0x08		/* byte 1, word 0 */
#define RELPS	0x0C		/* special byte (machine dependant) */

/* pc relative mode (bit 4 value) */
#define RELPC	0x10		/* pc relative */

/* machine dependant cases (bit 5/6 values) */
#define RELM0	0x00		/* no machine dependant case */
#define RELM1	0x20		/* machine dependant case 1 */
#define RELM2	0x40		/* machine dependant case 2 */
#define RELM3	0x60		/* machine dependant case 3 */

struct outname {
	union {
	  char	*on_ptr;	/* symbol name (in core) */
	  long	on_off;		/* symbol name (in file) */
	}	on_u;
	ushort	on_type;	/* symbol type */
	ushort	on_desc;	/* debug info */
	long	on_valu;	/* symbol value */
};
#define on_mptr	on_u.on_ptr
#define on_foff	on_u.on_off

/*
 * section type bits and fields
 */
#define S_TYP	0x003F		/* undefined, absolute or relative */
#define S_COM	0x0040		/* .comm symbol */
#define S_EXT	0x0080		/* external flag */
#define S_ETC	0x7F00		/* for symbolic debug, bypassing 'as' */

/*
 * S_TYP field values
 */
#define S_UND	0x0000		/* undefined item */
#define S_ABS	0x0001		/* absolute item */
#define S_MIN	0x0002		/* first user section */
#define S_MAX	S_TYP		/* last user section */

/*
 * S_ETC field values
 */
#define S_SCT	0x0100		/* section names */
#define S_LIN	0x0200		/* hll source line item */
#define S_FIL	0x0300		/* hll source file item */
#define S_MOD	0x0400		/* ass source file item */

#define S_SEG	0x7000		/* segment names */
#define S_RNG	0x7100		/* range descriptor */
#define S_BAS	0x7200		/* base descriptor */
#define S_PAG	0x7300		/* page descriptor */
#define S_INP	0x7400		/* page descriptor */
#define S_VER	0x7F00		/* compiler phase identification */

/*
 * Extension records only occur in object files. Thus there
 * exists an extension header if IS_OBJECT(outhead). (see below).
 *
 * extension header
 */
struct exthead {
	ushort 	eh_magic;	/* magic number */
	ushort 	eh_stamp;	/* version stamp */
	ushort	eh_nsegm;	/* number of extsegm structures */
	ushort	eh_nallo;	/* number of extallo structures */
};

#define E_MAGIC	N_MAGIC		/* magic number for object file */
#define	E_STAMP	0		/* version stamp */

/*
 * segment range specifications
 */
struct extsegm {
	ushort	es_type;	/* symbol type */
	ushort	es_desc;	/* debug info */
	long	es_lval;	/* lower bound value */
	long	es_uval;	/* upper bound value */
};

/*
 * section base and paging specifications
 */
struct extallo {
	ushort	ea_type;	/* symbol type */
	ushort	ea_desc;	/* debug info */
	long	ea_valu;	/* base or page value */
};

/*
 * structure format strings
 */
#define SF_HEAD		"222112244"
#define SF_SECT		"44444"
#define SF_RELO		"1124"
#define SF_NAME		"4224"
#define SF_EXTH		"2222"
#define SF_SEGM		"2244"
#define SF_ALLO		"224"

/*
 * structure sizes (bytes in file; add digits in SF_*)
 */
#define SZ_HEAD		20
#define SZ_SECT		20
#define SZ_RELO		8
#define SZ_NAME		12
#define SZ_EXTH		8
#define SZ_SEGM		12
#define SZ_ALLO		8

/*
 * file access macros
 */
#define IS_BINARY(x)	((x).oh_magic==O_MAGIC)
#define IS_OBJECT(x)	((x).oh_magic==N_MAGIC)
#define BADMAGIC(x)	(!(IS_BINARY(x) || IS_OBJECT(x)))
#define BADEMAGIC(x)	((x).eh_magic!=E_MAGIC)

#define OFF_SECT(x)	SZ_HEAD
#define OFF_EMIT(x)	(OFF_SECT(x) + ((long)(x).oh_nsect * SZ_SECT))
#define OFF_RELO(x)	(OFF_EMIT(x) + (x).oh_nemit)
#define OFF_NAME(x)	(OFF_RELO(x) + ((long)(x).oh_nrelo * SZ_RELO))
#define OFF_CHAR(x)	(OFF_NAME(x) + ((long)(x).oh_nname * SZ_NAME))
#define OFF_EXTH(x)	(OFF_CHAR(x) + (x).oh_nchar)
#define OFF_SEGM(x)	(OFF_EXTH(x) + (long)SZ_EXTH)
#define OFF_ALLO(x,y)	(OFF_SEGM(x) + ((long)(y).eh_nsegm * SZ_SEGM))
