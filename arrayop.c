#include "arrayop.h"
#include "array.h"

/**
 * TOS = ref(NTOS[TOS])
 */
void op_index(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_index(stack_ntop(s), stack_top(s), &result);
	stack_popn(s, 2);
	stack_push(s, &result);
}

/**
 * TOS = dim(TOS)
 */
void op_dim(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_dim(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = size(TOS)
 */
void op_size(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_size(stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS is the number of elements.
 * Creates an array from the elements below.
 */
void op_toarray(program *p)
{
	int i;
	int n;
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	n = stack_popint(s);	/* Number of elements */
	value_array(&result);
	for (i=n-1; i>=0; i--) {
		value_copy( value_dereference(stack_top(s)), array_valuebyindex(&result.array, i, 1) );
		stack_pop(s, NULL);
	}
	stack_push(s, &result);
}

/**
 * Creates a range from values, represented as an array.
 */
void op_range(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_range3(stack_get(s, 2), stack_get(s, 1), stack_get(s, 0), &result );
	stack_popn(s, 3);
	stack_push(s, &result);
}

/**
 * TOS = iter(TOS)
 */
void op_iter(program *p)
{
	value *op;
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	op = value_dereference( stack_top(s) );
	if ( VALUE_IS_ARRAY(op) ) {
		value_iter(&result, &op->array);
	}
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = next(TOS)
 */
void op_next(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_next( stack_top(s), &result );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 *
 */
void op_append(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	// TODO
	stack_popn(s, 2);
	stack_push(s, &result);
}
