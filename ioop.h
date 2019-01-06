#ifndef IOOP_H
#define IOOP_H

#include "program.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void op_open(program *);
void op_close(program *);
void op_read(program *);
void op_write(program *);
void op_seek(program *);
void op_tell(program *);
void op_input(program *);

#ifdef __cplusplus
}
#endif

#endif	/* !IOOP_H */
