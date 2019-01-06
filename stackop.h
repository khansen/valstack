#ifndef STACKOP_H
#define STACKOP_H

#include "program.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void op_pushu8(program *);
void op_pushu16(program *);
void op_pushu32(program *);
void op_pushs8(program *);
void op_pushs16(program *);
void op_pushs32(program *);
void op_pushreal(program *);
void op_pushcstr(program *);
void op_pushnull(program *);
void op_pushfp(program *);
void op_popfp(program *);
void op_setfp(program *);
void op_alloc(program *);
void op_dup(program *);
void op_pop(program *);
void op_popn(program *);

#ifdef __cplusplus
}
#endif

#endif	/* !STACKOP_H */
