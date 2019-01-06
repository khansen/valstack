#ifndef LOGICOP_H
#define LOGICOP_H

#include "program.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void op_cmp(program *);
void op_eq(program *);
void op_ne(program *);
void op_gt(program *);
void op_lt(program *);
void op_ge(program *);
void op_le(program *);
void op_null(program *);

#ifdef __cplusplus
}
#endif

#endif	/* !LOGICOP_H */
