/* @(#)aar.h	1.3 */
/*
 * archive file format:
 *	sprintf(armagic, "!<ar>!\n");
 * module header format:
 *	sprintf(modhead, "!<ar:%-14.14s%10ld>!\n", name, size);
 */
static char	ARMAGIC[] = "!<ar>!\n";
static char	STR_BEG[] = "!<ar:";
static char	STR_END[] = ">!\n";

#define	LEN_BEG		(sizeof(STR_BEG)-1)
#define	LEN_NAM		14
#define	LEN_SIZ		10
#define	LEN_END		(sizeof(STR_END)-1)
#define	OFF_BEG		0
#define	OFF_NAM		(OFF_BEG+LEN_BEG)
#define	OFF_SIZ		(OFF_NAM+LEN_NAM)
#define	OFF_END		(OFF_SIZ+LEN_SIZ)

#define	SZMHEAD		(OFF_END+LEN_END)
#define	SZMAGIC		(sizeof(ARMAGIC)-1)
