#ifndef TOKEN_H
#define TOKEN_H

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

struct tag_token {
	int kind;
	union {
		int integer;
		double real;
	};
	char *text;
};

typedef struct tag_topen token;

/* Function prototypes */
void token_input(FILE *);
void token_next();

#ifdef __cplusplus
}
#endif

#endif	/* !TOKEN_H */
