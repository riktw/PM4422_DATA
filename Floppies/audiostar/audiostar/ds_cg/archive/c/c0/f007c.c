#include <stdio.h>
#include "../../headers.h"
#include "../../cgcode.h"

#define	DEBUG
#define	DDEBUG

#ifdef DEBUG
#define	debugmsg(s1)	if (debug) fprintf(stderr,"%-*d%s\n",cglevel*4,cglevel,s1)
#define	debmsg1(s1,s2)		if (debug) fprintf(stderr,s1,s2)
#define	debmsg2(s1,s2,s3)	if (debug) fprintf(stderr,s1,s2,s3)
#define	debmsg3(s1,s2,s3,s4)	if (debug) fprintf(stderr,s1,s2,s3,s4)
#else
#define	debugmsg(s1)
#define	debmsg1(s1,s2)
#define	debmsg2(s1,s2,s3)
#define	debmsg3(s1,s2,s3,s4)
#endif DEBUG

#ifdef DDEBUG
#define	ddebmsg1(s1,s2)		if (debug) fprintf(stderr,s1,s2)
#define	ddebmsg2(s1,s2,s3)	if (debug) fprintf(stderr,s1,s2,s3)
#define	ddebmsg3(s1,s2,s3,s4)	if (debug) fprintf(stderr,s1,s2,s3,s4)
#else
#define	ddebmsg1(s1,s2)
#define	ddebmsg2(s1,s2,s3)
#define	ddebmsg3(s1,s2,s3,s4)
#endif DDEBUG

#define	assign2(v,p)	{if ((v= *p++)>=128) v=((v-128)<<8)|*p++;}

codegen(rulep,lookah,cgenflg,allowcost,rstrucidx)
char *rulep;
int lookah,cgenflg;
/*
 * cgenflg wordt via-via doorgegeven, maar uiteindelijk slechts in
 * codegen() (cgenflg),f71e2() (arg1) en costfunc() (arg1) gebruikt.
 */
