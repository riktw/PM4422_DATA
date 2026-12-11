/*
00780 0000 0000 0f0f 0f00 0f0f 0f0f 0f0f 0f0f
00790 0f0f 0303 0f0f 0f0f 0f0f 0f0f 0303 0000
007a0 0100 0303 0000 0003 0300 0100
*/

/*
 * required evaluation as defined by e0780[node->n_config]
 */

#define	N_LEVAL	1	/* evaluate left subtree		*/
#define	N_REVAL	4	/* evaluate right subtree		*/
#define	N_LTYPE	2	/* left subtree must give e_typ!=0	*/
#define	N_RTYPE	8	/* right subtree must give e_typ!=0	*/

#define	nsubtree(cfg)	(cfg&N_LEVAL)  ?  (((cfg&N_REVAL) || cfg==N_REVAL0\
|| cfg==N_REVALN0) ? 2 : 1)  :  0)

/*
 * node type as defined by node->n_config
 */

#define	N_TOKENS	0	/* take attr. from tokens[x]		*/
#define	N_EAC00		1	/* take attr. from eac00[]		*/
#define	N_INTVAL	2	/* node contains intval (in 2 * 2 byte)	*/
#define	N_IREGNO	3	/* node contains index in allocregs[]	*/
#define	N_SIGNEQ	4	/* subtrees give intvals of same sign	*/
#define	N_NSIGNED	5	/* signed intval fits in n bits		*/
#define	N_NUNSIGNED	6	/* unsigned intval fits in n bits	*/
#define	N_ROMPARS	7	/* to do with rom-parameters		*/
#define	N_INTEQ		8	/* intval1 == intval2			*/
#define	N_STREQ		9	/* strcmp(strval1,strval2)==0		*/
#define	N_REGEQ		10	/* regval1==regval2			*/
#define	N_INTEQ2	11	/* intval1 == intval2			*/
#define	N_STREQ2	12	/* strcmp(strval1,strval2)==0		*/
#define	N_REGEQ2	13	/* regval1==regval2			*/
#define	N_INTEQ3	14	/* intval1 == intval2			*/
#define	N_INTEQ4	15	/* intval1 == intval2			*/
#define	N_INTEQ5	16	/* intval1 == intval2			*/
#define	N_LESSEQ	17	/* intval1 <= intval2			*/
#define	N_REVAL0	18	/* evaluate right subtree if left==0	*/
#define	N_REVALN0	19	/* evaluate right subtree if left!=0	*/
#define	N_ADD		20	/* intval1 + intval2			*/
#define	N_CAT		21	/* strcat(strval1,strval2)		*/
#define	N_SUB		22	/* intval1 - intval2			*/
#define	N_MUL		23	/* intval1 * intval2			*/
#define	N_DIV		24	/* intval1 / intval2			*/
#define	N_DIV2		25	/* intval1 / intval2			*/
#define	N_SHL		26	/* intval1 << intval2			*/
#define	N_SHR		27	/* intval1 >> intval2			*/
#define	N_ZERO		28	/* intval == 0				*/
#define	N_NOT		29	/* ~ intval				*/
#define	N_TOKEN48	30	/* tokens[x].i0004 or tokens[x].i0008	*/
#define	N_FSTRVAL	31	/* fstrings[x]				*/
#define	N_NOTZERO	32	/* intval!=0				*/
#define	N_STKREGVAL	33	/* stack[x].t_att[0].ar			*/
#define	N_INTTOSTR	34	/* itoa(intval)				*/
#define	N_NOT2		35	/* ~ intval				*/
#define	N_REGNO		36	/* node contains index in rstructs[]	*/
#define	N_MSKFFFF	37	/* intval & 0xffff			*/
#define	N_SHL16		38	/* intval << 16				*/
#define	N_REGVAR	39	/* no reg:0, tmp reg:1, perm reg:2 (??)	*/
#define	N_OFFTOREG	40	/* offtoreg(intval)			*/
#define	N_FILNAM	41	/* to do with source file name		*/
#define	N_ISFLTTYP	42	/* intval == floattype			*/
