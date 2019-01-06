#ifndef SYMTAB_H
#define SYMTAB_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Possible kinds of symbol. */
enum tag_symbol_kind {
	sk_var,	/* Variable */
	sk_fun	/* Function */
};

typedef enum tag_symbol_kind symbol_kind;

/* Variable descriptor. */
struct tag_variable {
	int flags;
	int col;	/* SQL query column (meaningful only if FIELD_FLAG set) */
};

typedef struct tag_variable variable;

/* Possible bits for variable.flags. */
#define FIELD_FLAG	1
#define GLOBAL_FLAG	2
#define GROUP_FLAG	4
#define CONST_FLAG	8

struct tag_symtab;	/* Forward declaration */

/* Function descriptor. */
struct tag_function {
	int arg_count;	/* # of arguments */
	struct tag_symtab *symtab;	/* Symbol table */
	u32 address;	/* Offset into bytecode */
	int size;	/* In bytes */
	// TODO: SQL stuff
	// just lists of symtab entries?
	// - groups
	// - fields
	// - filters
	// - aliases (hashtab)
	// - sum/min/max/count etc.?
	// - sort
	// - distinct rows
	// - ???
};

typedef struct tag_function function;

/* Structure for symbol table entry. */
struct tag_symtab_entry {
	symbol_kind kind;
	char *id;
	int index;
	union {
		variable var;	/* kind == sk_var */
		function fun;	/* kind == sk_fun */
	};
	struct tag_symtab_entry *left;
	struct tag_symtab_entry *right;
	struct tag_symtab_entry *parent;
};

typedef struct tag_symtab_entry symtab_entry;

/* Structure for symbol table. */
struct tag_symtab {
	symtab_entry *root;
	int index;
};

typedef struct tag_symtab symtab;

/* Function prototypes */
void symtab_init(symtab *);
void symtab_finalize(symtab *);
symtab_entry *symtab_enter(symtab *, char *, symbol_kind);
symtab_entry *symtab_lookup(symtab *, char *);
int symtab_size(symtab *);
void symtab_list_var_flag(symtab *, int);

#ifdef __cplusplus
}
#endif

#endif	/* !SYMTAB_H */
