#ifndef DEBUGOP_H
#define DEBUGOP_H

#include "program.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void op_file(program *);
void op_line(program *);

#ifdef __cplusplus
}
#endif

#endif	/* !DEBUGOP_H */
