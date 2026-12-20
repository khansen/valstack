#include "mathop.h"

/**
 * TOS = abs(TOS)
 */
void op_abs(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_abs(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = ceil(TOS)
 */
void op_ceil(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_ceil(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = floor(TOS)
 */
void op_floor(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_floor(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = round(TOS)
 */
void op_round(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_round(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = sqrt(TOS)
 */
void op_sqrt(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_sqrt(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = NTOS + TOS
 */
void op_add(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_add(stack_ntop(s), stack_top(s), &result );
	stack_pop(s, NULL);
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = NTOS - TOS
 */
void op_sub(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_sub(stack_ntop(s), stack_top(s), &result );
	stack_pop(s, NULL);
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = NTOS * TOS
 */
void op_mul(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_mul(stack_ntop(s), stack_top(s), &result );
	stack_pop(s, NULL);
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = NTOS / TOS
 */
void op_div(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_div(stack_ntop(s), stack_top(s), &result );
	stack_pop(s, NULL);
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = NTOS % TOS
 */
void op_mod(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_mod(stack_ntop(s), stack_top(s), &result );
	stack_pop(s, NULL);
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = pow(NTOS, TOS)
 */
void op_pow(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_pow(stack_ntop(s), stack_top(s), &result );
	stack_pop(s, NULL);
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 *
 */
void op_rgb(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_rgb(stack_get(s, 2), stack_get(s, 1), stack_get(s, 0), &result);
	stack_popn(s, 3);
	stack_push(s, &result);
}
