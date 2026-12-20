#include "logicop.h"

/**
 * TOS = compare(NTOS, TOS)
 */
void op_cmp(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_compare(stack_ntop(s), stack_top(s), &result );
	stack_pop(s, NULL);
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = (real(TOS) == 0)
 */
void op_eq(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_eq(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = (real(TOS) != 0)
 */
void op_ne(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_ne(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = (real(TOS) > 0)
 */
void op_gt(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_gt(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = (real(TOS) < 0)
 */
void op_lt(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_lt(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = (real(TOS) >= 0)
 */
void op_ge(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_ge(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = (real(TOS) <= 0)
 */
void op_le(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_le(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = null(TOS)
 */
void op_null(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	if ( VALUE_IS_NULL( value_dereference(stack_top(s)) ) ) {
		value_bool(&result, 1);
	}
	else {
		value_bool(&result, 0);
	}
	stack_pop(s, NULL);
	stack_push(s, &result);
}
