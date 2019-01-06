#ifndef MATHOP_H
#define MATHOP_H

#include "program.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void op_abs(program *);
void op_ceil(program *);
void op_floor(program *);
void op_round(program *);
void op_sqrt(program *);
void op_add(program *);
void op_sub(program *);
void op_mul(program *);
void op_div(program *);
void op_mod(program *);
void op_pow(program *);
void op_rgb(program *);

#ifdef __cplusplus
}
#endif

#endif	/* !MATHOP_H */
