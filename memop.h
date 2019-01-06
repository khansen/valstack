#ifndef MEMOP_H
#define MEMOP_H

#include "program.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void op_store(program *);
void op_storef(program *);
void op_ldloc(program *);
void op_ldglob(program *);

#ifdef __cplusplus
}
#endif

#endif	/* !MEMOP_H */
