/*
 * f2786() gaat met behulp van recursie op zoek naar een blad
 * of 2 bladeren in de subboom (2 subbomen) van het knooppunt
 * dat als argument is gegeven. Op grond van deze (0, 1 of 2)
 * bladeren wordt een resultaatblad samengesteld, dat gere-
 * tourneerd wordt.
 */
#include "../../headers.h"
#include "../../node.h"

static struct { int i1,i2; } nilints={0,0};
#define	nilleaf (*((struct leaf *)&nilints))

struct leaf f2786(node)
struct node *node;
{
    struct leaf leaf1,leaf2,result;
    struct tokatt *tp;
    struct romplelem *a3;
    int d7,d6,d5,d4,d3;


    d5=e0780[node->n_config];
    ddebmsg1("d5=0x%x\n",d5);
    if (d5&N_LEVAL)
    {
        leaf1=f2786(&nodes[node->ex_lnode]);
	ddebmsg1("leaf1.e_typ=0x%x\n",leaf1.e_typ);
	ddebmsg1("leaf1.e_att.ai=0x%x\n",leaf1.e_att.ai);
        if ((d5&N_LTYPE) && leaf1.e_typ==0)
            return(nilleaf);
    }
    if (d5&N_REVAL)
    {
        leaf2=f2786(&nodes[node->ex_rnode]);
	ddebmsg1("leaf2.e_typ=0x%x\n",leaf2.e_typ);
	ddebmsg1("leaf2.e_att.ai=0x%x\n",leaf2.e_att.ai);
        if ((d5&N_RTYPE) && leaf2.e_typ==0)
            return(nilleaf);
    }
    result.e_typ=EV_INT;
    switch(node->n_config)
    {
    default:
            assert("FALSE");
    case N_TOKENS:			/* arg-node has no subtrees	*/
            if (node->ex_lnode!=0)
                tp= &stack[stackheight-node->ex_lnode];
            else
                tp=e24d4;
            ddebmsg1("tp=0x%x\n",tp);
            result.e_typ=tokens[tp->t_token].t_type[node->ex_rnode-1];
            ddebmsg1("result.e_typ=0x%x\n",result.e_typ);
            switch(result.e_typ)
            {
            default:
                    assert("FALSE");
            case EV_INT:
                    result.e_att.ai=tp->t_att[node->ex_rnode-1].ai;
                    break;
            case EV_STR:
                    result.e_att.as=tp->t_att[node->ex_rnode-1].as;
                    break;
            case EV_REG:
                    result.e_att.ar=tp->t_att[node->ex_rnode-1].ar;
                    break;
            }
            ddebmsg1("result.e_att=0x%x\n",result.e_att.ai);
            return(result);
    case N_EAC00:		/* arg-node has no subtrees	*/
            return(ematts[node->ex_lnode-1]);
    case N_INTVAL:		/* arg-node has no subtrees	*/
            result.e_typ=EV_INT;
            result.e_att.ai=(node->ex_rnode<<16)|(node->ex_lnode&0xffff);
            return(result);
    case N_REGNO:		/* arg-node has no subtrees	*/
            result.e_typ=EV_REG;
            result.e_att.ar=node->ex_lnode;
            return(result);
    case N_IREGNO:		/* arg-node has no subtrees	*/
            result.e_typ=EV_REG;
            result.e_att.ar=allocregs[node->ex_lnode-1];
            return(result);
    case N_SIGNEQ:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_typ=EV_INT;
            if (leaf1.e_att.ai>=0)
                result.e_att.ai=(leaf2.e_att.ai>=0);
            else
                result.e_att.ai=(leaf2.e_att.ai<0);
            return(result);
    case N_NSIGNED:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            d6= -1;
            for (d7=0; leaf2.e_att.ai-1>d7; d7++)
                d6&= ~(1<<d7);
            d4=d6&leaf1.e_att.ai;
            result.e_att.ai=(d4==0 || d4==d6);
            return(result);
    case N_NUNSIGNED:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            d6= -1;
            for (d7=0; d7<leaf2.e_att.ai; d7++)
                d6&= ~(1<<d7);
            result.e_att.ai=((d6&leaf1.e_att.ai)==0);
            return(result);
    case N_ROMPARS:		/* arg-node has no subtrees	*/
            if (node->ex_rnode<0 || node->ex_rnode>=MAXROM)
                assert("node->ex_rnode>=0 && node->ex_rnode<MAXROM");
            leaf2=ematts[node->ex_lnode];
            if (leaf2.e_typ!=EV_STR)
                return(nilleaf);
            a3=getrompars(leaf2.e_att.as);
            if (a3==0)
                return(nilleaf);
            if (((1<<node->ex_rnode)&a3->params[3])==0)
                return(nilleaf);
            result.e_att.ai=a3->params[node->ex_rnode];
            return(result);
    case N_FILNAM:		/* arg-node has no subtrees	*/
            leaf1=ematts[node->ex_lnode];
            if (leaf1.e_typ!=EV_STR)
                return(nilleaf);
            rstofilnam(leaf1.e_att.as);
            result.e_att.ai=1;
            return(result);
    case N_MSKFFFF:		/* arg-node has no subtrees	*/
            result.e_att.ai=ead68[node->ex_lnode].t_att[2].ai & 0xffff;
            return(result);
    case N_SHL16:		/* arg-node has no subtrees	*/
            result.e_att.ai=ead68[node->ex_lnode].t_att[2].ai << 16;
            return(result);
    case N_INTEQ:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=(leaf2.e_att.ai==leaf1.e_att.ai);
            return(result);
    case N_STREQ:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_STR || leaf2.e_typ!=EV_STR)
                assert("leaf1.e_typ == EV_STR && leaf2.e_typ == EV_STR");
            result.e_att.ai=(strcmp(leaf1.e_att.as,leaf2.e_att.as)==0);
            return(result);
    case N_REGEQ:			/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_REG || leaf2.e_typ!=EV_REG)
                assert("leaf1.e_typ == EV_REG && leaf2.e_typ == EV_REG");
            result.e_att.ai=(leaf2.e_att.ar==leaf1.e_att.ar);
            return(result);
    case N_INTEQ2:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=(leaf2.e_att.ai==leaf1.e_att.ai);
            return(result);
    case N_STREQ2:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_STR || leaf2.e_typ!=EV_STR)
                assert("leaf1.e_typ == EV_STR && leaf2.e_typ == EV_STR");
            result.e_att.ai=(strcmp(leaf1.e_att.as,leaf2.e_att.as)==0);
            return(result);
    case N_REGEQ2:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_REG || leaf2.e_typ!=EV_REG)
                assert("leaf1.e_typ == EV_REG && leaf2.e_typ == EV_REG");
            result.e_att.ai=(leaf1.e_att.ar==leaf2.e_att.ar);
            return(result);
    case N_INTEQ3:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=(leaf1.e_att.ai==leaf2.e_att.ai);
            return(result);
    case N_INTEQ4:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT && leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=(leaf1.e_att.ai==leaf2.e_att.ai);
            return(result);
    case N_INTEQ5:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=(leaf1.e_att.ai==leaf2.e_att.ai);
            return(result);
    case N_LESSEQ:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=(leaf1.e_att.ai<=leaf2.e_att.ai);
            return(result);
    case N_REVAL0:		/* arg-node has left subtree	*/
