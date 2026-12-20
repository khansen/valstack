#ifndef VALUE_H
#define VALUE_H

#include "hashtab.h"
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The possible kinds of value. */
enum tag_value_kind {
	vk_null,	/* Not initialized */
	vk_real,	/* 64-bit double */
	vk_cstr,	/* String constant */
	vk_dstr,	/* Dynamic string */
	vk_array,	/* Array */
	vk_ref,		/* Pointer to value */
	vk_int,		/* 32-bit integer */
	vk_res,		/* Resource descriptor */
	vk_bool,	/* Boolean */
	vk_complex,	/* Complex (real,im) */
	vk_iter,	/* Iterator */
	vk_addr		/* Address */
//	vk_date		TODO?
};

typedef enum tag_value_kind value_kind;

struct tag_array_element;	/* Forward declaration */

/* Structure that describes a multidimensional, name-hashed array. */
struct tag_array {
	hashtab *name2value;	/* Name -> value in the linked list */
	struct tag_array_element *first;	/* First element in array (head of linked list) */
};

typedef struct tag_array array;

/* Structure that describes a resource. */
struct tag_resource {
	int kind;
	void *data;
};

typedef struct tag_resource resource;

/* Structure that describes a complex value. */
struct tag_complex {
	double re;	/* Real part */
	double im;	/* Imaginary part */
};

typedef struct tag_complex complex;

/* Structure that describes an iterator. */
struct tag_iterator {
	array array;
	struct tag_array_element *el;
};

typedef struct tag_iterator iterator;

/* Structure that describes a value. */
struct tag_value {
	value_kind kind;
	union {
		double real;	/* kind == vk_real */
		char *str;	/* kind == vk_cstr || kind == vk_dstr */
		array array;	/* kind == vk_array */
		struct tag_value *ref;	/* kind == vk_ref */
		int integer;	/* kind == vk_int */
		resource res;	/* kind == vk_res */
		int boolean;	/* kind == vk_bool */
		complex complex;	/* kind == vk_complex */
		iterator iter;	/* kind == vk_iter */
		int addr;	/* kind == vk_addr */
	};
};

typedef struct tag_value value;

/* Structure that describes an array element. */
struct tag_array_element {
	value value;	/* Value of this element */
	int index;	/* Index of this element */
	struct tag_array_element *next;	/* Next element in array */
	char *name;	/* Optional key owned by the array's hash table */
};

typedef struct tag_array_element array_element;

/* Macros to test value kind. */
#define VALUE_IS_NULL(v) ((v)->kind == vk_null)
#define VALUE_IS_REAL(v) ((v)->kind == vk_real)
#define VALUE_IS_CSTR(v) ((v)->kind == vk_cstr)
#define VALUE_IS_DSTR(v) ((v)->kind == vk_dstr)
#define VALUE_IS_ARRAY(v) ((v)->kind == vk_array)
#define VALUE_IS_REF(v) ((v)->kind == vk_ref)
#define VALUE_IS_STR(v) ( VALUE_IS_CSTR(v) || VALUE_IS_DSTR(v) )
#define VALUE_IS_REAL_OR_STR(v) ( VALUE_IS_REAL(v) || VALUE_IS_STR(v) )
#define VALUE_IS_INT(v) ((v)->kind == vk_int)
#define VALUE_IS_SCALAR(v) ( VALUE_IS_REAL(v) || VALUE_IS_INT(v) || VALUE_IS_BOOL(v) )
#define VALUE_IS_RES(v) ((v)->kind == vk_res)
#define VALUE_IS_BOOL(v) ((v)->kind == vk_bool)
#define VALUE_IS_COMPLEX(v) ((v)->kind == vk_complex)
#define VALUE_IS_ITER(v) ((v)->kind == vk_iter)
#define VALUE_IS_ADDR(v) ((v)->kind == vk_addr)

/* Function prototypes */
void value_finalize(value *);
void value_copy(value *, value *);
value *value_dereference(value *);
void value_derefcopy(value *, value *);
int value_toreal(value *, double *);
int value_toint(value *, int *);
double value_toreal_ok(value *);
int value_toint_ok(value *);
#define VALUE_SCALAR_BUFSIZE 32
void value_scalarstr(value *, char [VALUE_SCALAR_BUFSIZE]);
/* Array */
void value_dim(value *, value *);
void value_size(value *, value *);
void value_index(value *, value *, value *);
void value_range3(value *, value *, value *, value *);
void value_next(value *, value *);
/* Math */
void value_abs(value *, value *);
void value_ceil(value *, value *);
void value_floor(value *, value *);
void value_round(value *, value *);
void value_sqrt(value *, value *);
void value_add(value *, value *, value *);
void value_sub(value *, value *, value *);
void value_mul(value *, value *, value *);
void value_div(value *, value *, value *);
void value_mod(value *, value *, value *);
void value_pow(value *, value *, value *);
void value_rgb(value *, value *, value *, value *);
/* String */
void value_cat(value *, value *, value *);
void value_print(value *, FILE *);
void value_replace(value *, value *, value *, value *);
int value_length(value *);
void value_lower(value *, value *);
void value_upper(value *, value *);
void value_substring(value *, value *, value *, value *);
void value_instr(value *, value *, value *);
void value_format(value *, value *, value *);
void value_split(value *, value *, value *);
void value_strip(value *, value *);
/* Logic */
void value_compare(value *, value *, value *);
void value_eq(value *, value *);
void value_ne(value *, value *);
void value_gt(value *, value *);
void value_lt(value *, value *);
void value_ge(value *, value *);
void value_le(value *, value *);
/* Value initializers */
void value_real(value *, double);
void value_cstr(value *, char *);
void value_dstr(value *, char *);
void value_dstr2(value *, char *, char *);
void value_dstrn(value *, int);
void value_ref(value *, value *);
void value_null(value *);
void value_int(value *, int);
void value_res(value *, int, void *);
void value_array(value *);
void value_bool(value *, int);
void value_complex(value *, double, double);
void value_iter(value *, array *);
void value_addr(value *, int);

#define REAL2STR(r, s) snprintf(s, VALUE_SCALAR_BUFSIZE, "%.16g", r)
#define INT2STR(i, s) snprintf(s, VALUE_SCALAR_BUFSIZE, "%d", i)
#define BOOL2STR(b, s) strcpy(s, b == 0 ? "false" : "true")

#define STR2REAL(s) atof(s)
#define STR2INT(s) (int)strtol(s, NULL, 0)

#ifdef __cplusplus
}
#endif

#endif	/* !VALUE_H */
