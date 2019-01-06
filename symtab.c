#include "symtab.h"
#include <stdlib.h>
#include <string.h>

/*---------------------------------------------------------------------------*/

#define SAFE_FREE(a) if (a) { free(a); a = NULL; }

/**
 * Gets the entry in the tree with minimum key.
 */
static symtab_entry *binary_min(symtab_entry *p)
{
	if (p == NULL) { return NULL; }
	while (p->left != NULL) {
		p = p->left;
	}
	return p;
}

/**
 * Gets the entry in the tree with maximum key.
 */
static symtab_entry *binary_max(symtab_entry *p)
{
	if (p == NULL) { return NULL; }
	while (p->right != NULL) {
		p = p->right;
	}
	return p;
}

/**
 * Gets the successor of an entry.
 */
static symtab_entry *binary_succ(symtab_entry *p)
{
	symtab_entry *e;
	if (p == NULL) { return NULL; }
	if (p->right != NULL) { return binary_min(p->right); }
	e = p->parent;
	while ((e != NULL) && (p == e->right)) {
		p = e;
		e = e->parent;
	}
	return e;
}

/**
 * Gets the predecessor of an entry.
 */
static symtab_entry *binary_pred(symtab_entry *p)
{
	symtab_entry *e;
	if (p == NULL) { return NULL; }
	if (p->left != NULL) { return binary_max(p->left); }
	e = p->parent;
	while ((e != NULL) && (p == e->left)) {
		p = e;
		e = e->parent;
	}
	return e;
}

/**
 * Inserts a new entry in a binary tree.
 * It's implemented recursively although that's a bad thing.
 * @param p The root of the tree
 * @param e A new entry to be inserted
 */
static void binary_insert(symtab_entry *p, symtab_entry *e) {
	int r = strcmp(p->id, e->id);
	if (r < 0) {
		/* Follow left branch */
		if (p->left == NULL) {
			p->left = e;    /* Entry inserted successfully */
			e->parent = p;
		}
		else {
			binary_insert(p->left, e);   /* Call recursively */
		}
	}
	else if (r > 0) {
		/* Follow right branch */
		if (p->right == NULL) {
			p->right = e;   /* Entry inserted successfully */
			e->parent = p;
		}
		else {
			binary_insert(p->right, e);  /* Call recursively */
		}
	}
	else {
		/* Symbol already present */
	}
}

/**
 * Searches for an entry in a binary tree.
 * @param p Root node
 * @param id Identifier (search key)
 */
static symtab_entry *binary_search(symtab_entry *p, const char *id) {
	int r;
	while ((p != NULL) && ((r = strcmp(p->id, id)) != 0)) {
		p = (r < 0) ? p->left : p->right;
	}
	return p;
}

/*---------------------------------------------------------------------------*/

/**
 *
 */
void symtab_init(symtab *s)
{
	s->root = NULL;
	s->index = 0;
}

/**
 * Finalizes a single symbol table entry.
 */
static void symtab_entry_finalize(symtab_entry *e)
{
	/* Kind-specific finalizing */
	switch (e->kind) {
		case sk_var:
		break;
		case sk_fun:
		symtab_finalize(e->fun.symtab);
		SAFE_FREE(e->fun.symtab);
		break;
	}
	SAFE_FREE(e->id);
	SAFE_FREE(e);
}

/**
 * Finalizes a symbol table entry recursively,
 * by first finalizing its children before finalizing itself.
 */
static void symtab_entry_finalize_recursive(symtab_entry *e)
{
	if (e == NULL) return;
	symtab_entry_finalize_recursive(e->left);
	symtab_entry_finalize_recursive(e->right);
	symtab_entry_finalize(e);
}

/**
 *
 */
void symtab_finalize(symtab *s)
{
	symtab_entry_finalize_recursive(s->root);
}

/**
 *
 */
symtab_entry *symtab_enter(symtab *s, char *id, symbol_kind kind)
{
	/* See if this id already exists */
	symtab_entry *e = symtab_lookup(s, id);
	if (e != NULL) {
		/* Return the previous definition of id */
		return e;
	}
	/* Allocate new entry */
	e = (symtab_entry *)malloc(sizeof(symtab_entry));
	if (e != NULL) {
		/* Set its fields */
		e->kind = kind;
		e->id = (char *)malloc(strlen(id)+1);
		if (e->id != NULL) {
			strcpy(e->id, id);
		}
		switch (e->kind) {
			case sk_var:
			e->var.flags = 0;
			break;
			case sk_fun:
			e->fun.symtab = (symtab *)malloc( sizeof(symtab) );
			symtab_init(e->fun.symtab);
			e->fun.arg_count = 0;
			break;
		}
		e->index = s->index++;
		e->left = NULL;
		e->right = NULL;
		e->parent = NULL;
		/* Put it into symbol table */
		if (s->root == NULL) {
			s->root = e;   /* This is the root element */
		}
		else {
			/* Insert entry in binary tree */
			binary_insert(s->root, e);
		}
	}
	/* Return the newly created symbol table entry */
	return e;
}

/**
 *
 */
symtab_entry *symtab_lookup(symtab *s, char *id)
{
	return binary_search(s->root, id);
}

/**
 *
 */
int symtab_size(symtab *s)
{
	return s->index;
}
