/*
 * Partiele evaluator van F2786() met als input elke node.
 * Resultaat: voor elke node een aantal C-instructies, nl.
 * die instructies waarmee F2786() de leaf bepaalt.
 */
#include "headers.h"
#include "node.h"

struct expr
{
	int node,opr;
	struct expr *el,*er,*typ;
};

struct expr *F2786();

main()
{
	struct node *np;
	struct Leaf result;
	int i;

	for (i=0,np= &nodes[0]; np<(struct node *)e58d8; i++,np++)
	{
		nodestr[0]='\0';
		n_level=0;
		result=F2786(np);
		printf("/* subnodes:\n%s*/\n\n",nodestr);
		printf("e_typ: %s\n\n",result.e_typ);
		printf("e_att: %s\n\n\n",result.e_att);
	}
}

numeric(s)
char *s;
{
	while (*s!='\0')
	{
		if (*s<'0' || *s>'9')
			return(0);
		s++;
	}
	return(1);
}

struct expr *F2786(node)
struct node *node;
{
    struct expr *expr1,*expr2,*result;
    char tp[80],tmpstr[80];
    int d5;

    d5=e0780[node->n_config];
    if (d5&N_LEVAL)
    {
        expr1=F2786(&nodes[node->ex_lnode]);
        if ((d5&N_LTYPE) && strcmp(expr1.e_typ,"0")==0)
            return(nilleaf);
    }
    if (d5&N_REVAL)
    {
        expr2=F2786(&nodes[node->ex_rnode]);
        if ((d5&N_RTYPE) && strcmp(expr2.e_typ,"0")==0)
            return(nilleaf);
    }

