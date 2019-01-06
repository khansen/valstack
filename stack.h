#ifndef STACK_H
#define STACK_H

#include "value.h"

#ifdef __cplusplus
extern "C" {
#endif

#define STACK_SEGMENT_SIZE 16

/* Structure that describes a stack segment. */
struct tag_stack_segment {
	value items[STACK_SEGMENT_SIZE];
	struct tag_stack_segment *prev;
	struct tag_stack_segment *next;
};

typedef struct tag_stack_segment stack_segment;

/* Structure that describes a multi-segment stack. */
struct tag_stack {
	stack_segment *seg;	/* Active segment */
	int index;		/* Index into segment */
};

typedef struct tag_stack stack;

/* Function prototypes */
void stack_init(stack *);
void stack_finalize(stack *);
value *stack_push(stack *, value *);
value *stack_pop(stack *, value *);
void stack_popn(stack *, int);
void stack_popall(stack *);
value *stack_top(stack *);
value *stack_ntop(stack *);
value *stack_get(stack *, int);
void stack_alloc(stack *, int);
void stack_dup(stack *);
void stack_swap(stack *);
void stack_pushint(stack *, int);
void stack_pushreal(stack *, double);
void stack_pushcstr(stack *, char *);
void stack_pushdstr(stack *, char *);
void stack_pushref(stack *, value *);
void stack_pushnull(stack *);
void stack_pushres(stack *, int, void *);
void stack_pushaddr(stack *, int);
void stack_derefcopy(stack *);
int stack_popint(stack *);
int stack_index(stack *);

#ifdef __cplusplus
}
#endif

#endif	/* !STACK_H */
