#include "../../headers.h"

f6bc8(token1p,token2p,lookah,cgenflg,allowcost)
struct tokatt *token1p,*token2p;
unsigned int allowcost;
{
    unsigned int cost;
    int d6;
    register struct move *a5;
    register struct rstruct *a4;
    struct token *lfff0;

    if (tokcompare(token1p,token2p)!=0)
        return(0);

    if (token2p->t_token==-1)
    {
        if (token1p->t_token==-1)
        {
            if (tokcompare(&rstructs[token1p->t_att[0].ai].r_contents,
                        &rstructs[token2p->t_att[0].ai].r_contents)!=0
                && rstructs[token1p->t_att[0].ai].r_contents.t_token!=0)
                    return(0);

            if (token1p->t_att[0].ai!=1)
            {
                f7406(token2p->t_att[0].ai);
                rstructs[token2p->t_att[0].ai].r_contents=rstructs[token1p->t_att[0].ai].r_contents;
            }
            else
                rstructs[token1p->t_att[0].ai].r_contents=rstructs[token2p->t_att[0].ai].r_contents;
        }
        else
        {
            if (tokcompare(&rstructs[token2p->t_att[0].ai].r_contents,token1p)!=0)
                return(0);
            f7406(token2p->t_att[0].ai);
            rstructs[token2p->t_att[0].ai].r_contents= *token1p;
        }
        for (a4=rstructs; a4<rstructs+NREGS; a4++)
        {
            if (a4->r_contents.t_token!=0)
            {
                if (a4->r_contents.t_token<=0)
                    assert("rp->r_contents.t_token > 0");
                lfff0= &tokens[a4->r_contents.t_token];
                for (d6=0; d6<TOKENSIZE; d6++)
                {
                    if (lfff0->t_type[d6]!=EV_REG)
                        continue;
                    if (a4->r_contents.t_att[d6].ar!=token2p->t_att[0].ar)
                        continue;
                    f7406(a4-rstructs);
                    break;
                }
            }
        }
    }
    else if (token1p->t_token==-1)
    {
        if (tokcompare(token2p,&rstructs[token1p->t_att[0].ar].r_contents)!=0)
            return(0);
        rstructs[token1p->t_att[0].ar].r_contents= *token2p;
    }
    for (a5=moves; a5<moves+NMOVES; a5++)
        if (f8218(token1p,&e5f20[a5->i0000],a5->i0004)!=0
            && f8218(token2p,&e5f20[a5->i0008],a5->i000c)!=0)
            break;
    if (a5>=moves+NMOVES)
        assert("mp<moves+NMOVES");
    if (a5->m_ruleidx!=0)
    {
        stack[stackheight]= *token2p;
        stack[stackheight+1]= *token1p;
        stackheight+=2;
        cost=codegen(&rules[a5->m_ruleidx],lookah,cgenflg,allowcost,0);
        if (cost<=allowcost)
            cost+=costfunc(a5->costnode1,a5->costnode2);
        stackheight-=2;
    }
    else
        cost=0;
    return(cost);
}