    result=(struct expr *)malloc(sizeof(struct expr));
    sprintf(result.e_typ,"EV_INT");
    switch(node->n_config)
    {
    default:
            sprintf(result.e_typ,"FALSE");
	    sprintf(result.e_att,"FALSE");
	    return(result);
    case N_TOKENS:			/* arg-node has no subtrees	*/
            if (node->ex_lnode!=0)
		sprintf(tp,"&stack[stackheight-%d",node->ex_lnode);
            else
		sprintf(tp,"e24d4");
            sprintf(result.e_typ,"tokens[(%s)->t_token].t_type[%d]",tp,node->ex_rnode-1);
            sprintf(result.e_att,"(%s)->t_att[%d]",tp,node->ex_rnode-1);
            return(result);
    case N_EAC00:		/* arg-node has no subtrees	*/
	    sprintf(result.e_typ,"eac00[%d].e_typ",node->ex_lnode-1);
	    sprintf(result.e_att,"eac00[%d].e_att",node->ex_lnode-1);
	    return(result);
    case N_INTVAL:		/* arg-node has no subtrees	*/
            sprintf(result.e_typ,"EV_INT");
            sprintf(result.e_att,"%d",(node->ex_rnode<<16)|(node->ex_lnode&0xffff));
            return(result);
    case N_REGNO:		/* arg-node has no subtrees	*/
            sprintf(result.e_typ,"EV_REG");
            sprintf(result.e_att,"%d",node->ex_lnode);
            return(result);
    case N_IREGNO:		/* arg-node has no subtrees	*/
            sprintf(result.e_typ,"EV_REG");
            sprintf(result.e_att,"allocregs[%d]",node->ex_lnode-1);
            return(result);
    case N_SIGNEQ:		/* arg-node has 2 subtrees	*/
            sprintf(result.e_typ,"EV_INT");
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
	    {
	      if (atoi(expr1.e_att)>=0 ? atoi(expr2.e_att)>=0 : atoi(expr2.e_att)<0)
	        sprintf(result.e_att,"1");
	      else
	        sprintf(result.e_att,"0");
	    }
	    else if (numeric(expr1.e_att))
	    {
	      if (atoi(expr1.e_att)>=0)
	        sprintf(result.e_att,"(%s)>=0",expr2.e_att);
	      else
	        sprintf(result.e_att,"(%s)<0",expr2.e_att);
	    }
	    else if (numeric(expr2.e_att))
	    {
	      if (atoi(expr2.e_att)>=0)
	        sprintf(result.e_att,"(%s)>=0",expr1.e_att);
	      else
	        sprintf(result.e_att,"(%s)<0",expr1.e_att);
	    }
	    sprintf(result.e_att,"(%s) >= 0 ? (%s)>=0 : (%s) < 0",expr1.e_att,expr2.e_att,expr2.e_att);
            return(result);
    case N_NSIGNED:		/* arg-node has 2 subtrees	*/
	    sprintf(result.e_att,"n_nsigned(%s,%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_NUNSIGNED:		/* arg-node has 2 subtrees	*/
	    sprintf(result.e_att,"n_nunsigned(%s,%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_ROMPARS:		/* arg-node has no subtrees	*/
	    sprintf(result.e_att,"n_rompars(eac00[%d])",node->ex_lnode);
            return(result);
    case N_FILNAM:		/* arg-node has no subtrees	*/
            sprintf(result.e_att,"1/*n_filnam*/");
            return(result);
    case N_MSKFFFF:		/* arg-node has no subtrees	*/
            sprintf(result.e_att,"ead68[%d].t_att[2].ai & 0xffff",node->ex_lnode);;
            return(result);
    case N_SHL16:		/* arg-node has no subtrees	*/
            sprintf(result.e_att,"ead68[%d].t_att[2].ai << 16)",node->ex_lnode);
            return(result);
    case N_INTEQ:		/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
	    {
	      if (atoi(expr1.e_att)==atoi(expr2.e_att))
		sprintf(result.e_att,"1");
	      else
		sprintf(result.e_att,"0");
	    }
	    else if (numeric(expr1.e_att))
	      sprintf(result.e_att,"%s==(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
	      sprintf(result.e_att,"(%s)==%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)==(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_STREQ:		/* arg-node has 2 subtrees	*/
            sprintf(result.e_att,"strcmp(%s,%s)==0",expr1.e_att,expr2.e_att);
            return(result);
    case N_REGEQ:			/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
	    {
	      if (atoi(expr1.e_att)==atoi(expr2.e_att))
		sprintf(result.e_att,"1");
	      else
		sprintf(result.e_att,"0");
	    }
	    else if (numeric(expr1.e_att))
	      sprintf(result.e_att,"%s==(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
	      sprintf(result.e_att,"(%s)==%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)==(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_INTEQ2:		/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
	    {
	      if (atoi(expr1.e_att)==atoi(expr2.e_att))
		sprintf(result.e_att,"1");
	      else
		sprintf(result.e_att,"0");
	    }
	    else if (numeric(expr1.e_att))
	      sprintf(result.e_att,"%s==(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
	      sprintf(result.e_att,"(%s)==%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)==(%s)",expr2.e_att,expr1.e_att);
            return(result);
    case N_STREQ2:		/* arg-node has 2 subtrees	*/
            sprintf(result.e_att,"strcmp(%s,%s)==0",expr1.e_att,expr2.e_att);
            return(result);
    case N_REGEQ2:		/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
	    {
	      if (atoi(expr1.e_att)==atoi(expr2.e_att))
		sprintf(result.e_att,"1");
	      else
		sprintf(result.e_att,"0");
	    }
	    else if (numeric(expr1.e_att))
	      sprintf(result.e_att,"%s==(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
	      sprintf(result.e_att,"(%s)==%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)==(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_INTEQ3:		/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
	    {
	      if (atoi(expr1.e_att)==atoi(expr2.e_att))
		sprintf(result.e_att,"1");
	      else
		sprintf(result.e_att,"0");
	    }
	    else if (numeric(expr1.e_att))
	      sprintf(result.e_att,"%s==(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
	      sprintf(result.e_att,"(%s)==%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)==(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_INTEQ4:		/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
	    {
	      if (atoi(expr1.e_att)==atoi(expr2.e_att))
		sprintf(result.e_att,"1");
	      else
		sprintf(result.e_att,"0");
	    }
	    else if (numeric(expr1.e_att))
	      sprintf(result.e_att,"%s==(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
	      sprintf(result.e_att,"(%s)==%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)==(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_INTEQ5:		/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
	    {
	      if (atoi(expr1.e_att)==atoi(expr2.e_att))
		sprintf(result.e_att,"1");
	      else
		sprintf(result.e_att,"0");
	    }
	    else if (numeric(expr1.e_att))
	      sprintf(result.e_att,"%s==(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
	      sprintf(result.e_att,"(%s)==%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)==(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_LESSEQ:		/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
	    {
	      if (atoi(expr1.e_att)<=atoi(expr2.e_att))
		sprintf(result.e_att,"1");
	      else
		sprintf(result.e_att,"0");
	    }
	    else if (numeric(expr1.e_att))
	      sprintf(result.e_att,"%s<=(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
	      sprintf(result.e_att,"(%s)<=%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)<=(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_REVAL0:		/* arg-node has left subtree	*/
	    n_level++;
	    expr2=F2786(&nodes[node->ex_rnode]);	/* gevaarlijk!! */
	    n_level--;
	    if (numeric(expr1.e_att))
	    {
	      if (atoi(expr1.e_att)==0)
	      {
		sprintf(result.e_typ,"%s",expr2.e_typ);
		sprintf(result.e_att,"%s",expr2.e_att);
	      }
	      else
              {
		sprintf(result.e_typ,"%s",expr1.e_typ);
		sprintf(result.e_att,"%s",expr1.e_att);
              }
	    }
	    else
            {
	      if (strcmp(expr1.e_typ,expr2.e_typ)==0)
	        sprintf(result.e_typ,"%s",expr1.e_typ);
	      else
	        sprintf(result.e_typ,"(%s)==0 ? (%s) : (%s)",expr1.e_att,expr2.e_typ,expr1.e_typ);
	      sprintf(result.e_att,"(%s)==0 ? (%s) : (%s)",expr1.e_att,expr2.e_att,expr1.e_att);
            }
	    return(result);
    case N_REVALN0:		/* arg-node has left subtree	*/
	    n_level++;
	    expr2=F2786(&nodes[node->ex_rnode]);	/* gevaarlijk!! */
	    n_level--;
	    if (numeric(expr1.e_att))
	    {
	      if (atoi(expr1.e_att)!=0)
	      {
		sprintf(result.e_typ,"%s",expr2.e_typ);
		sprintf(result.e_att,"%s",expr2.e_att);
	      }
	      else
              {
		sprintf(result.e_typ,"%s",expr1.e_typ);
		sprintf(result.e_att,"%s",expr1.e_att);
              }
	    }
	    else
            {
	      if (strcmp(expr1.e_typ,expr2.e_typ)==0)
	        sprintf(result.e_typ,"%s",expr1.e_typ);
	      else
	        sprintf(result.e_typ,"(%s)!=0 ? (%s) : (%s)",expr1.e_att,expr2.e_typ,expr1.e_typ);
	      sprintf(result.e_att,"(%s)!=0 ? (%s) : (%s)",expr1.e_att,expr2.e_att,expr1.e_att);
            }
	    return(result);
    case N_ADD:			/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
              sprintf(result.e_att,"%d",atoi(expr1.e_att)+atoi(expr2.e_att));
	    else if (numeric(expr1.e_att))
              sprintf(result.e_att,"%s+(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
              sprintf(result.e_att,"(%s)+%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)+(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_CAT:			/* arg-node has 2 subtrees	*/
            sprintf(result.e_typ,"EV_STR");
            sprintf(result.e_att,"nwstrcat(%s,%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_SUB:			/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
              sprintf(result.e_att,"%d",atoi(expr1.e_att)-atoi(expr2.e_att));
	    else if (numeric(expr1.e_att))
              sprintf(result.e_att,"%s-(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
              sprintf(result.e_att,"(%s)-%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)-(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_MUL:			/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
              sprintf(result.e_att,"%d",atoi(expr1.e_att)*atoi(expr2.e_att));
	    else if (numeric(expr1.e_att))
              sprintf(result.e_att,"%s*(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
              sprintf(result.e_att,"(%s)*%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)*(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_DIV:			/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
              sprintf(result.e_att,"%d",atoi(expr1.e_att)/atoi(expr2.e_att));
	    else if (numeric(expr1.e_att))
              sprintf(result.e_att,"%s/(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
              sprintf(result.e_att,"(%s)/%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)/(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_DIV2:		/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
              sprintf(result.e_att,"%d",atoi(expr1.e_att)/atoi(expr2.e_att));
	    else if (numeric(expr1.e_att))
              sprintf(result.e_att,"%s/(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
              sprintf(result.e_att,"(%s)/%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)/(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_SHL:			/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
              sprintf(result.e_att,"%d",atoi(expr1.e_att)<<atoi(expr2.e_att));
	    else if (numeric(expr1.e_att))
              sprintf(result.e_att,"%s<<(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
              sprintf(result.e_att,"(%s)<<%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)<<(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_SHR:			/* arg-node has 2 subtrees	*/
	    if (numeric(expr1.e_att) && numeric(expr2.e_att))
              sprintf(result.e_att,"%d",atoi(expr1.e_att)>>atoi(expr2.e_att));
	    else if (numeric(expr1.e_att))
              sprintf(result.e_att,"%s>>(%s)",expr1.e_att,expr2.e_att);
	    else if (numeric(expr2.e_att))
              sprintf(result.e_att,"(%s)>>%s",expr1.e_att,expr2.e_att);
	    else
              sprintf(result.e_att,"(%s)>>(%s)",expr1.e_att,expr2.e_att);
            return(result);
    case N_ZERO:		/* arg-node has left subtree	*/
	    if (numeric(expr1.e_att))
	    {
	      if (atoi(expr1.e_att)==0)
		sprintf(result.e_att,"1");
	      else
		sprintf(result.e_att,"0");
	    }
	    else
              sprintf(result.e_att,"(%s)==0",expr1.e_att);
            return(result);
    case N_NOT:			/* arg-node has left subtree	*/
	    if (numeric(expr1.e_att))
              sprintf(result.e_att,"%d",~atoi(expr1.e_att));
	    else
              sprintf(result.e_att,"~(%s)",expr1.e_att);
            return(result);
    case N_TOKEN48:		/* arg-node has no subtrees	*/
	    n_level++;
            if (node->ex_rnode==0)
                result=F2786(&nodes[tokens[node->ex_lnode].i0004]);
	    else
                result=F2786(&nodes[tokens[node->ex_lnode].i0008]);
	    n_level--;
	    return(result);
    case N_FSTRVAL:		/* arg-node has no subtrees	*/
            sprintf(expr1.e_typ,"EV_STR");
            sprintf(result.e_att,"\"%s\"",e58d8[node->ex_lnode]);
            return(result);
    case N_NOTZERO:		/* arg-node has left subtree	*/
				/* e_typ can be 0		*/
	    if (numeric(expr1.e_att))
	    {
	      if (atoi(expr1.e_att)!=0)
		sprintf(result.e_att,"1");
	      else
		sprintf(result.e_att,"0");
	    }
	    else
              sprintf(result.e_att,"(%s)!=0",expr1.e_att);
            return(result);
    case N_STKREGVAL:		/* arg-node has no subtrees	*/
            sprintf(result.e_typ,"EV_REG");
            sprintf(tp,"&stack[stackheight-%d]",node->ex_lnode);
            sprintf(result.e_att,"(%s)->t_att[0].ar",tp);
            return(result);
    case N_INTTOSTR:		/* arg-node has left subtree	*/
            sprintf(result.e_typ,"EV_STR");
	    if (numeric(expr1.e_att))
              sprintf(result.e_att,"\"%s\"",expr1.e_att);
	    else
              sprintf(result.e_att,"longtos(%s)",expr1.e_att);
            return(result);
    case N_REGVAR:		/* arg-node has left subtree	*/
	    sprintf(result.e_att,"(x=offtoreg(%s))<0 ? 0 : ((x==0)?1:2)",expr1.e_att);
            return(result);
    case N_OFFTOREG:		/* arg-node has left subtree	*/
            sprintf(result.e_typ,"offtoreg(%s)<=0 ? 0 : EV_REG",expr1.e_att);
            sprintf(result.e_att,"(x=offtoreg(%s))<=0 ? 0 : x)",expr1.e_att);
            return(result);
    case N_ISFLTTYP:		/* arg-node has left subtree	*/
				/* e_typ can be 0		*/
	    sprintf(result.e_att,"(%s)==floattype",expr1.e_att);
            return(result);
    case N_NOT2:		/* arg-node has left subtree	*/
	    if (numeric(expr1.e_att))
              sprintf(result.e_att,"%d",~atoi(expr1.e_att));
	    else
              sprintf(result.e_att,"~(%s)",expr1.e_att);
            return(result);
    } /* end switch */
}
