#include "../../headers.h"

/*
 * Free memory occupied by symbolic label list.
 */
freelabs()
{
	struct struct12b *a5;

	for (a5=labhead; labhead!=0; a5=labhead)
	{
		labhead=labhead->next;
		freemem(a5);
	}
}
