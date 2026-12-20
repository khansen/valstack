#include "stringop.h"
#include <time.h>
#include <string.h>

/**
 * TOS = cat(NTOS, TOS)
 */
void op_cat(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_cat(stack_ntop(s), stack_top(s), &result );
	stack_pop(s, NULL);
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * print(TOS), pop.
 */
void op_print(program *p)
{
	stack *s = &p->stack;
	value_print( stack_top(s), stdout );
	stack_pop(s, NULL);
}

/**
 *
 */
void op_replace(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_replace(stack_get(s, 2), stack_get(s, 1), stack_get(s, 0), &result);
	stack_popn(s, 3);
	stack_push(s, &result);
}

/**
 * TOS = length(TOS)
 */
void op_length(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_int(&result, value_length( stack_top(s) ) );
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = lower(TOS)
 */
void op_lower(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_lower(stack_top(s), &result);
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = upper(TOS)
 */
void op_upper(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_upper(stack_top(s), &result);
	stack_pop(s, NULL);
	stack_push(s, &result);
}

/**
 * TOS = instr(NTOS, TOS) (index of substring TOS in NTOS)
 */
void op_instr(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_instr(stack_ntop(s), stack_top(s), &result);
	stack_popn(s, 2);
	stack_push(s, &result);
}

/**
 * TOS = system time
 */
void op_systime(program *p)
{
	time_t seconds;
	time(&seconds);
	stack_pushdstr(&p->stack, strtok(ctime(&seconds), "\n") );
}

/**
 * TOS = format(NTOS, TOS)
 */
void op_format(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_format(stack_ntop(s), stack_top(s), &result);
	stack_popn(s, 2);
	stack_push(s, &result);
}

/**
 * TOS = substring(NNTOS, NTOS, TOS)
 */
void op_substring(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_substring(stack_get(s, 2), stack_get(s, 1), stack_get(s, 0), &result);
	stack_popn(s, 3);
	stack_push(s, &result);
}

/**
 * TOS = split(NTOS, TOS)
 */
void op_split(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_split(stack_ntop(s), stack_top(s), &result);
	stack_popn(s, 2);
	stack_push(s, &result);
}

/**
 * TOS = strip(TOS)
 */
void op_strip(program *p)
{
	value result = { .kind = vk_null };
	stack *s = &p->stack;
	value_strip(stack_top(s), &result);
	stack_pop(s, NULL);
	stack_push(s, &result);
}
