#ifndef ARRAYOP_H
#define ARRAYOP_H

#include "program.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void op_index(program *);
void op_dim(program *);
void op_size(program *);
void op_toarray(program *);
void op_range(program *);
void op_iter(program *p);
void op_next(program *);
void op_append(program *);
void op_reverse(program *);
void op_sort(program *);
void op_remove(program *);
void op_insert(program *);
void op_filter(program *);
void op_map(program *);
void op_reduce(program *);

#ifdef __cplusplus
}
#endif

#endif	/* !ARRAYOP_H */
