#include "flowop.h"

/**
 * @param p Program
 */
void op_jump(program *p)
{
	bcode *b = &p->bcode;
	s16 displ = bcode_fetch_s16(b);
	bcode_inc_pc(b, displ);
}

/**
 * @param p Program
 */
void op_gotrue(program *p)
{
	stack *s = &p->stack;
	bcode *b = &p->bcode;
	value *v = stack_top(s);
	s16 displ = bcode_fetch_s16(b);
	if ( VALUE_IS_SCALAR(v) ) {
		if (value_toreal_ok(v) == 0.0) {
			/* False - don't go */
		}
		else {
			/* True - go */
			bcode_inc_pc(b, displ);
		}
	}
	else {
		/* Error */
		program_exit(p, PROGRAM_EXIT_EXPECT_SCALAR);
	}
	stack_pop(s, NULL);
}

/**
 * @param p Program
 */
void op_gofalse(program *p)
{
	stack *s = &p->stack;
	bcode *b = &p->bcode;
	value *v = stack_top(s);
	s16 displ = bcode_fetch_s16(b);
	if ( VALUE_IS_SCALAR(v) ) {
		if (value_toreal_ok(v) == 0.0) {
			/* False - go */
			bcode_inc_pc(b, displ);
		}
		else {
			/* True - don't go */
		}
	}
	else {
		/* Error */
		program_exit(p, PROGRAM_EXIT_EXPECT_SCALAR);
	}
	stack_pop(s, NULL);
}

/**
 * @param p Program
 */
void op_call(program *p)
{
	int addr;
	stack *s = &p->stack;
	bcode *b = &p->bcode;
	value *v = stack_top(s);	/* Function address, hopefully */
	if ( VALUE_IS_ADDR(v) ) {
		addr = v->addr;
		stack_pop(s, NULL);
		/* Save PC */
		stack_pushint(s, bcode_get_pc(b) );
		/* Set new PC */
		bcode_set_pc(b, addr);
	}
	else {
		/* Error, address expected */
		program_exit(p, PROGRAM_EXIT_EXPECT_ADDR);
	}
}

/**
 * @param p Program
 */
void op_ret(program *p)
{
	value pc;
	stack *s = &p->stack;
	bcode *b = &p->bcode;
	/* Restore PC */
	stack_pop(s, &pc);
	bcode_set_pc(b, pc.integer );
	/* See if it's time to quit */
	if (program_get_fp(p) == 0) {
		/* Left main. End program. */
		program_exit(p, PROGRAM_EXIT_OK);
	}
}
