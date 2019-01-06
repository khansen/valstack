#ifndef DRAWOP_H
#define DRAWOP_H

#include "program.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void op_draw(program *);
void op_image(program *);
void op_bullet(program *);

#ifdef __cplusplus
}
#endif

#endif	/* !DRAWOP_H */
