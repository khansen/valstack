#ifndef FLOWOP_H
#define FLOWOP_H

#include "program.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void op_jump(program *);
void op_gotrue(program *);
void op_gofalse(program *);
void op_call(program *);
void op_ret(program *);

#ifdef __cplusplus
}
#endif

#endif	/* !FLOWOP_H */
