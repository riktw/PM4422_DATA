struct in
{
	int i0000;
	int in_info[4];
};

/*
 * attrib bevat:
 * EV_INT:	een long waarde
 * EV_REG:	een index in rstructs
 * EV_STR:	een pointer naar een character string
 */
union attrib
{
	int	ai;	/* for EV_INT	*/
	int	ar;	/* for EV_REG	*/
	char	*as;	/* for EV_STR	*/
};

struct tokatt
{
	int t_token;
	union attrib t_att[TOKENSIZE];
};

struct node
{
	short ex_lnode;
	short ex_rnode;
	short n_config;
	short s0006;
};
/*
 * ex_lnode:	als node een linker subboom heeft: index in nodes[]
 *		van de wortel van de subboom. Anders: diverse doel-
 *		einden.
 * ex_rnode:	als node een rechter subboom heeft: index in nodes[]
 *		van de wortel van de subboom. Anders: diverse doel-
 *		einden
 * n_config:	bepaalt betekenis van de node. Wordt gebruikt als
 *		index in e0780 en er wordt een gigantische switch
 *		op gedaan in f2786().
 * s0006:	wordt nergens gebruikt. Waarschijnlijk filler.
 */

struct leaf
{
	int e_typ;
	union attrib e_att;
};
/*
 * e_typ:	EV_INT,EV_REG,EV_STR
 */

struct struct16	/* Is dit dezelfde als struct tokatt?? */
{
	int i0000,i0004[3];
};

struct struct12
{
	int size;
	short s0004[4];
};

struct token
{
	int t_size,i0004,i0008;
	char t_type[TOKENSIZE];
	int t_format;
};
/*
 * t_size:	size in bytes of an object
 * t_type:	0,EV_INT,EV_REG,EV_STR
 * t_format:	index in e58d8[]
 *
 * t_format wijst naar een operand format string. In deze string
 * kunnen tot TOKENSIZE plaatsen voorkomen waar een waarde moet worden
 * geprint. t_type geeft de types van die waardes. t_att[] van de te
 * printen operand (token) geeft de waardes zelf.
 */

struct rstruct
{
	int regnamidx;
	int r_size;
	int r_refcount;
	struct tokatt r_contents;
	int r_tcount;
};
/*
 * regnamidx:	index in e58d8 voor registernaamstring
 */

struct structx
{
	struct structx *p0000;
	int x_regidx[MAXCREG];
};

struct move
{
	int i0000,i0004,i0008,i000c,m_ruleidx,costnode1,costnode2;
};

struct struct1268
{
	int i0000;
	int stackheight;
	struct tokatt stack[20];
	int nallreg;
	int allocregs;
	struct tokatt *p0158;
	struct leaf ematts[5];
	struct rstruct rstructs[NREGS];
	int nemlines;
	struct tokatt emlines[MAXEMLINES];
	struct tokatt *matchp;
	struct tokatt *oldmatchp;
	int tokpatlen,nstrent;
};
/*
 * wordt alleen in codegen() gebruikt om toestand van globale
 * variabelen te redden/herstellen voor/na recursie.
 */

struct strlelem
{
	struct s *sp;
	char *cp;
};

struct struct24
{
	int i0000,i0004,i0008,s24_ruleidx,s24_costnode1,s24_costnode2;
};

struct regplelem
{
	struct regplelem *next;
	int offset;
	int size;
	int type;
	int hllrefcnt;
	int regidx;
};

struct romplelem
{
	struct romplelem *next;
	char *label;
	int params[4];
};

struct reg
{
	char *regname;
	int loffset;
	int size;
};

struct struct8
{
	struct regplelem regparp;
	int i0004;
};

struct strnlelem
{
	struct strnlelem *next;
	char *name;
	short number;
};
