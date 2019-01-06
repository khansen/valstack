#ifndef SQL_H
#define SQL_H

#ifdef __cplusplus
extern "C" {
#endif

/* Possible filter kinds. */
enum tag_filter_kind {
	fk_text	/* Raw text which will be variable-substituted runtime */
};

/* Filter descriptor. */
struct tag_filter {
	struct tag_filter *next;
};

typedef struct tag_filter filter;

/* Possible join kinds. */
enum tag_join_kind {
	jk_inner,
	jk_left_outer,
	jk_right_outer
};

typedef enum tag_join_kind join_kind;

/* Join term descriptor. */
struct tag_join_term {
	char *base;	/* base table */
	char *column;	/* table.field */
};

typedef struct tag_join_term join_term;

/* Join descriptor. */
struct tag_join {
	join_kind kind;
	join_term lhs;
	join_term rhs;
	struct tag_join *next;
};

typedef struct tag_join join;

/* Sort descriptor. */
// ...

/* Query context descriptor. */
struct tag_querycontext {
	filter *filters;
	join *links;
};

typedef struct tag_querycontext querycontext;

/* Function prototypes */

join *sql_join_create();
void sql_join_finalize(join *);
void sql_join_set_kind(join *, join_kind);
void sql_join_set_lhs_base(join *, char *);
void sql_join_set_lhs_column(join *, char *);
void sql_join_set_rhs_base(join *, char *);
void sql_join_set_rhs_column(join *, char *);
join_kind sql_join_kind(join *);
char *sql_join_lhs_base(join *);
char *sql_join_lhs_column(join *);
char *sql_join_rhs_base(join *);
char *sql_join_rhs_column(join *);

#ifdef __cplusplus
}
#endif

#endif	/* !SQL_H */
