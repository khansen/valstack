#ifndef DBOP_H
#define DBOP_H

#include "program.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void op_begingroup(program *);
void op_endgroup(program *);
void op_beginrow(program *);
void op_endrow(program *);
void op_query(program *);

#ifdef __cplusplus
}
#endif

#endif	/* !DBOP_H */
