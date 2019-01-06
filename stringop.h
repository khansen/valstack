#ifndef STRINGOP_H
#define STRINGOP_H

#include "program.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void op_cat(program *);
void op_print(program *);
void op_replace(program *);
void op_length(program *);
void op_lower(program *);
void op_upper(program *);
void op_substring(program *);
void op_instr(program *);
void op_systime(program *);
void op_format(program *);
void op_split(program *);
void op_strip(program *);

#ifdef __cplusplus
}
#endif

#endif	/* !STRINGOP_H */
