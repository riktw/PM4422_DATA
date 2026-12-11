#include "../../headers.h"
#include "../../emcode.h"
#include <stdio.h>

f3b26()
{
	int d7,d6;
	struct tokatt *a5;

	while (emlines-matchp+nemlines<15)
	{
		if (nemlines>=MAXEMLINES)
			assert("nemlines<MAXEMLINES");
		if (e9c2c!=0)
		{
			emlines[nemlines].t_token=0;
			return;
		}
		a5= &emlines[nemlines];
		nemlines++;
		d7=newemopcode();

		switch(d7)
		{
		default:
				error("unknown instruction byte");
		case EM_PSEUDO:
		case EM_LABEL12:
		case EM_LABEL2:
		case 0xf2:
		case 0xf3:
		case 0xf4:
				e9c2c=1;
				e9c30=d7;
				nemlines--;
				a5->t_token=0;
				return;
		case EOF:
				e9c2c=1;
				e9c30=d7;
				eofflg=1;
				nemlines--;
				a5->t_token=0;
				return;
		case 1:
				a5->t_token=emopcode;
				break;
		} /* end switch	*/

		d6=e2214[(a5->t_token-1)]&0xf;	/* instr. type	*/
		if (d6==0)
		{
			a5->t_att[0].ai=0;
			a5->t_att[1].ai=0;
			continue;
		}
		d7=argtypmask[d6];	/* mask for allowed arg formats	*/
		d7=emgetchknum(d7);	/* get argument			*/


		switch(d6)
		{
		case 5:
/*
 * del,inl,lal,ldl,lil,lol,sdl,sil,stl,zrl: operation on local
 */
				if (d7!=0xf5)
					assert("t == sp_cstx");
/*
 * function parameters start at offset 8
 */
				if (e9c3c>=0)
					e9c3c+=8;
				a5->t_att[0].ai=1;
				a5->t_att[2].ai=e9c3c;
				a5->t_att[1].as=longtos(e9c3c);
				continue;
		case 6:
/*
 * fil,ine,lae,lde,loe,sde,ste,xxx,zre
 */
/*
 * Apparently, externals with numeric address are hol-variables.
 * The address gives the byte-offset of the variable in the hol-
 * structure.
 */
				if (d7!=0xf5)
					break;
				a5->t_att[0].ai=2;
				a5->t_att[1].ai=holtos(e9c3c);
				continue;
		case 12:
/*
 * beq,bge,bgt,ble,blt,bne,zeq,zge,zgt,zle,zlt,zne
 */
				d7=0xf1;
				break;
		case 2:
/*
 * ldc
 */
				if (d7!=0xf5)
					assert("t == sp_cstx");
				a5->t_att[0].ai=2;
				a5->t_att[1].as=f4ee4(d7);
				a5->t_att[2].ai=e9c3c;
				continue;
		} /* end switch	*/


		a5->t_att[1].as=f4ee4(d7);
		if (d7==0xff)
			a5->t_att[0].ai=0;
		else if (d7==0xf5)
		{
			a5->t_att[0].ai=1;
			a5->t_att[2].ai=e9c3c;
		}
		else
			a5->t_att[0].ai=2;
	}
}