/*
 * #subtrees obtained from e0780[] only valid before switch. It
 * now turns out that node may have right subtree too!!
 */
            if (leaf1.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT");
            if (leaf1.e_att.ai==0)
                return(f2786(&nodes[node->ex_rnode]));
            return(leaf1);
    case N_REVALN0:		/* arg-node has left subtree	*/
/*
 * #subtrees obtained from e0780[] only valid before switch. It
 * now turns out that node may have right subtree too!!
 */
            if (leaf1.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT");
            if (leaf1.e_att.ai!=0)
                return(f2786(&nodes[node->ex_rnode]));
            return(leaf1);
    case N_ADD:			/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=leaf1.e_att.ai+leaf2.e_att.ai;
            return(result);
    case N_CAT:			/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_STR || leaf2.e_typ!=EV_STR)
                assert("leaf1.e_typ == EV_STR && leaf2.e_typ == EV_STR");
            result.e_typ=EV_STR;
            result.e_att.as=nwstrcat(leaf1.e_att.as,leaf2.e_att.as);
            return(result);
    case N_SUB:			/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=leaf1.e_att.ai-leaf2.e_att.ai;
            return(result);
    case N_MUL:			/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=leaf2.e_att.ai*leaf1.e_att.ai;
            return(result);
    case N_DIV:			/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=leaf1.e_att.ai/leaf2.e_att.ai;
            return(result);
    case N_DIV2:		/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=leaf1.e_att.ai/leaf2.e_att.ai;
            return(result);
    case N_SHL:			/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=leaf1.e_att.ai<<leaf2.e_att.ai;
            return(result);
    case N_SHR:			/* arg-node has 2 subtrees	*/
            if (leaf1.e_typ!=EV_INT || leaf2.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT && leaf2.e_typ == EV_INT");
            result.e_att.ai=leaf1.e_att.ai>>leaf2.e_att.ai;
            return(result);
    case N_ZERO:		/* arg-node has left subtree	*/
            if (leaf1.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT");
            result.e_att.ai=(leaf1.e_att.ai==0);
            return(result);
    case N_NOT:			/* arg-node has left subtree	*/
            if (leaf1.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT");
            result.e_att.ai= ~leaf1.e_att.ai;
            return(result);
    case N_TOKEN48:		/* arg-node has no subtrees	*/
            if (node->ex_rnode==0)
                return(f2786(&nodes[tokens[node->ex_lnode].i0004]));
            return(f2786(&nodes[tokens[node->ex_lnode].i0008]));
    case N_FSTRVAL:		/* arg-node has no subtrees	*/
            leaf1.e_typ=EV_STR;
            result.e_att.as=codestrings[node->ex_lnode];
            return(result);
    case N_NOTZERO:		/* arg-node has left subtree	*/
				/* e_typ can be 0		*/
            result.e_att.ai=(leaf1.e_typ!=0);
            return(result);
    case N_STKREGVAL:		/* arg-node has no subtrees	*/
            result.e_typ=EV_REG;
            tp= &stack[stackheight-node->ex_lnode];
            if (tp->t_token!= -1)
                assert("tp->t_token == -1");
            d3=tp->t_att[0].ar;
            result.e_att.ar=d3;
            return(result);
    case N_INTTOSTR:		/* arg-node has left subtree	*/
            if (leaf1.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT");
            result.e_typ=EV_STR;
            result.e_att.as=longtos(leaf1.e_att.ai);
            return(result);
    case N_REGVAR:		/* arg-node has left subtree	*/
            if (leaf1.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT");
            d7=offtoreg(leaf1.e_att.ai);
            if (d7<0)
                result.e_att.ai=0;
            else if (d7==0)
                result.e_att.ai=1;
            else
                result.e_att.ai=2;
            return(result);
    case N_OFFTOREG:		/* arg-node has left subtree	*/
            if (leaf1.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT");
            d7=offtoreg(leaf1.e_att.ai);
            if (d7<=0)
                return(nilleaf);
            result.e_typ=EV_REG;
            result.e_att.ar=d7;
            return(result);
    case N_ISFLTTYP:		/* arg-node has left subtree	*/
				/* e_typ can be 0		*/
            if (leaf1.e_att.ai==floattype)
                result.e_att.ai=1;
            else
                result.e_att.ai=0;
            return(result);
    case N_NOT2:		/* arg-node has left subtree	*/
            if (leaf1.e_typ!=EV_INT)
                assert("leaf1.e_typ == EV_INT");
            result.e_att.ai= ~leaf1.e_att.ai;
            return(result);
    } /* end switch */
}
