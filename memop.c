#include "memop.h"

/**
 * NTOS must contain reference to value.
 * TOS contains new value.
 * This function makes a true copy of the value.
 */
void op_store(program *p)
{
	stack *s = &p->stack;
	if ( VALUE_IS_REF(stack_ntop(s)) ) {
		value_copy(value_dereference(stack_top(s)), value_dereference(stack_ntop(s)) );
		stack_pop(s, NULL);
		stack_pop(s, NULL);
	}
	else {
		/* Error */
		program_exit(p, PROGRAM_EXIT_EXPECT_REF);
	}
}

/**
 * NTOS must contain reference to value.
 * TOS contains new reference.
 */
void op_storef(program *p)
{
	stack *s = &p->stack;
	if ( VALUE_IS_REF(stack_ntop(s)) ) {
		/* Note the only difference from op_store(): we don't dereference source */
		value_copy(stack_top(s), value_dereference(stack_ntop(s)) );
		stack_pop(s, NULL);
		stack_pop(s, NULL);
	}
	else {
		/* Error */
		program_exit(p, PROGRAM_EXIT_EXPECT_REF);
	}
}

/**
 * Loads reference to local variable on stack.
 */
void op_ldloc(program *p)
{
	stack *s = &p->stack;
	s16 displ = bcode_fetch_s16( &p->bcode );
	stack_pushref(s, stack_get(s, s->index - p->fp - 1 - displ) );
}

/**
 * Loads reference to global variable on stack.
 */
void op_ldglob(program *p)
{
	stack *s = &p->stack;
	u16 displ = bcode_fetch_u16( &p->bcode );
	stack_pushref(s, stack_get(s, s->index - 1 - displ) );
}
