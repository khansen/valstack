#ifndef PROGRAM_H
#define PROGRAM_H

#include "stack.h"
#include "bcode.h"
#include "symtab.h"
#include <setjmp.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Exit codes. */
#define PROGRAM_EXIT_OK			0	/* Graceful exit */
#define PROGRAM_EXIT_BAD_OP		1	/* Invalid instruction */
#define PROGRAM_EXIT_NULL_ACCESS	2	/* Attempt to read/modify null value */
#define PROGRAM_EXIT_EXPECT_INT 	3	/* Integer expected */
#define PROGRAM_EXIT_BAD_ARGC		4	/* Invalid number of arguments to function */
#define PROGRAM_EXIT_EXPECT_ADDR	5	/* Address expected */
#define PROGRAM_EXIT_EXPECT_REAL	6	/* Real expected */
#define PROGRAM_EXIT_EXPECT_REF		7	/* Reference expected */
#define PROGRAM_EXIT_EXPECT_STR		8	/* String expected */
#define PROGRAM_EXIT_EXPECT_SCALAR	9	/* Scalar expected */

/* Program descriptor. */
struct tag_program {
	stack stack;	/* Operand stack */
	bcode bcode;	/* Function bytecodes */
	symtab funtab;	/* Function table */
	u32 fp;		/* Frame pointer */
	jmp_buf env;	/* Go here on error/exit */
	char *file;	/* File currently being executed */
	int line;	/* Line in file */
};

typedef struct tag_program program;

/* Function prototypes */
int program_exec(program *);
void program_init(program *);
void program_finalize(program *);
u32 program_get_fp(program *);
void program_set_fp(program *, u32);
void program_exit(program *, int);

#ifdef __cplusplus
}
#endif

#endif	/* !PROGRAM_H */