unsigned int allowcost;
int rstrucidx;
/*
 * arg5 wordt intern en (via lf9ac) in refcount() (arg1), chgreftcount() (arg1) en
 * f7420() (arg1) gebruikt. Het is een index in rstructs[].
 * De enige manier waarop codegen() met arg5!=0 wordt aangeroepen is
 * vanuit codegen() via f8d14(). Arg5 wordt arg5 van f8d14().
 */
{
#define	origcp		a3
#define	n		lfff0
#define	distance	lffe8
#define	mindistance	lffec
#define	mincost		d4
#define	cost		lfa08
#define	nregneeded	lf974
#define	result		lf9a0
#define	emrepplen	lf8e8
#define	addcost		d6

	int node;
	unsigned int mincost;
	int d5,addcost,d7;
	char *matchrulesp;
	int n;
	unsigned int mindistance,distance;
	int ruleidx,npos,lffd8;
	int ruleidxs[50];
	int lff08[MAXRULE];
	struct struct1268 lfa10;
	unsigned int cost; int lfa04;
	struct token *lf9f8;
	int lf9f4;
	struct rstruct **lf9ec;
	struct tokatt lf9dc,lf9cc;
	int lf9c0[3],lf9bc,lf9b8,lf9b4;
	int lf9ac,codstridx;
	struct leaf result;
	int costnode2,costnode1,size,size2,lf98c,tokpatt[5],nregneeded;
	struct tokatt *stkpsav[MAXCREG];
	struct struct16 *f90b0sav[MAXCREG];
	int *ead70sav[MAXCREG];
	struct struct16 *f90b0ret;
	struct tokatt lf8ec[5];
	int emrepplen,emreptok,coerc,stackincr;
	struct structx *lf8d8,*lf8d4,*lf8d0;
	char *origcp;
	struct tokatt *stackp;

	struct rstruct *a2;

	origcp=rulep;
	addcost=0;
	coerc=0;
	cglevel++;
	debugmsg("Entering codegen");
	for (;;)
	{
	ddebmsg1("rulep=0x%x\n",rulep);
	switch(*rulep++&0x1f)
	{
	default:
		assert("FALSE");
	case NEXTEM:
		debugmsg("NEXTEM");
		tokpatlen=0;
		nallreg=0;
		if (cgenflg)
		{
			strtblcompact();
			addcost=0;
		}
		else if (--lookah<=0)
			goto cgreturn;
		if (stackheight>13)
		{
			addcost+=f8e22(&stack[6],lookah,cgenflg);
			ddebmsg1("addcost=0x%x\n",addcost);
		}
/*
 * Read a number of new em instructions and try to match them.
 */
		matchrulesp=f71e2(cgenflg);
		ddebmsg1("matchrulesp=0x%x\n",matchrulesp);
		if (matchrulesp==0)
		{
			if (!cgenflg)
				goto cgreturn;
			rulep--;
			ddebmsg1("rulep=0x%x\n",rulep);
			debugmsg("pseudo");
			empseudo();
			break;
		}
		stkregscnt();
		n= *matchrulesp++;
		ddebmsg1("n=0x%x\n",n);
		ddebmsg1("matchrulesp=0x%x\n",matchrulesp);
		if (n<=0 || n>26)
			assert("n>0 && n<=MAXRULE");
		if (n>1)
		{
			mindistance=0x7fff;
			ddebmsg1("mindistance=0x%x\n",mindistance);
			npos=0;
			for (d7=0; d7<n; d7++)
			{
				assign2(ruleidx,matchrulesp);
				ddebmsg1("ruleidx=0x%x\n",ruleidx);
				ddebmsg1("matchrulesp=0x%x\n",matchrulesp);
				distance=f89c0(ruleidx);
				debmsg2("distance of pos %d is %u\n",d7,distance);
				if (distance<=mindistance)
				{
					if (distance<mindistance)
					{
						if (distance==0)
							goto I0484;
						npos=0;
						mindistance=distance;
					}
					ruleidxs[npos]=ruleidx;
					ddebmsg2("ruleidxs[%d]=0x%x\n",npos,ruleidx);
					npos++;
				}
			}
			if (mindistance>=0x7fff)
				assert("mindistance<MAXINT");
			if (npos>1) /* several alternatives with same dist */
			{
				s1268gtol(&lfa10);
				mincost=allowcost-addcost+1;
				for (d7=0; d7<npos; d7++)
				{
					cost=codegen(&rules[ruleidxs[d7]],lookah,0,mincost,0);
					debmsg3("mincost %u,cost %u,pos %d\n",mincost,cost,d7);
					if (cost<mincost)
					{
						mincost=cost;
						ruleidx=ruleidxs[d7];
						ddebmsg2("ruleidx=0x%x (ruleidxs[%d])\n",ruleidx,d7);
					}
					s1268ltog(&lfa10);
				}
				if (mincost+addcost<=allowcost)
					goto I0484;
				addcost+=mincost;
				ddebmsg1("addcost=0x%x\n",addcost);
				if (origcp==0)
					assert("origcp!=startupcode");
				debugmsg("BROKE");
				goto cgreturn;
			}
			ruleidx=ruleidxs[0];
			ddebmsg1("ruleidx=0x%x\n",ruleidx);
		}
		else
		{
			assign2(ruleidx,matchrulesp);
			ddebmsg1("ruleidx=0x%x\n",ruleidx);
		}
I0484:
		rulep= &rules[ruleidx];
		ddebmsg2("rulep=0x%x (&rules[%d])\n",rulep,ruleidx);
		break;
	case COERC:
		debugmsg("COERC");
		tokpatlen=1;
		coerc=1;
		break;
	case XXMATCH:
		debugmsg("XXMATCH");
	case XMATCH:
		debugmsg("XMATCH");
		tokpatlen=(rulep[-1]>>5)&7;
		ddebmsg1("tokpatlen=0x%x\n",tokpatlen);
		for (d7=0; d7<tokpatlen; d7++)
		{
			assign2(tokpatt[d7],rulep);
			ddebmsg2("tokpatt[%d]=0x%x\n",d7,tokpatt[d7]);
			ddebmsg1("rulep=0x%x\n",rulep);
		}
		tokpatt[d7]=0;
		break;
	case MATCH:
		debugmsg("MATCH");
		tokpatlen=(rulep[-1]>>5)&7;
		ddebmsg1("tokpatlen=0x%x\n",tokpatlen);
		for (d7=0; d7<tokpatlen; d7++)
		{
			assign2(tokpatt[d7],rulep);
			ddebmsg2("tokpatt[%d]=0x%x\n",d7,tokpatt[d7]);
			ddebmsg1("rulep=0x%x\n",rulep);
		}
		tokpatt[d7]=0;
		stackp= &stack[stackheight-1];
		ddebmsg1("stackp=0x%x\n",stackp);
		for (d7=0; d7<tokpatlen && stackp>=stack; stackp--)
		{
			size=getsize(stackp);
			ddebmsg1("size=0x%x\n",size);
			for (; d7<tokpatlen; d7++)
			{
				size2=getsize2(tokpatt[d7]);
				ddebmsg1("size2=0x%x\n",size2);
				if (size<size2)
					break;
				size-=size2;
				ddebmsg1("size=0x%x\n",size);
			}
			if (d7<tokpatlen && size!=0)
			{
				addcost+=f8e22(stackp,lookah,cgenflg);
				ddebmsg1("addcost=0x%x\n",addcost);
				if (addcost<allowcost)
					break;
				if (origcp==0)
					assert("origcp!=startupcode");
				debugmsg("BROKE");
				goto cgreturn;
			}
		}
		stackp= &stack[stackheight-1];
		ddebmsg1("stackp=0x%x\n",stackp);
		for (d7=0; d7<tokpatlen && stackp>=stack; d7++,stackp--)
		{
			size=getsize(stackp);
			ddebmsg1("size=0x%x\n",size);
			size2=getsize2(tokpatt[d7]);
			ddebmsg1("size2=0x%x\n",size2);
			if (size2!=size)
			{
				addcost+=f8e22(stackp,lookah,cgenflg);
				ddebmsg1("addcost=0x%x\n",addcost);
				if (addcost<allowcost)
					break;
				if (origcp==0)
					assert("origcp!=startupcode");
				debugmsg("BROKE");
				goto cgreturn;
			}
		}
		for(;;)
		{
			stackp= &stack[stackheight-1];
			ddebmsg1("stackp=0x%x\n",stackp);
			for (d7=0,nregneeded=0; d7<tokpatlen && stackp>=stack; d7++,stackp--)
			{
				if (f8218(stackp,&e5f20[tokpatt[d7]],0)!=0)
					continue;
				f90b0ret=f90b0(stackp,&e5f20[tokpatt[d7]]);
				ddebmsg1("f90b0ret=0x%x\n",f90b0ret);
				if (f90b0ret==0)
				{
					for (d5=0; d5<nregneeded; d5++)
					{
						stkpsav[d5]-=(stackp-stack)+1;
						ddebmsg2("stkpsav[%d]=0x%x\n",d5,stkpsav[d5]);
					}
					addcost+=f8e22(stackp,lookah,cgenflg);
					ddebmsg1("addcost=0x%x\n",addcost);
					if (addcost<allowcost)
						break;
					if (origcp==0)
						assert("origp!=startupcode");
					debugmsg("BROKE");
					goto cgreturn;
				}
				if (f90b0ret->i0004[0]==0)
				{
					addcost+=f8d14(stackp,f90b0ret,lookah,cgenflg,0);
					ddebmsg1("addcost=0x%x\n",addcost);
					if (addcost<allowcost)
						continue;
					if (origcp==0)
						assert("origcp!=startupcode");
					debugmsg("BROKE");
					goto cgreturn;
				}
				if (nregneeded>=4)
					assert("nregneeded<MAXCREG");
				stkpsav[nregneeded]=stackp;
				ddebmsg2("stkpsav[%d]=0x%x\n",nregneeded,stackp);
				f90b0sav[nregneeded]=f90b0ret;
				ddebmsg2("f90b0sav[%d]=0x%x\n",nregneeded,f90b0ret);
				ead70sav[nregneeded]=ead70;
				ddebmsg2("ead70sav[%d]=0x%x\n",nregneeded,ead70);
				nregneeded++;
				ddebmsg1("nregneeded=0x%x\n",nregneeded);
			}
			if (stackheight<tokpatlen)
			{
/*
 * Increase stack to fit in token pattern.
 */
				stackincr=tokpatlen-stackheight;
				ddebmsg1("stackincr=0x%x\n",stackincr);
/*
 * Move stack contents.
 */
				for (d5=stackheight-1; d5>=0; d5--)
				{
					stack[stackincr+d5]=stack[d5];
					ddebmsg2("stack[%d]=stack[%d]\n",stackincr+d5,d5);
				}
/*
 * Zero new space
 */
				for (d5=0; d5<stackincr; d5++)
				{
					stack[d5].t_token=0;
					ddebmsg1("stack[%d].t_token=0\n",d5);
				}
				stackheight+=stackincr;
				ddebmsg1("stackheight=0x%x\n",stackheight);
				for (d5=0; d5<nregneeded; d5++)
				{
					stkpsav[d5]+=stackincr;
					ddebmsg2("stkpsav[%d]=0x%x\n",d5,stkpsav[d5]);
				}
/*
 * Point to top of empty space.
 */
				stackp= &stack[stackincr-1];
				ddebmsg1("stackp=0x%x\n",stackp);
				while (d7<tokpatlen && stackp>=stack)
				{
					f90b0ret=f90b0(0,&e5f20[tokpatt[d7]]);
					ddebmsg1("f90b0ret=0x%x\n",f90b0ret);
					if (f90b0ret!=0)
					{
						if (cgenflg)
							assert("toplevel");
						for (d5=0; d5<nregneeded; d5++)
							freemem(ead70sav[d5]);
						addcost=0x8063;
						ddebmsg1("addcost=0x%x\n",addcost);
						if (origcp==0)
							assert("origcp!=startupcode");
						debugmsg("BROKE");
						goto cgreturn;;
					}
					if (f90b0ret->i0004[0]==0)
					{
						addcost+=f8d14(stackp,f90b0ret,lookah,cgenflg,0);
						ddebmsg1("addcost=0x%x\n",addcost);
						if (addcost<allowcost)
							continue;
						if (origcp==0)
							assert("origcp!=startupcode");
						debugmsg("BROKE");
						goto cgreturn;;
					}
					if (nregneeded>=4)
						assert("nregneeded<MAXCREG");
					stkpsav[nregneeded]=stackp;
					ddebmsg2("stkpsav[%d]=0x%x\n",nregneeded,stackp);
					f90b0sav[nregneeded]=f90b0ret;
					ddebmsg2("f90b0sav[%d]=0x%x\n",nregneeded,f90b0ret);
					ead70sav[nregneeded]=ead70;
					ddebmsg2("ead70sav[%d]=0x%x\n",nregneeded,ead70);
					nregneeded++;
					ddebmsg1("nregneeded=0x%x\n",nregneeded);
					d7++;
					ddebmsg1("d7=0x%x\n",d7);
					stackp--;
					ddebmsg1("stackp=0x%x\n",stackp);
				}
			}
			else
			{
/*
 * Stack is large enough to contain token pattern
 */
				stackincr=0;
				ddebmsg1("stackincr=0x%x\n",stackincr);
			}
			if (d7!=tokpatlen)
				assert("i==tokpatlen");
			if (nregneeded==0)
				break;
			s1268gtol(&lfa10);
			mincost=allowcost-addcost+1;
			ddebmsg1("mincost=0x%x\n",mincost);
			lf8d8=f3868(ead70sav,nregneeded);
			ddebmsg1("lf8d8=0x%x\n",lf8d8);
			lf8d0=0;
			while (lf8d8!=0)
			{
				lf8d4=lf8d8->p0000;
				ddebmsg1("lf8d4=0x%x\n",lf8d4);
				for (d7=0,cost=0; d7<nregneeded && mincost<=cost; d7++)
				{
					cost+=f8d14(stkpsav[d7],f90b0sav[d7],lookah,0,lf8d8->x_regidx[d7]);
					ddebmsg1("cost=0x%x\n",cost);
				}
				if (cost<mincost)
				{
					cost+=codegen(rulep,lookah,0,mincost-cost,0);
					ddebmsg1("cost=0x%x\n",cost);
				}
				if (cost<mincost)
				{
					mincost=cost;
					ddebmsg1("mincost=0x%x\n",mincost);
					lf8d0=lf8d8;
					ddebmsg1("lf8d0=0x%x\n",lf8d0);
				}
				else
					freemem(lf8d8);
				s1268ltog(&lfa10);
				lf8d8=lf8d4;
				ddebmsg1("lf8d8=0x%x\n",lf8d8);
			}
			for (d7=0; d7<nregneeded; d7++)
				freemem(ead70sav[d7]);
			if (mincost+addcost>allowcost)
			{
				if (lf8d0!=0)
					freemem(lf8d0);
				if (tokpatlen!=stackincr)
				{
					if (stackincr!=0)
					{
						if (allowcost<0x7fff)
						{
							addcost=allowcost+1;
							if (origcp==0)
								assert("origcp!=startupcode");
							debugmsg("BROKE");
							goto cgreturn;
						}
/*
 * Remove empty space from stack.
 */
						for (d7=0; d7<stackheight-stackincr; d7++)
						{
							stack[d7]=stack[stackincr+d7];
							ddebmsg2("stack[%d]=stack[%d]\n",d7,stackincr+d7);
						}
						stackheight-=stackincr;
						ddebmsg1("stackheight=0x%x\n",stackheight);
						addcost+=f8e22(&stack[stackheight-1],lookah,cgenflg);
						ddebmsg1("addcost=0x%x\n",addcost);
					}
					else
					{
						addcost+=f8e22(&stack[0],lookah,cgenflg);
						ddebmsg1("addcost=0x%x\n",addcost);
					}
					if (addcost<allowcost)
						continue;
					if (origcp==0)
						assert("origcp!=startupcode");
					debugmsg("BROKE");
					goto cgreturn;
				}
				mincost+=addcost;
				ddebmsg1("mincost=0x%x\n",mincost);
				if (origcp==0)
					assert("origcp!=startupcode");
				debugmsg("BROKE");
				goto cgreturn;
			}
			for (d7=0; d7<nregneeded; d7++)
			{
				addcost+=f8d14(stkpsav[d7],f90b0sav[d7],lookah,cgenflg,lf8d0->x_regidx[d7]);
				ddebmsg1("addcost=0x%x\n",addcost);
			}
			freemem(lf8d0);
			break;
		}
		break;
	case REMOVE:
		debugmsg("REMOVE");
		if ((rulep[-1]&0x20)!=0)
		{
			assign2(lfa04,rulep);
			ddebmsg1("lfa04=0x%x\n",lfa04);
			ddebmsg1("rulep=0x%x\n",rulep);
			assign2(node,rulep)
			ddebmsg1("node=0x%x\n",node);
			ddebmsg1("rulep=0x%x\n",rulep);
		}
		else
		{
			assign2(lfa04,rulep);
			ddebmsg1("lfa04=0x%x\n",lfa04);
			ddebmsg1("rulep=0x%x\n",rulep);
			node=0;
			ddebmsg1("node=0x%x\n",node);
		}
		for (stackp= &stack[stackheight-tokpatlen-1]; stackp>=stack; stackp--)
		{
			if (f8218(stackp,&e5f20[lfa04],node)!=0)
			{
				addcost+=f8e22(stackp,lookah,cgenflg);
				ddebmsg1("addcost=0x%x\n",addcost);
				if (addcost<allowcost)
					break;
				if (origcp==0)
					assert("origcp!=startupcode");
				debugmsg("BROKE");
				goto cgreturn;
			}
		}
		for (a2= &rstructs[2]; a2<&rstructs[NREGS]; a2++)
			if (f8218(&a2->r_contents,&e5f20[lfa04],node))
			{
				a2->r_contents.t_token=0;
				ddebmsg1("0x%x->r_contents.t_token=0\n",a2);
			}
		break;
	case RREMOVE:
		debugmsg("RREMOVE");
		assign2(node,rulep);
		ddebmsg1("node=0x%x\n",node);
		ddebmsg1("rulep=0x%x\n",rulep);
		result=f2786(&nodes[node]);
		ddebmsg1("result.e_typ=0x%x\n",result.e_typ);
		ddebmsg1("result.e_att.ai=0x%x\n",result.e_att.ai);
		if (result.e_typ!=EV_REG)
			assert("result.e_typ==EV_REG");
		for (stackp= &stack[stackheight-tokpatlen-1]; stackp>=stack; stackp--)
		{
			if (stackp->t_token== -1)
			{
				if (result.e_att.ar==stackp->t_att[0].ar)
					goto I148e;
			}
			else
			{
				lf9f8= &tokens[stackp->t_token];
				ddebmsg1("lf9f8=0x%x\n",lf9f8);
				for (d7=0; d7<3; d7++)
				{
					if (lf9f8->t_type[d7]==EV_REG)
					{
						if (stackp->t_att[d7].ar==result.e_att.ar)
							goto I148e;
					}
				}
			}
		}
		break;
I148e:
		addcost+=f8e22(stackp,lookah,cgenflg);
		ddebmsg1("addcost=0x%x\n",addcost);
		if (addcost<allowcost)
			break;
		if (origcp==0)
			assert("origcp!=startupcode");
		debugmsg("BROKE");
		goto cgreturn;
	case DEALLOCATE:
		debugmsg("DEALLOCATE");
		assign2(lf9f4,rulep);
		ddebmsg1("lf9f4=0x%x\n",lf9f4);
		ddebmsg1("rulep=0x%x\n",rulep);
		f831e(lf9f4,&lf9dc);
		if (lf9dc.t_token==-1)
/*
 * r_refcount--,r_tcount--
 */
			chgreftcount(lf9dc.t_att[0].ar,-1,1);
		else
		{
			lf9f8= &tokens[lf9dc.t_token];
			ddebmsg1("lf9f8=0x%x\n",lf9f8);
			for (d7=0; d7<3; d7++)
				if (lf9f8->t_type[d7]==EV_REG)
/*
 * r_refcount--,r_tcount--
 */
					chgreftcount(lf9dc.t_att[d7].ar,-1,1);
		}
		break;
	case REALLOCATE:
		debugmsg("REALLOCATE");
		for (a2=rstructs; a2<rstructs+NREGS; a2++)
		{
			if (a2->r_tcount!=0)
			{
				a2->r_refcount -= a2->r_tcount;
				ddebmsg2("0x%x->r_refcount=0x%x\n",a2,a2->r_refcount);
				a2->r_tcount=0;
				ddebmsg1("0x%x->r_tcount=0\n",a2);
			}
		}
		break;
	case ALLOCATE:
		debugmsg("ALLOCATE");
		if ((rulep[-1]&0x20)!=0)
		{
			assign2(lf9b8,rulep);
			ddebmsg1("lf9b8=0x%x\n",lf9b8);
			ddebmsg1("rulep=0x%x\n",rulep);
			assign2(lf9f4,rulep);
			ddebmsg1("lf9f4=0x%x\n",lf9f4);
			ddebmsg1("rulep=0x%x\n",rulep);
		}
		else
		{
			assign2(lf9b8,rulep);
			ddebmsg1("lf9b8=0x%x\n",lf9b8);
			ddebmsg1("rulep=0x%x\n",rulep);
			lf9f4=0;
			ddebmsg1("lf9f4=0x%x\n",lf9f4);
		}
		f831e(lf9f4,&lf9dc);
		if (rstrucidx==0)
		{
			do
			{
				lf9b4=0;
				npos=0;
				for (lf9ec=e8298[lf9b8]; (a2= *lf9ec)!=0; lf9ec++)
				{
					if (refcount(a2-rstructs)!=0)
						continue;
					ruleidxs[npos]=a2-rstructs;
					ddebmsg2("ruleidxs[%d]=0x%x\n",npos,a2-rstructs);
					npos++;
					if (tokcompare(&a2->r_contents,&lf9dc)==0)
						continue;
					lf9b4++;
				}
				if (npos==0)
				{
					if (tokpatlen>=stackheight)
					{
						if (!cgenflg)
						{
							addcost=0x8063;
							ddebmsg1("addcost=0x%x\n",addcost);
							if (origcp==0)
								assert("origcp!=startupcode");
							debugmsg("BROKE");
							goto cgreturn;
						}
						else
							faterr("No regs available");
					}
					addcost+=f8e22(stack,lookah,cgenflg);
					ddebmsg1("addcost=0x%x\n",addcost);
					if (addcost>=allowcost)
					{
						if (origcp==0)
							assert("origcp!=startupcode");
						debugmsg("BROKE");
						goto cgreturn;
					}
				}
			} while (npos==0);
			if (lf9b4==0)
			{
				lffd8=npos;
				ddebmsg1("lffd8=0x%x\n",lffd8);
				for (d7=0; d7<npos; d7++)
				{
					lff08[d7]=ruleidxs[d7];
					ddebmsg2("lff08[%d]=0x%x\n",d7,lff08[d7]);
				}
			}
			lf9cc=lf9dc;
			ddebmsg1("lf9cc=0x%x\n",lf9cc);
			lffd8=0;
			for (d7=0; d7<npos; d7++)
			{
				if (tokcompare(&rstructs[ruleidxs[d7]].r_contents,&lf9cc)==0)
					continue;
				lff08[lffd8]=ruleidxs[d7];
				ddebmsg2("lff08[%d]=0x%x\n",lffd8,lff08[lffd8]);
				lffd8++;
				for (d5=0; d5<lffd8-1; d5++)
				{
					if (e4984[lff08[d5]]==e4984[ruleidxs[d7]])
					{
						lffd8--;
						ddebmsg1("lffd8=0x%x\n",lffd8);
						break;
					}
				}
			}
			lf9bc= -1;
			for (d7=1; d7<3; d7++)
			{
				lf9c0[d7]=0;
				ddebmsg2("lf9c0[%d]=0x%x\n",d7,lf9c0[d7]);
			}
			if (lffd8==1)
			{
				lf9ac=lff08[0];
				ddebmsg1("lf9ac=0x%x\n",lf9ac);
			}
			else
			{
				s1268gtol(&lfa10);
				mincost=allowcost-addcost+1;
				ddebmsg1("mincost=0x%x\n",mincost);
				for (d5=0; d5<lffd8; d5++)
				{
/*
 * r_refcount++
 */
					chgreftcount(lff08[d5],1,0);
					lf9c0[0]=lff08[d5];
					ddebmsg1("lf9c0[0]=0x%x\n",lf9c0[0]);
					allocregs[nallreg]=lff08[d5];
					ddebmsg2("allocregs[%d]=0x%x\n",nallreg,allocregs[nallreg]);
					nallreg++;
					ddebmsg1("nallreg=0x%x\n",nallreg);
					if (lf9dc.t_token!=0)
					{
						cost=f6bc8(&lf9dc,&lf9bc,lookah,0,mincost);
						ddebmsg1("cost=0x%x\n",cost);
					}
					else
					{
						cost=0;
						ddebmsg1("cost=0x%x\n",cost);
						f7406(lff08[d5]);
					}
					if (cost<mincost)
					{
						cost+=codegen(rulep,lookah,0,mincost-cost,0);
						ddebmsg1("cost=0x%x\n",cost);
					}
					if (cost<mincost)
					{
						mincost=cost;
						ddebmsg1("mincost=0x%x\n",mincost);
						lf9ac=lff08[d5];
						ddebmsg1("lf9ac=0x%x\n",lf9ac);
					}
					s1268ltog(&lfa10);
				}
				if (mincost+addcost>allowcost)
				{
					addcost=0x8063;
					ddebmsg1("addcost=0x%x\n",addcost);
					if (origcp==0)
						assert("origcp!=startupcode");
					debugmsg("BROKE");
					goto cgreturn;
				}
			}
		}
		else
		{
			lf9ac=rstrucidx;
			ddebmsg1("lf9ac=0x%x\n",lf9ac);
			if (refcount(lf9ac)!=0)
			{
				addcost=0x8063;
				ddebmsg1("addcost=0x%x\n",addcost);
				if (origcp==0)
					assert("origcp!=startupcode");
				debugmsg("BROKE");
				goto cgreturn;
			}
			lf9bc= -1;
			ddebmsg1("lf9bc=0x%x\n",lf9bc);
		}
/*
 * r_refcount++
 */
		chgreftcount(lf9ac,1,0);
		lf9c0[0]=lf9ac;
		ddebmsg1("lf9c0[0]=0x%x\n",lf9c0[0]);
		if (lf9dc.t_token!=0)
		{
			addcost+=f6bc8(&lf9dc,&lf9bc,lookah,cgenflg,0x7fff);
			ddebmsg1("addcost=0x%x\n",addcost);
			if (addcost>=allowcost)
			{
				if (origcp==0)
					assert("origcp!=startupcode");
				debugmsg("BROKE");
				goto cgreturn;
			}
		}
		else
			f7406(lf9ac);
		allocregs[nallreg]=lf9ac;
		ddebmsg2("allocregs[%d]=0x%x\n",nallreg,lf9ac);
		nallreg++;
		ddebmsg1("nallreg=0x%x\n",nallreg);
		break;
	case LOUTPUT:
		debugmsg("LOUTPUT");
		assign2(codstridx,rulep);
		ddebmsg1("codstridx=0x%x\n",codstridx);
		ddebmsg1("rulep=0x%x\n",rulep);
		assign2(node,rulep);
		ddebmsg1("node=0x%x\n",node);
		ddebmsg1("rulep=0x%x\n",rulep);
		if (cgenflg)
		{
			prfstring(codestrings[codstridx]);
/*
 * print attribute of leaf of nodes[node]
 */
			prleafatt(node);
		}
		break;
	case ROUTPUT:
		debugmsg("ROUTPUT");
		d7=(rulep[-1]>>5)&0x7;
		do
		{
			ddebmsg1("d7=0x%x\n",d7);
			assign2(codstridx,rulep);
			ddebmsg1("codstridx=0x%x\n",codstridx);
			ddebmsg1("rulep=0x%x\n",rulep);
			if (cgenflg)
			{
				prfstring(codestrings[codstridx]);
				outnwline();
			}
		} while (d7--!=0);
		break;
	case MOVE:
		debugmsg("MOVE");
		assign2(lf9f4,rulep);
		ddebmsg1("lf9f4=0x%x\n",lf9f4);
		ddebmsg1("rulep=0x%x\n",rulep);
		f831e(lf9f4,&lf9dc);
		assign2(lf9f4,rulep);
		ddebmsg1("lf9f4=0x%x\n",lf9f4);
		ddebmsg1("rulep=0x%x\n",rulep);
		f831e(lf9f4,&lf9bc);
		addcost+=f6bc8(&lf9dc,&lf9bc,lookah,cgenflg,allowcost-addcost+1);
		ddebmsg1("addcost=0x%x\n",addcost);
		if (addcost<allowcost)
			break;
		if (origcp==0)
			assert("origcp!=startupcode");
		debugmsg("BROKE");
		goto cgreturn;
	case ERASE:
		debugmsg("ERASE");
		assign2(node,rulep);
		ddebmsg1("node=0x%x\n",node);
		ddebmsg1("rulep=0x%x\n",rulep);
		result=f2786(&nodes[node]);
		ddebmsg1("result.e_typ=0x%x\n",result.e_typ);
		ddebmsg1("result.e_att.ai=0x%x\n",result.e_att.ai);
		if (result.e_typ!=EV_REG)
			assert("result.e_typ==EV_REG");
		f7406(result.e_att.ar);
		break;
	case TOKREPLACE:
		debugmsg("TOKREPLACE");
		if (tokpatlen>stackheight)
			assert("stackheight>=tokpatlen");
		lf98c=(rulep[-1]>>5)&0x7;
		ddebmsg1("lf98c=0x%x\n",lf98c);
		for (d7=0; d7<lf98c; d7++)
		{
			assign2(lf9f4,rulep);
			ddebmsg1("lf9f4=0x%x\n",lf9f4);
			ddebmsg1("rulep=0x%x\n",rulep);
			f831e(lf9f4,&lf8ec[d7]);
/*
 * refcount(s) ++
 */
			chgrefcounts(&lf8ec[d7],1);
		}
		for (d7=0; d7<tokpatlen; d7++)
		{
			if (coerc==0)
			{
/*
 * refcount(s) --
 */
				chgrefcounts(&stack[stackheight-1],-1);
				stackheight--;
				ddebmsg1("stackheight=0x%x\n",stackheight);
			}
		}
		for (d7=0; d7<lf98c; d7++)
		{
			if (stackheight>=MAXFSTACK)
				assert("stackheight<MAXFSTACK");
			stack[stackheight]=lf8ec[d7];
			ddebmsg2("stack[%d]=lf8ec[%d]\n",stackheight,d7);
			stackheight++;
			ddebmsg1("stackheight=0x%x\n",stackheight);
		}
		for (d7=0; d7<nallreg; d7++)
/*
 * r_refcount--
 */
			chgreftcount(allocregs[d7],-1,0);
		break;
	case EMREPLACE:
/*
 * Replace (last part of) series of matched em instructions by a replacement
 * pattern of emrepplen bytes.
 */
		debugmsg("EMREPLACE");
		emrepplen=(rulep[-1]>>5)&0x7;
		ddebmsg1("emrepplen=0x%x\n",emrepplen);
		d5=matchp-emlines;	/* # matched em instructions	*/
		ddebmsg1("d5=0x%x\n",d5);
/*
 * If not enough room for replacement pattern, make room by moving all
 * em instructions towards the end of emlines[].
 */
		if (d5<emrepplen)
		{
/*
 * Test if replacement would lead to overflow.
 */
			if (emrepplen+nemlines-d5>=MAXEMLINES)
				assert("nemlines+emrepplen-j<MAXEMLINES");
/*
 * Move em instructions
 */
			for (d7=nemlines; d7>=0; d7--)
			{
				emlines[emrepplen+d7-d5]=emlines[d7];
				ddebmsg2("emlines[%d]=emlines[%d]\n",emrepplen+d7-d5,d7);
			}
/*
 * Adjust pointers
 */
			nemlines+=emrepplen-d5;
			ddebmsg1("nemlines=0x%x\n",nemlines);
			matchp+=emrepplen-d5;
			ddebmsg1("matchp=0x%x\n",matchp);
		}
/*
 * New pattern belongs to unmatched part.
 */
		matchp-=emrepplen;
		ddebmsg1("matchp=0x%x\n",matchp);
/*
 * Place new pattern.
 */
		for (d7=0; d7<emrepplen; d7++)
		{
			assign2(emreptok,rulep);
			ddebmsg1("emreptok=0x%x\n",emreptok);
			ddebmsg1("rulep=0x%x\n",rulep);
			assign2(node,rulep);
			ddebmsg1("node=0x%x\n",node);
			ddebmsg1("rulep=0x%x\n",rulep);
			matchp[d7].t_token=emreptok;
			ddebmsg2("matchp[%d].t_token=0x%x\n",d7,emreptok);
			result=f2786(&nodes[node]);
			ddebmsg1("result.e_typ=0x%x\n",result.e_typ);
			ddebmsg1("result.e_att.ai=0x%x\n",result.e_att.ai);
			switch(result.e_typ)
			{
			default:
				assert("FALSE");
			case 0:
				matchp[d7].t_att[0].ai=0;
				ddebmsg1("matchp[%d].t_att[0].ai=0\n",d7);
				matchp[d7].t_att[1].ai=0;
				ddebmsg1("matchp[%d].t_att[1].ai=0\n",d7);
				break;
			case EV_INT:
				matchp[d7].t_att[0].ai=1;
				ddebmsg1("matchp[%d].t_att[0].ai=1\n",d7);
				matchp[d7].t_att[1].as=longtos(result.e_att.ai);
				ddebmsg2("matchp[%d].t_att[1].as=0x%x\n",d7,matchp[d7].t_att[1].as);
				matchp[d7].t_att[2].ai=result.e_att.ai;
				ddebmsg2("matchp[%d].t_att[2].ai=0x%x\n",d7,result.e_att.ai);
				break;
			case EV_STR:
				matchp[d7].t_att[0].ai=2;
				ddebmsg1("matchp[%d].t_att[0].ai=2\n",d7);
				matchp[d7].t_att[1].as=result.e_att.as;
				ddebmsg2("matchp[%d].t_att[1].as=0x%x\n",d7,result.e_att.as);
				break;
			}
		}
		if (!cgenflg)
		{
			lookah+=emrepplen;
			ddebmsg1("lookah=0x%x\n",lookah);
		}
		break;
	case COST:
		debugmsg("COST");
		assign2(costnode1,rulep);
		ddebmsg1("costnode1=0x%x\n",costnode1);
		ddebmsg1("rulep=0x%x\n",rulep);
		assign2(costnode2,rulep);
		ddebmsg1("costnode2=0x%x\n",costnode2);
		ddebmsg1("rulep=0x%x\n",rulep);
		addcost+=costfunc(costnode1,costnode2);
		ddebmsg1("addcost=0x%x\n",addcost);
		if (addcost<allowcost)
			break;
		if (origcp==0)
			assert("origcp!=startupcode");
		debugmsg("BROKE");
		goto cgreturn;
	case END:
		if (cgenflg)
		{
			textsegm();
			pprocend();
		}
		break;
	case RETURN:
		debugmsg("RETURN");
		if (origcp==0)
			assert("origcp!=startupcode");
cgreturn:
		cglevel--;
		return(addcost);
	} /* end switch		*/
	} /* end for(;;)	*/
}
