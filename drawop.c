#include "drawop.h"

/**
 *
 */
void op_draw(program *p)
{
	value *op1;
	value *op2;
	value *op3;
	value *op4;
	stack *s = &p->stack;
	/* Get dereferenced operands */
	op1 = value_dereference( stack_get(s, 3) );	/* Color */
	op2 = value_dereference( stack_get(s, 2) );	/* Value */
	op3 = value_dereference( stack_get(s, 1) );	/* Command */
	op4 = value_dereference( stack_get(s, 0) );	/* Description */
	// TODO: add draw command...
	/* Remove arguments */
	stack_popn(s, 4);
	/* Push result */
	// What was it again...?
}

/**
 *
 */
void op_image(program *p)
{
	value *op1;
	value *op2;
	stack *s = &p->stack;
	/* Get dereferenced operands */
	op1 = value_dereference( stack_ntop(s) );	/* Width */
	op2 = value_dereference( stack_top(s) );	/* Height */
	// TODO: get images...
	/* Remove arguments */
	stack_popn(s, 2);
	/* Push result (array of images) */
	// TODO
}

/**
 *
 */
void op_bullet(program *p)
{
	value *op1;
	value *op2;
	stack *s = &p->stack;
	/* Get dereferenced operands */
	op1 = value_dereference( stack_ntop(s) );	/* Width */
	op2 = value_dereference( stack_top(s) );	/* Height */
	// TODO: produce bullet/filename...
	/* Remove arguments */
	stack_popn(s, 2);
	/* Push result (filename) */
	stack_pushdstr(s, "bullet.png");
}
