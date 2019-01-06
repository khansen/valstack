#include "sql.h"
#include <stdlib.h>
#include <string.h>

#define SAFE_FREE(a) if (a) { free(a); a = NULL; }

/*---------------------------------------------------------------------------*/

/**
 * Creates a join.
 */
join *sql_join_create()
{
	join *j = (join *)malloc( sizeof(join) );
	j->kind = jk_inner;
	j->lhs.base = j->lhs.column = j->rhs.base = j->rhs.column = NULL;
	return j;
}

/**
 * Finalizes a join.
 */
void sql_join_finalize(join *j)
{
	SAFE_FREE(j->lhs.base);
	SAFE_FREE(j->lhs.column);
	SAFE_FREE(j->rhs.base);
	SAFE_FREE(j->rhs.column);
	SAFE_FREE(j);
}

/**
 * Sets the join kind.
 */
void sql_join_set_kind(join *j, join_kind k)
{
	j->kind = k;
}

/**
 * Sets a join's left-hand-side base table.
 */
void sql_join_set_lhs_base(join *j, char *b)
{
	SAFE_FREE(j->lhs.base);
	j->lhs.base = (char *)malloc( strlen(b)+1 );
	strcpy(j->lhs.base, b);
}

/**
 * Sets a join's left-hand-side column.
 */
void sql_join_set_lhs_column(join *j, char *c)
{
	SAFE_FREE(j->lhs.column);
	j->lhs.column = (char *)malloc( strlen(c)+1 );
	strcpy(j->lhs.column, c);
}

/**
 * Sets a join's right-hand-side base table.
 */
void sql_join_set_rhs_base(join *j, char *b)
{
	SAFE_FREE(j->rhs.base);
	j->rhs.base = (char *)malloc( strlen(b)+1 );
	strcpy(j->rhs.base, b);
}

/**
 * Sets a join's right-hand-side column.
 */
void sql_join_set_rhs_column(join *j, char *c)
{
	SAFE_FREE(j->rhs.column);
	j->rhs.column = (char *)malloc( strlen(c)+1 );
	strcpy(j->rhs.column, c);
}

/**
 *
 */
join_kind sql_join_kind(join *j)
{
	return j->kind;
}

/**
 *
 */
char *sql_join_lhs_base(join *j)
{
	return j->lhs.base;
}

/**
 *
 */
char *sql_join_lhs_column(join *j)
{
	return j->lhs.column;
}

/**
 *
 */
char *sql_join_rhs_base(join *j)
{
	return j->rhs.base;
}

/**
 *
 */
char *sql_join_rhs_column(join *j)
{
	return j->rhs.column;
}

