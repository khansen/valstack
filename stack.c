#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * Initializes a stack.
 * @param s Stack to initialize
 */
void stack_init(stack *s)
{
	s->index = 0;
	/* Create initial segment */
	s->seg = (stack_segment *)malloc( sizeof(stack_segment) );
	s->seg->prev = NULL;
	s->seg->next = NULL;
}

/**
 * Finalizes a stack.
 * @param s Stack to finalize
 */
void stack_finalize(stack *s)
{
	stack_segment *t;
	stack_segment *u;
	/* Pop any items still on the stack */
	stack_popall(s);
	/* Delete stack segments */
	for (t = s->seg; t != NULL; t = u) {
		u = t->next;
		free(t);
	}
}

/**
 * Pops and discards all remaining items on stack.
 */
void stack_popall(stack *s)
{
	while (s->index != 0) stack_pop(s, NULL);
}

/**
 * Pushes contents of value v onto stack s.
 * NB! v is finalized afterwards, so it can't be used after this call.
 * Use the return value if necessary.
 * @param s Stack to push value onto
 * @param v Value to push
 * @return Value on stack
 */
value *stack_push(stack *s, value *v)
{
	/* Copy value to stack */
	value *dest = &s->seg->items[s->index % STACK_SEGMENT_SIZE];
	value_null(dest);
	value_copy(v, dest);
	/* Finalize value that was pushed */
	value_finalize(v);
	/* Increment stack pointer */
	s->index++;
	if ((s->index % STACK_SEGMENT_SIZE) == 0) {
		/* Next segment */
		if (s->seg->next == NULL) {
			s->seg->next = (stack_segment *)malloc( sizeof(stack_segment) );
			s->seg->next->prev = s->seg;
			s->seg->next->next = NULL;
		}
		s->seg = s->seg->next;
	}
	return dest;
}

/**
 * Pops contents of top of stack into value v.
 * @param s Stack to pop value off of
 * @param v Value to pop into
 */
value *stack_pop(stack *s, value *v)
{
	value *src;
	if (v != NULL) value_null(v);
	/* Decrement stack pointer */
	s->index--;
	if ( ((s->index + STACK_SEGMENT_SIZE) % STACK_SEGMENT_SIZE) == STACK_SEGMENT_SIZE - 1) {
		/* Previous segment */
		if (s->seg->prev == NULL) {
			/* Underflow! */
			s->index = 0;
			return NULL;
		}
		else {
			s->seg = s->seg->prev;
		}
	}
	/* Get the popped item */
	src = &s->seg->items[s->index % STACK_SEGMENT_SIZE];
	if (v != NULL) {
		/* Copy value from stack */
		value_copy(src, v);
	}
	/* Free value on stack */
	value_finalize(src);
	return v;
}

/**
 * Pops and discards multiple stack items.
 */
void stack_popn(stack *s, int n)
{
	int i;
	for (i=0; i<n; i++) {
		stack_pop(s, NULL);
	}
}

/**
 * Gets value at top of stack.
 */
value *stack_top(stack *s)
{
	return stack_get(s, 0);
}

/**
 * Gets value at nearly top of stack; that is, the item below top of stack.
 */
value *stack_ntop(stack *s)
{
	return stack_get(s, 1);
}

/**
 * Gets value at an index relative to top of stack.
 */
value *stack_get(stack *s, int offset)
{
	int i;
	stack_segment *seg = s->seg;
	int index = s->index;
	if (offset < 0) return NULL;
	for (i=0; i<offset+1; i++) {
		index--;
		if ( ((index + STACK_SEGMENT_SIZE) % STACK_SEGMENT_SIZE) == STACK_SEGMENT_SIZE-1) {
			seg = seg->prev;
			if (seg == NULL) {
				return NULL;
			}
		}
	}
	return &seg->items[index % STACK_SEGMENT_SIZE];
}

/**
 * Duplicates item at top of stack.
 */
void stack_dup(stack *s)
{
	stack_pushnull(s);	/* Dummy value */
	value_copy(stack_ntop(s), stack_top(s) );
}

/**
 *
 */
void stack_swap(stack *s)
{
	value v1 = { .kind = vk_null };
	value v2 = { .kind = vk_null };
	stack_pop(s, &v1);
	stack_pop(s, &v2);
	stack_push(s, &v1);
	stack_push(s, &v2);
}

/**
 *
 */
void stack_alloc(stack *s, int n)
{
	value v = { .kind = vk_null };
	int i;
	for (i=0; i<n; i++) {
		value_null(&v);
		stack_push(s, &v);
	}
}

/**
 *
 */
void stack_pushint(stack *s, int i)
{
	value v = { .kind = vk_null };
	value_int(&v, i);
	stack_push(s, &v);
}

/**
 *
 */
void stack_pushreal(stack *s, double r)
{
	value v = { .kind = vk_null };
	value_real(&v, r);
	stack_push(s, &v);
}

/**
 *
 */
void stack_pushcstr(stack *s, char *str)
{
	value v = { .kind = vk_null };
	value_cstr(&v, str);
	stack_push(s, &v);

}

/**
 *
 */
void stack_pushdstr(stack *s, char *str)
{
	value v = { .kind = vk_null };
	value_dstr(&v, str);
	stack_push(s, &v);

}

/**
 *
 */
void stack_pushnull(stack *s)
{
	value v = { .kind = vk_null };
	value_null(&v);
	stack_push(s, &v);
}

/**
 *
 */
void stack_pushref(stack *s, value *ref)
{
	value v = { .kind = vk_null };
	value_ref(&v, ref);
	stack_push(s, &v);
}

/**
 *
 */
void stack_pushres(stack *s, int res, void *data)
{
	value v = { .kind = vk_null };
	value_res(&v, res, data);
	stack_push(s, &v);
}

/**
 *
 */
void stack_pushaddr(stack *s, int addr)
{
	value v = { .kind = vk_null };
	value_addr(&v, addr);
	stack_push(s, &v);
}

/**
 * TOS = copy(dereference(TOS))
 */
void stack_derefcopy(stack *s)
{
	value *v = stack_top(s);
	if ( VALUE_IS_REF(v) ) {
		value_derefcopy( v, v );
	}
}

/**
 *
 */
int stack_index(stack *s)
{
	return s->index;
}

/**
 *
 */
int stack_popint(stack *s)
{
	int i;
	i = stack_top(s)->integer;
	stack_pop(s, NULL);
	return i;
}
