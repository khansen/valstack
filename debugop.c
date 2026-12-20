#include "debugop.h"

/**
 * Sets the file from which subsequent instructions were compiled from.
 */
void op_file(program *p)
{
	p->file = bcode_fetch_cstr(&p->bcode);
}

/**
 * Sets the line from which subsequent instructions were compiled from.
 */
void op_line(program *p)
{
	p->line = bcode_fetch_u32(&p->bcode);
}
