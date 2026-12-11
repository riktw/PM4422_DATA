/* @(#)sd_class.h	1.4 */
/* classes */
#define sdc_arr    5    /* array type */
#define sdc_aut    6    /* automatic variable */
#define sdc_bit    7    /* bit field */
#define sdc_bop    8    /* begin of procedure/function */
#define sdc_bob    9    /* begin of block */
#define sdc_cas   10    /* case constant */
#define sdc_cnf   11    /* conformant array schema */
#define sdc_cst   12    /* constant, stored in value */
#define sdc_def   13    /* definition of new type */
#define sdc_enu   14    /* enumerated type */
#define sdc_eob   15    /* end of block */
#define sdc_eoe   16    /* end of enumerated type */
#define sdc_eop   17    /* end of procedure/function */
#define sdc_eor   18    /* end of record or structure */
#define sdc_evp   19    /* end of variant part of record */
#define sdc_eov   20    /* end of variant */
#define sdc_eps   21    /* end of procedural or functional parameter
			 * specification */
#define sdc_exv   22    /* external variable */
#define sdc_fld   23    /* field of record or member of
			 * structure/union */
#define sdc_sta   24    /* internal static variable */
#define sdc_fty   25    /* file type */
#define sdc_eou   26    /* end of union */
#define sdc_lab   27    /* label */
#define sdc_lby   28    /* lower boundary */
#define sdc_fln   29    /* (possibly included) file name */
#define sdc_lob   30    /* auxiliary entity for lower bound of
			 * subrange type */
#define sdc_loc   31    /* external static variable */
#define sdc_moe   33    /* member of enumerated type */
#define sdc_par   34    /* parameter of procedure/function */
#define sdc_pat   35    /* type of parameter of procedural/functional
			 * parameter specification */
#define sdc_pps   36    /* procedural or functional parameter
			 * specification */
#define sdc_pro   37    /* procedure or function */
#define sdc_ptr   38    /* pointer type */
#define sdc_lbr   39    /* local base register */
#define sdc_rec   40    /* record or structure type */
#define sdc_sel   43    /* variant selector of record */
#define sdc_set   44    /* set type */
#define sdc_sim   45    /* required simple type */
#define sdc_sub   47    /* subrange type */
#define sdc_uby   48    /* upper boundary */
#define sdc_upb   49    /* auxiliary entity for upper bound of
			 * subrange type */
#define sdc_src   51    /* source file (from ack invocation) */
#define sdc_esc   52    /* external declared structured constant */
#define sdc_gsc   53    /* global structured constant */
#define sdc_lsc   54    /* local structured constant */
#define sdc_fut   55    /* function type */
#define sdc_und   58    /* undefined external variable */
#define sdc_uni   59    /* union type */
#define sdc_nrc   60    /* negative real constant */
#define sdc_rsc   61    /* positive real constant or string constant */
#define sdc_ltr   64    /* map local to register */
#define sdc_pcn   65    /* packed conformant array schema */
#define sdc_pft   66    /* packed file type */
#define sdc_pka   67    /* packed array */
#define sdc_prt   68    /* packed record type */
#define sdc_pst   69    /* packed set type */
#define sdc_bod   80    /* begin of module descriptor */
#define sdc_eod   81    /* end of module descriptor */
#define sdc_lan   82    /* language descriptor */
#define sdc_reg   83    /* register descriptor */
#define sdc_tar   84    /* compilation target machine */
#define sdc_vnr   85    /* version number */
#define sdc_fnr   86    /* source file name reference, issued by FIL
		   	 * instruction; emission is hidden
			 * inside the codegenerator */
#define sdc_rgt   87    /* register saved due to a non-local goto */
#define sdc_gap   88    /* gap between local base and saved registers */
#define sdc_rgb	  89    /* registerbank number (8051) */
#define sdc_lvr   90	/* local variable  (8051) */
#define sdc_prm   91	/* parameter (8051) */
#define sdc_vtr	  92    /* variable to register (8051) */
#define sdc_mem   93    /* memory type (8051) */

/* function/procedure declaration type */
#define sd_extern  1    /* external function/procedure declaration */
#define sd_global  2    /* global function/procedure declaration */
#define sd_local   4    /* local function/procedure declaration */
#define sd_varargs 8    /* external function/procedure declaration 
			 * allowing C-style variable number of
			 * arguments in Pascal */

/* parameter passing */
#define sd_refer	1    /* call by reference parameter */
#define sd_value	2    /* call by value parameter */

/* language */
#define sd_c_lang	1    /* C language */
#define sd_p_lang	2    /* Pascal language */
#define sd_plm_lang	3    /* PL/M language */
