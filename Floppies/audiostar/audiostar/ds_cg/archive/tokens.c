#include "struct.h"

struct token tokens[]=
{
	{	0,0,0,
		0,0,0,
		0},
	{	4,2,3,
		EV_REG,0,0,
		0},			/* "(reg)"	*/
	{	4,2,3,
		EV_REG,0,0,
		0},			/* "(reg)"	*/
	{	4,2,4,
		EV_REG,0,0,
		0},			/* "(reg)"	*/
	{	4,2,3,
		EV_REG,0,0,
		1},			/* "(reg)+"	*/
	{	4,2,3,
		EV_REG,0,0,
		1},			/* "(reg)+"	*/
	{	4,2,4,
		EV_REG,0,0,
		1},			/* "(reg)+"	*/
	{	4,2,3,
		EV_REG,0,0,
		2},			/* "-(reg)"	*/
	{	4,2,3,
		EV_REG,0,0,
		2},			/* "-(reg)"	*/
	{	4,2,4,
		EV_REG,0,0,
		2},			/* "-(reg)"	*/
	{	4,5,6,
		EV_REG,EV_INT,0,
		3},			/* "int(reg)"	*/
	{	4,5,4,
		EV_INT,0,0,
		4},			/* "int(a6)"	*/
	{	4,5,4,
		EV_INT,0,0,
		4},			/* "int(a6)"	*/
	{	4,5,6,
		EV_INT,0,0,
		4},			/* "int(a6)"	*/
	{	4,5,7,
		EV_REG,EV_REG,EV_INT,
		5},			/* "int(reg,reg.l)"	*/
	{	4,5,7,
		EV_REG,EV_REG,EV_INT,
		5},			/* "int(reg,reg.l)"	*/
	{	4,5,8,
		EV_REG,EV_REG,EV_INT,
		5},			/* "int(reg,reg.l)"	*/
	{	4,3,6,
		EV_STR,0,0,
		6},			/* "str"	*/
	{	4,3,6,
		EV_STR,0,0,
		6},			/* "str"	*/
	{	4,3,9,
		EV_STR,0,0,
		6},			/* "str"	*/
	{	4,3,4,
		EV_INT,0,0,
		7},			/* "#str"	*/
	{	4,3,4,
		EV_INT,0,0,
		7},			/* "#str"	*/
	{	4,3,4,
		EV_INT,0,0,
		7},			/* "#str"	*/
	{	4,0,0,
		EV_INT,0,0,
		-1},
	{	4,0,0,
		EV_STR,0,0,
		-1},
	{	4,0,0,
		EV_REG,EV_REG,EV_INT,
		-1},
	{	4,0,0,
		EV_REG,EV_INT,0,
		-1},
	{	4,0,0,
		EV_REG,EV_INT,0,
		-1}
};
