#include "dbop.h"
#include "flowop.h"

/*
void fetch_column_values(program *p)
{
}

void check_group_values(program *p)
{
}

*/

/**
 *
 */
void op_begingroup(program *p)
{
	(void)p;
	// increment group number
}

/**
 *
 */
void op_endgroup(program *p)
{
	(void)p;
	// update aggregate values for group-1
	// decrement group number
}

/**
 *
 */
void op_beginrow(program *p)
{
	(void)p;
	// increment count (???)
}

/**
 *
 */
void op_endrow(program *p)
{
	(void)p;
	// see if any group fields changed
	// if not, fetch next row and goto start of row code
	// if a group variable changed, find the highest in the hierarchy and step out
	// push # of groups to step on stack?
}

/**
 * TOS = query(TOS)
 */
void op_query(program *p)
{
	stack *s = &p->stack;
	value *op = value_dereference( stack_top(s) );
	if ( VALUE_IS_STR(op) ) {
		// dbExecSQL(op->str);
		// fetch all rows, store in 2-dimensional array
	}
	else {
		program_exit(p, PROGRAM_EXIT_EXPECT_STR);
	}
}
