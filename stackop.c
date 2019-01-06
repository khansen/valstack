#include "stackop.h"

/**
 * Pushes unsigned byte onto a program's operand stack.
 * @param p Program
 */
void op_pushu8(program *p)
{
	stack_pushint(&p->stack, bcode_fetch_u8(&p->bcode) );
}

/**
 * Pushes unsigned short onto a program's operand stack.
 * @param p Program
 */
void op_pushu16(program *p)
{
	stack_pushint(&p->stack, bcode_fetch_u16(&p->bcode) );
}

/**
 * Pushes unsigned int onto a program's operand stack.
 * @param p Program
 */
void op_pushu32(program *p)
{
	stack_pushint(&p->stack, bcode_fetch_u32(&p->bcode) );
}

/**
 * Pushes signed byte onto a program's operand stack.
 * @param p Program
 */
void op_pushs8(program *p)
{
	stack_pushint(&p->stack, bcode_fetch_s8(&p->bcode) );
}

/**
 * Pushes signed short onto a program's operand stack.
 * @param p Program
 */
void op_pushs16(program *p)
{
	stack_pushint(&p->stack, bcode_fetch_s16(&p->bcode) );
}

/**
 * Pushes signed int onto a program's operand stack.
 * @param p Program
 */
void op_pushs32(program *p)
{
	stack_pushint(&p->stack, bcode_fetch_s32(&p->bcode) );
}

/**
 * Pushes real (double) onto a program's operand stack.
 * @param p Program
 */
void op_pushreal(program *p)
{
	stack_pushreal(&p->stack, bcode_fetch_double(&p->bcode) );
}

/**
 * Pushes string constant onto a program's operand stack.
 * @param p Program
 */
void op_pushcstr(program *p)
{
	stack_pushcstr(&p->stack, (char *)bcode_fetch_u32(&p->bcode) );
}

/**
 * Pushes null value on stack.
 */
void op_pushnull(program *p)
{
	stack_pushnull(&p->stack);
}

/**
 * Pushes current frame pointer on stack.
 */
void op_pushfp(program *p)
{
	stack_pushaddr(&p->stack, p->fp);
}

/**
 * Pops current frame pointer from stack.
 */
void op_popfp(program *p)
{
	stack *s = &p->stack;
	p->fp = stack_top(s)->addr;
	stack_pop(s, NULL);
}

/**
 * Sets frame pointer to stack pointer.
 */
void op_setfp(program *p)
{
	p->fp = p->stack.index;
}

/**
 * Allocates 8-bit quantity of storage on stack.
 */
void op_alloc(program *p)
{
	stack_alloc(&p->stack, bcode_fetch_u8(&p->bcode) );
}

/**
 * Duplicates top stack item.
 */
void op_dup(program *p)
{
	stack_dup(&p->stack);
}

/**
 * Pops single item from stack.
 */
void op_pop(program *p)
{
	stack_pop(&p->stack, NULL);
}

/**
 * Pops multiple items from stack.
 */
void op_popn(program *p)
{
	stack_popn(&p->stack, bcode_fetch_u8(&p->bcode) );
}
