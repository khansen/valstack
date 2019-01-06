#include "value.h"
#include "array.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

/*---------------------------------------------------------------------------*/

/**
 * Copies value.
 * @param src Source value
 * @param dest Destination value
 */
void value_copy(value *src, value *dest)
{
	/* Kill old value in dest, if any */
	value_finalize(dest);
	/* Copy new value */
	dest->kind = src->kind;
	switch (src->kind) {	/* See value.h for enumeration */
		case vk_null:	/* Null */
		break;

		case vk_real:	/* Real */
		dest->real = src->real;
		break;

		case vk_cstr:	/* String constant */
		dest->str = src->str;
		break;

		case vk_dstr:	/* Dynamic string */
		dest->str = (char *)malloc( strlen(src->str)+1 );
		strcpy(dest->str, src->str);
		break;

		case vk_array:	/* Array */
		array_copy(&src->array, &dest->array);
		break;

		case vk_ref:	/* Reference to value */
		dest->ref = src->ref;
		break;

		case vk_int:	/* Integer */
		dest->integer = src->integer;
		break;

		case vk_res:	/* Resource descriptor */
		dest->res = src->res;
		break;

		case vk_bool:	/* Boolean */
		dest->boolean = src->boolean;
		break;

		case vk_complex:	/* Complex number */
		dest->complex = src->complex;
		break;

		case vk_iter:	/* Iterator */
		array_copy(&src->iter.array, &dest->iter.array);
		dest->iter.el = src->iter.el;
		break;

		case vk_addr:	/* Address */
		dest->addr = src->addr;
		break;
	}
}

/**
 * Finalizes contents of value.
 * @param v Value whose contents to finalize
 */
void value_finalize(value *v)
{
	switch (v->kind) {
		case vk_dstr:
		free(v->str);
		break;

		case vk_array:
		array_finalize(&v->array);
		break;

		default:
		break;
	}
	v->kind = vk_null;
}

/**
 * Dereferences a value.
 * @param v Value, possibly of kind vk_ref (pointer to another value *)
 * @return Value which is a "basic" type (not a reference)
 */
value *value_dereference(value *v)
{
	while (VALUE_IS_REF(v)) v = v->ref;
	return v;
}

/**
 * Dereferences src and copies it to dest.
 * As opposed to value_copy(), which treats references as values,
 * this function actually copies the value which the reference points to.
 * @param src Source value
 * @param dest Destination value
 */
void value_derefcopy(value *src, value *dest)
{
	value_copy(value_dereference(src), dest);
}

/**
 * Gets real representation of value.
 * @param v Value to convert
 * @param d Destination
 * @return 0 if not OK, 1 if OK
 */
int value_toreal(value *v, double *d)
{
	if ( VALUE_IS_REAL(v) ) {
		*d = v->real;
		return 1;
	}
	else if ( VALUE_IS_INT(v) ) {
		*d = (double)v->integer;
		return 1;
	}
	else if ( VALUE_IS_STR(v) ) {
		*d = STR2REAL(v->str);
		return 1;
	}
	else if ( VALUE_IS_BOOL(v) ) {
		*d = (double)v->boolean;
	}
	/* Conversion failed */
	return 0;
}

/**
 * Returns real directly, no proper error detection.
 * @param v Value to convert
 * @return Double representation
 */
double value_toreal_ok(value *v)
{
	if ( VALUE_IS_REAL(v) ) {
		return v->real;
	}
	else if ( VALUE_IS_INT(v) ) {
		return (double)v->integer;
	}
	else if ( VALUE_IS_STR(v) ) {
		return STR2REAL(v->str);
	}
	else if ( VALUE_IS_BOOL(v) ) {
		return (double)v->boolean;
	}
	/* Conversion failed */
	return 0.0;
}

/**
 * Gets integer representation of value.
 * @param v Value
 * @param i Destination
 * @return 0 if not OK, 1 if OK
 */
int value_toint(value *v, int *i)
{
	if ( VALUE_IS_REAL(v) ) {
		*i = (int)floor(v->real);
		return 1;
	}
	else if ( VALUE_IS_INT(v) ) {
		*i = v->integer;
		return 1;
	}
	else if ( VALUE_IS_STR(v) ) {
		*i = STR2INT(v->str);
		return 1;
	}
	else if ( VALUE_IS_BOOL(v) ) {
		*i = v->boolean;
		return 1;
	}
	/* Conversion failed */
	return 0;
}

/**
 * Returns integer directly, no proper error detection.
 * @param v Value to convert
 * @return Integer representation
 */
int value_toint_ok(value *v)
{
	if ( VALUE_IS_REAL(v) ) {
		return (int)floor(v->real);
	}
	else if ( VALUE_IS_INT(v) ) {
		return v->integer;
	}
	else if ( VALUE_IS_STR(v) ) {
		return STR2INT(v->str);
	}
	else if ( VALUE_IS_BOOL(v) ) {
		return v->boolean;
	}
	/* Conversion failed */
	return 0.0;
}

/**
 * Gets string representation of given scalar.
 * @param v Value to convert
 * @param s Where to store string representation. Must be "large enough".
 */
void value_scalarstr(value *v, char *s)
{
	if ( VALUE_IS_REAL(v) ) {
		REAL2STR(v->real, s);
	}
	else if ( VALUE_IS_INT(v) ) {
		INT2STR(v->integer, s);
	}
	else if ( VALUE_IS_BOOL(v) ) {
		BOOL2STR(v->boolean, s);
	}
	else {
		strcpy(s, "0");
	}
}

/*---------------------------------------------------------------------------*/

/**
 * Performs arithmetic addition of two values. (dest = op1 + op2)
 * @param op1 First operand
 * @param op2 Second operand
 * @param dest Destination
 */
void value_add(value *op1, value *op2, value *dest)
{
	int ok1, ok2;
	double r1, r2;
	/* Dereference the operands */
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);
	/* Try to get real representation of operands. */
	// TODO: better type-checking here... (string, complex, vector, ...)
	ok1 = value_toreal(op1, &r1);
	ok2 = value_toreal(op2, &r2);
	if (ok1 && ok2) {
		value_real(dest, r1 + r2);
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Performs arithmetic subtraction of two values. (dest = op1 - op2)
 * @param op1 First operand
 * @param op2 Second operand
 * @param dest Destination
 */
void value_sub(value *op1, value *op2, value *dest)
{
	int ok1, ok2;
	double r1, r2;
	/* Dereference the operands */
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);
	/* Try to get real representation of operands. */
	ok1 = value_toreal(op1, &r1);
	ok2 = value_toreal(op2, &r2);
	if (ok1 && ok2) {
		value_real(dest, r1 - r2);
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Performs arithmetic multiplication of two values. (dest = op1 * op2)
 * @param op1 First operand
 * @param op2 Second operand
 * @param dest Destination
 */
void value_mul(value *op1, value *op2, value *dest)
{
	int ok1, ok2;
	double r1, r2;
	/* Dereference the operands */
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);
	/* Try to get real representation of operands. */
	ok1 = value_toreal(op1, &r1);
	ok2 = value_toreal(op2, &r2);
	if (ok1 && ok2) {
		value_real(dest, r1 * r2);
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Performs arithmetic division of two values. (dest = op1 / op2)
 * @param op1 First operand
 * @param op2 Second operand
 * @param dest Destination
 */
void value_div(value *op1, value *op2, value *dest)
{
	int ok1, ok2;
	double r1, r2;
	/* Dereference the operands */
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);
	/* Try to get real representation of operands. */
	ok1 = value_toreal(op1, &r1);
	ok2 = value_toreal(op2, &r2);
	if (ok1 && ok2) {
		value_real(dest, r1 / r2);
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Performs arithmetic modulo of two values. (dest = op1 % op2)
 * @param op1 First operand
 * @param op2 Second operand
 * @param dest Destination
 */
void value_mod(value *op1, value *op2, value *dest)
{
	int ok1, ok2;
	double r1, r2;
	/* Dereference the operands */
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);
	/* Try to get real representation of operands. */
	ok1 = value_toreal(op1, &r1);
	ok2 = value_toreal(op2, &r2);
	if (ok1 && ok2) {
		value_real(dest, fmod(r1, r2) );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Performs arithmetic pow of two values. (dest = pow(op1, op2) )
 * @param op1 First operand
 * @param op2 Second operand
 * @param dest Destination
 */
void value_pow(value *op1, value *op2, value *dest)
{
	int ok1, ok2;
	double r1, r2;
	/* Dereference the operands */
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);
	/* Try to get real representation of operands. */
	ok1 = value_toreal(op1, &r1);
	ok2 = value_toreal(op2, &r2);
	if (ok1 && ok2) {
		value_real(dest, pow(r1, r2) );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Performs abs() of value. (dest = abs(op) )
 * @param op Operand
 * @param dest Destination
 */
void value_abs(value *op, value *dest)
{
	int ok;
	double r;
	/* Dereference the operand */
	op = value_dereference(op);
	/* Try to get real representation of operand. */
	ok = value_toreal(op, &r);
	if (ok) {
		value_real(dest, abs(r) );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Performs ceil() of value. (dest = ceil(op) )
 * @param op Operand
 * @param dest Destination
 */
void value_ceil(value *op, value *dest)
{
	int ok;
	double r;
	/* Dereference the operand */
	op = value_dereference(op);
	/* Try to get real representation of operand. */
	ok = value_toreal(op, &r);
	if (ok) {
		value_real(dest, ceil(r) );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Performs floor() of value. (dest = floor(op) )
 * @param op Operand
 * @param dest Destination
 */
void value_floor(value *op, value *dest)
{
	int ok;
	double r;
	/* Dereference the operand */
	op = value_dereference(op);
	/* Try to get real representation of operand. */
	ok = value_toreal(op, &r);
	if (ok) {
		value_real(dest, floor(r) );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

#define round(r) floor((r) + 0.5)

/**
 * Performs round() of value. (dest = round(op) )
 * @param op Operand
 * @param dest Destination
 */
void value_round(value *op, value *dest)
{
	int ok;
	double r;
	/* Dereference the operand */
	op = value_dereference(op);
	/* Try to get real representation of operand. */
	ok = value_toreal(op, &r);
	if (ok) {
		value_real(dest, round(r) );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Performs sqrt() of value. (dest = sqrt(op) )
 * @param op Operand
 * @param dest Destination
 */
void value_sqrt(value *op, value *dest)
{
	int ok;
	double r;
	/* Dereference the operand */
	op = value_dereference(op);
	/* Try to get real representation of operand. */
	ok = value_toreal(op, &r);
	if (ok) {
		value_real(dest, sqrt(r) );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Creates 24-bit RGB value from op1 (R), op2 (G), op3 (B).
 */
void value_rgb(value *op1, value *op2, value *op3, value *dest)
{
	int ok1, ok2, ok3;
	int i1, i2, i3;
	/* Dereference the operands */
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);
	op3 = value_dereference(op3);
	/* Try to get real representation of operands. */
	ok1 = value_toint(op1, &i1);
	ok2 = value_toint(op2, &i2);
	ok3 = value_toint(op3, &i3);
	if (ok1 && ok2 && ok3) {
		value_int(dest, ((unsigned char)(i1) << 16) | ((unsigned char)(i2) << 8) | (unsigned char)(i3) );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/*---------------------------------------------------------------------------*/

/**
 * Gets the dimension of array op and stores result in dest.
 * If op is not an array the result is null.
 */
void value_dim(value *op, value *dest)
{
	op = value_dereference(op);
	if ( VALUE_IS_ARRAY(op) ) {
		value_int(dest, array_dim(&op->array) );
	}
	else {
		value_null(dest);
	}
}

/**
 * Gets the size of array op and stores result in dest.
 * If op is not an array the result is null.
 */
void value_size(value *op, value *dest)
{
	op = value_dereference(op);
	if ( VALUE_IS_ARRAY(op) ) {
		value_int(dest, array_size(&op->array) );
	}
	else {
		value_null(dest);
	}
}

/**
 * Indexes array op1 by op2 and stores reference to the result in dest.
 */
void value_index(value *op1, value *op2, value *dest)
{
	/* Dereference the operands */
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);

	if ( VALUE_IS_SCALAR(op2) || VALUE_IS_STR(op2) ) {
		/* Check if op1 is indeed an array. If not, make it one. */
		if ( !VALUE_IS_ARRAY(op1) ) {
			value_finalize(op1);
			value_array(op1);
		}
		if ( VALUE_IS_SCALAR(op2) ) {
			value_ref(dest, array_valuebyindex(&op1->array, value_toint_ok(op2), 1) );
		}
		else {
			value_ref(dest, array_valuebyname(&op1->array, op2->str) );
		}
	}
	else {
		value_null(dest);
	}
}

/**
 * Creates an array that represents a range of numbers.
 * @param op1 Start (or End, if op2 null)
 * @param op2 End (may be null)
 * @param op3 Step (may be null)
 * @param dest Where to store resulting array
 */
void value_range3(value *op1, value *op2, value *op3, value *dest)
{
	array_element *el;
	int i;
	double d;
	double start, end, step;
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);
	op3 = value_dereference(op3);
	if ( VALUE_IS_SCALAR(op1) ) {
		start = 0.0;
		end = value_toreal_ok(op1);
		step = (end < start) ? -1.0 : 1.0;
		if ( VALUE_IS_SCALAR(op2) ) {
			start = end;
			end = value_toreal_ok(op2);
			if ( VALUE_IS_SCALAR(op3) ) {
				step = value_toreal_ok(op3);
			}
			else {
				step = (end < start) ? -1.0 : 1.0;
			}
		}
		/* Check arguments */
		if ( end == start ) {
			value_null(dest);
		}
		if ( (end < start) && (step >= 0) ) {
			value_null(dest);
		}
		else if ( (end > start) && (step <= 0) ) {
			value_null(dest);
		}
		else {
			value_array(dest);
			/* Create the head */
			dest->array.first = array_element_create(0);
			value_real(&dest->array.first->value, start);
			/* Create the rest */
			el = dest->array.first;
			if (step < 0) {
				for (d=start+step, i=1; d>end; d+=step, i++) {
					el->next = array_element_create(i);
					el = el->next;
					value_real(&el->value, d);
				}
			}
			else {
				for (d=start+step, i=1; d<end; d+=step, i++) {
					el->next = array_element_create(i);
					el = el->next;
					value_real(&el->value, d);
				}
			}
		}
	}
	else {
		value_null(dest);
	}
}

/**
 * Gets next value of an iterator.
 * @param op The iterator
 * @param dest Where to store (reference to) next value
 */
void value_next(value *op, value *dest)
{
	op = value_dereference(op);
	if ( VALUE_IS_ITER(op) ) {
		if (op->iter.el != NULL) {
			value_ref(dest, &op->iter.el->value);
			op->iter.el = op->iter.el->next;
		}
		else {
			value_null(dest);
		}
	}
	else {
		value_null(dest);
	}
}

/*---------------------------------------------------------------------------*/

/**
 * Performs comparison of two values. (dest = op1 == op2)
 * @param op1 First operand
 * @param op2 Second operand
 * @param dest Destination
 */
void value_compare(value *op1, value *op2, value *dest)
{
	/* Dereference the operands */
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);
	/* Determine what to do depending on types of operands. */
	if ( VALUE_IS_SCALAR(op1) && VALUE_IS_SCALAR(op2) ) {
		/* Both operands are scalars; perform real comparison. */
		value_real(dest, value_toreal_ok(op1) - value_toreal_ok(op2) );
	}
	else if ( VALUE_IS_SCALAR(op1) && VALUE_IS_STR(op2) ) {
		/* One is scalar and other is string; perform real comparison. */
		value_real(dest, value_toreal_ok(op1) - STR2REAL(op2->str) );
	}
	else if ( VALUE_IS_STR(op1) && VALUE_IS_REAL(op2) ) {
		/* One is string and other is scalar; perform real comparison. */
		value_real(dest, STR2REAL(op1->str) - value_toreal_ok(op2) );
	}
	else if ( VALUE_IS_STR(op1) && VALUE_IS_STR(op2) ) {
		/* One is string and other is string; perform string comparison. */
		value_int(dest, strcmp(op1->str, op2->str) );
	}
	else if ( VALUE_IS_ARRAY(op1) && VALUE_IS_ARRAY(op2) ) {
		/* Perform complete array comparison. */
		array_compare(&op1->array, &op2->array, dest);
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Tests if value is equal to zero.
 */
void value_eq(value *op, value *dest)
{
	int ok;
	double r;
	/* Dereference the operand */
	op = value_dereference(op);
	/* Try to get real representation of operand. */
	ok = value_toreal(op, &r);
	if (ok) {
		value_bool(dest, (r == 0.0) ? 1 : 0 );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Tests if value is not equal to zero.
 */
void value_ne(value *op, value *dest)
{
	int ok;
	double r;
	/* Dereference the operand */
	op = value_dereference(op);
	/* Try to get real representation of operand. */
	ok = value_toreal(op, &r);
	if (ok) {
		value_bool(dest, (r != 0.0) ? 1 : 0 );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Tests if value is greater than zero.
 */
void value_gt(value *op, value *dest)
{
	int ok;
	double r;
	/* Dereference the operand */
	op = value_dereference(op);
	/* Try to get real representation of operand. */
	ok = value_toreal(op, &r);
	if (ok) {
		value_bool(dest, (r > 0.0) ? 1 : 0 );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Tests if value is less than zero.
 */
void value_lt(value *op, value *dest)
{
	int ok;
	double r;
	/* Dereference the operand */
	op = value_dereference(op);
	/* Try to get real representation of operand. */
	ok = value_toreal(op, &r);
	if (ok) {
		value_bool(dest, (r < 0.0) ? 1 : 0 );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Tests if value is greater than or equal to zero.
 */
void value_ge(value *op, value *dest)
{
	int ok;
	double r;
	/* Dereference the operand */
	op = value_dereference(op);
	/* Try to get real representation of operand. */
	ok = value_toreal(op, &r);
	if (ok) {
		value_bool(dest, (r >= 0.0) ? 1 : 0 );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Tests if value is less than or equal to zero.
 */
void value_le(value *op, value *dest)
{
	int ok;
	double r;
	/* Dereference the operand */
	op = value_dereference(op);
	/* Try to get real representation of operand. */
	ok = value_toreal(op, &r);
	if (ok) {
		value_bool(dest, (r <= 0.0) ? 1 : 0 );
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/*---------------------------------------------------------------------------*/

/**
 * Sets value to real.
 */
void value_real(value *v, double r)
{
	v->kind = vk_real;
	v->real = r;
}

/**
 * Sets value to null.
 */
void value_null(value *v)
{
	v->kind = vk_null;
}

/**
 * Sets value to string constant.
 */
void value_cstr(value *v, char *s)
{
	v->kind = vk_cstr;
	v->str = s;
}

/**
 * Sets value to dynamic string.
 */
void value_dstr(value *v, char *s)
{
	v->kind = vk_dstr;
	v->str = (char *)malloc( strlen(s)+1 );
	strcpy(v->str, s);
}

/**
 * Sets value to concatenation of two strings.
 */
void value_dstr2(value *v, char *s1, char *s2)
{
	v->kind = vk_dstr;
	v->str = (char *)malloc( strlen(s1)+strlen(s2)+1 );
	strcpy(v->str, s1);
	strcat(v->str, s2);
}

/**
 * Allocates n characters of storage for dynamic string.
 */
void value_dstrn(value *v, int n)
{
	v->kind = vk_dstr;
	v->str = (char *)malloc( n+1 );
	strcpy(v->str, "");
}

/**
 * Sets value to reference.
 */
void value_ref(value *v, value *ref)
{
	v->kind = vk_ref;
	v->ref = ref;
}

/**
 * Sets value to integer.
 */
void value_int(value *v, int i)
{
	v->kind = vk_int;
	v->integer = i;
}

/**
 * Sets value to resource.
 * Resource is something external, program-defined; pointer, index, etc.
 * @param v Value
 * @param kind Resource kind
 * @param data Resource data
 */
void value_res(value *v, int kind, void *data)
{
	v->kind = vk_res;
	v->res.kind = kind;
	v->res.data = data;
}

/**
 * Sets value to array.
 * @param v Value
 */
void value_array(value *v)
{
	v->kind = vk_array;
	array_init(&v->array);
}

/**
 * Sets value to boolean.
 * @param v Value
 * @param b Boolean
 */
void value_bool(value *v, int b)
{
	v->kind = vk_bool;
	v->boolean = b;
}

/**
 * Sets value to complex.
 * @param re Real part
 * @param im Imaginary part
 */
void value_complex(value *v, double re, double im)
{
	v->kind = vk_complex;
	v->complex.re = re;
	v->complex.im = im;
}

/**
 * Sets value to iterator.
 * @param v Value
 * @param a Array
 */
void value_iter(value *v, array *a)
{
	v->kind = vk_iter;
	array_copy(a, &v->iter.array);
	v->iter.el = v->iter.array.first;
}

/**
 * Sets value to address.
 * @param v Value
 * @param addr Address
 */
void value_addr(value *v, int addr)
{
	v->kind = vk_addr;
	v->addr = addr;
}

/*---------------------------------------------------------------------------*/

/**
 * Concatenates op1 and op2 and stores result in dest.
 */
void value_cat(value *op1, value *op2, value *dest)
{
	/* Temp. arrays to hold string representation of scalars */
	char str1[32], str2[32];
	/* Dereference the operands */
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);
	/* Determine what to do depending on types of operands. */
	if ( VALUE_IS_SCALAR(op1) && VALUE_IS_SCALAR(op2) ) {
		/* Both operands are scalars; perform string concatenation. */
		/* Even though it doesn't make that much sense... */
		value_scalarstr(op1, str1);
		value_scalarstr(op2, str2);
		value_dstr2(dest, str1, str2);
	}
	else if ( VALUE_IS_SCALAR(op1) && VALUE_IS_STR(op2) ) {
		/* One is scalar and other is string; perform string concatenation. */
		value_scalarstr(op1, str1);
		value_dstr2(dest, str1, op2->str);
	}
	else if ( VALUE_IS_STR(op1) && VALUE_IS_SCALAR(op2) ) {
		/* One is string and other is scalar; perform string concatenation. */
		value_scalarstr(op2, str2);
		value_dstr2(dest, op1->str, str2);
	}
	else if ( VALUE_IS_STR(op1) && VALUE_IS_STR(op2) ) {
		/* One is string and other is string; perform string concatenation. */
		value_dstr2(dest, op1->str, op2->str);
	}
	else if ( VALUE_IS_ARRAY(op1) ) {
		/* Concatenate to array. */
		array_cat(&op1->array, op2);
	}
	else {
		/* Result is undefined. */
		value_null(dest);
	}
}

/**
 * Gets length of string representation of value.
 */
int value_length(value *v)
{
	char numstr[32];
	v = value_dereference( v );
	/* Handle every value_kind */
	switch (v->kind) {
		case vk_null:	/* Null */
		return strlen("(null)");

		case vk_real:	/* Real */
		REAL2STR(v->real, numstr);
		return strlen(numstr);

		case vk_cstr:	/* String constant */
		case vk_dstr:	/* Dynamic string */
		return strlen(v->str);

		case vk_array:	/* Array */
		return array_strlen(&v->array);

		case vk_ref:	/* Reference to value */
		return strlen("(ref)");

		case vk_int:	/* Integer */
		sprintf(numstr, "%d", v->integer);
		return strlen(numstr);

		case vk_res:	/* Resource */
		return strlen("(res)");

		case vk_bool:	/* Boolean */
		return strlen(v->boolean == 0 ? "false" : "true" );

		case vk_complex:	/* Complex number */
		return 64;

		case vk_iter:
		return strlen("(iter)");

		case vk_addr:
		return strlen("(addr)");

		default:
		return strlen("ERROR");
	}
	return 0;
}

/**
 * Prints a value's string representation to file.
 */
void value_print(value *v, FILE *f)
{
	char *arraystr;
	char numstr[32];
	v = value_dereference( v );
	/* Handle ever value_kind */
	switch (v->kind) {
		case vk_null:	/* Null */
		fputs("(null)", f);
		break;

		case vk_real:	/* Real */
		REAL2STR(v->real, numstr);
		fputs(numstr, f);
		break;

		case vk_cstr:	/* String constant */
		case vk_dstr:	/* Dynamic string */
		fputs(v->str, f);
		break;

		case vk_array:	/* Array */
		arraystr = (char *)malloc( array_strlen(&v->array) );
		array_tostring(&v->array, arraystr);
		fputs(arraystr, f);
		free(arraystr);
		break;

		case vk_ref:	/* Reference to value (shouldn't happen since we derefence...) */
		fputs("(ref)", f);
		break;

		case vk_int:	/* Integer */
		sprintf(numstr, "%d", v->integer);
		fputs(numstr, f);
		break;

		case vk_res:	/* Resource */
		fputs("(res)", f);
		break;

		case vk_bool:	/* Boolean */
		fputs(v->boolean == 0 ? "false" : "true", f);
		break;

		case vk_complex:	/* Complex number */
		REAL2STR(v->complex.re, numstr);
		fputs(numstr, f);
		fputs(" + i*", f);
		REAL2STR(v->complex.im, numstr);
		fputs(numstr, f);
		break;

		case vk_iter:	/* Iterator */
		fputs("(iter)", f);
		break;

		case vk_addr:	/* Address */
		fputs("(addr)", f);
		break;

		default:
		fputs("ERROR", f);
		break;
	}
}

/**
 * Counts the number of occurences of substring sub in s.
 * (Helper function for strrep() )
 */
static int substr_count(char *s, char *sub)
{
	int count = 0;
	while ( (s = strstr(s, sub)) != NULL) {
		count++;
		s += strlen(sub);
	}
	return count;
}

/**
 * Replaces every occurence of op2 in op1 with op3.
 */
void value_replace(value *op1, value *op2, value *op3, value *dest)
{
	int n;
	int len;
	int count;
	char *p;
	char *q;
	/* Dereference the operands */
	op1 = value_dereference(op1);
	op2 = value_dereference(op2);
	op3 = value_dereference(op3);
	/* */
	if ( VALUE_IS_STR(op1) && VALUE_IS_STR(op2) && VALUE_IS_STR(op3) ) {
		/* Count number of occurences of string to replace in original string */
		count = substr_count(op1->str, op2->str);
		/* Calculate length of resulting string */
		len = strlen(op1->str) - strlen(op2->str)*count + strlen(op3->str)*count;
		/* Allocate storage for dest */
		value_dstrn(dest, len);
		/* Generate */
		p = op1->str;
		while ( (q = strstr(p, op2->str)) != NULL) {
			n = q - p;
			strncat(dest->str, p, n);
			strcat(dest->str, op3->str);
			p = q + strlen(op2->str);
		}
		strcat(dest->str, p);
	}
	else {
		value_null(dest);
	}
}

/**
 * Converts string to lowercase.
 */
void value_lower(value *op, value *dest)
{
	int i, c;
	op = value_dereference(op);
	if ( VALUE_IS_STR(op) ) {
		value_dstr(dest, op->str);
		c = strlen(dest->str);
		for (i=0; i<c; i++) {
			dest->str[i] = tolower(dest->str[i]);
		}
	}
	else {
		value_null(dest);
	}
}

/**
 * Converts string to uppercase.
 */
void value_upper(value *op, value *dest)
{
	int i, c;
	op = value_dereference(op);
	if ( VALUE_IS_STR(op) ) {
		value_dstr(dest, op->str);
		c = strlen(dest->str);
		for (i=0; i<c; i++) {
			dest->str[i] = toupper(dest->str[i]);
		}
	}
	else {
		value_null(dest);
	}
}

/**
 *
 */
void value_substring(value *op1, value *op2, value *op3, value *dest)
{
	int len;
	int i;
	int c;
	op1 = value_dereference(op1);	/* Source string */
	op2 = value_dereference(op2);	/* Index */
	op3 = value_dereference(op3);	/* Count */
	if ( VALUE_IS_STR(op1) && VALUE_IS_SCALAR(op2) && VALUE_IS_SCALAR(op3) ) {
		i = value_toint_ok(op2);
		len = strlen(op1->str);
		if ( (i < 0) || (i > len) ) {
			value_null(dest);
		}
		else {
			c = value_toint_ok(op3);
			if (c < 0) {
				c = len - i;
			}
			else if (c > (len - i)) {
				c = len - i;
			}
			value_dstrn(dest, c);
			strncpy(dest->str, &op1->str[i], c);
			dest->str[c] = '\0';
		}
	}
	else {
		value_null(dest);
	}
}

/**
 * Gets position of op2 in op1 (both must be strings).
 */
void value_instr(value *op1, value *op2, value *dest)
{
	char *p;
	op1 = value_dereference(op1);	/* Source string */
	op2 = value_dereference(op2);	/* Substring */
	if ( VALUE_IS_STR(op1) && VALUE_IS_STR(op2) ) {
		if ( (p = strstr(op1->str, op2->str)) != NULL) {
			value_int(dest, p - op1->str);
		}
		else {
			value_int(dest, -1);
		}
	}
	else {
		value_null(dest);
	}
}

/**
 * Formats op1 according to formatstring op2.
 */
void value_format(value *op1, value *op2, value *dest)
{
	/* Dereference the operands */
	op1 = value_dereference(op1);	/* Value to format */
	op2 = value_dereference(op2);	/* Format mask */
	/* Check types. */
	if ( VALUE_IS_STR(op2) ) {
		// TODO
	}
	else {
		value_null(dest);
	}
}

/**
 * Splits op1 according to separator op2.
 */
void value_split(value *op1, value *op2, value *dest)
{
	int i;
	int n;
	char *p;
	char *q;
	value *v;
	/* Dereference the operands */
	op1 = value_dereference(op1);	/* String to format */
	op2 = value_dereference(op2);	/* Separator string */
	/* Check types. */
	if ( VALUE_IS_STR(op1) && VALUE_IS_STR(op2) ) {
		value_array(dest);
		i = 0;
		p = op1->str;
		while ( (q = strstr(p, op2->str)) != NULL) {
			n = q - p;
			v = array_valuebyindex(&dest->array, i++, 1);
			value_dstrn(v, n);
			strncpy(v->str, p, n);
			v->str[n] = '\0';
			p = q + strlen(op2->str);
		}
		if (*p != '\0') {
			n = strlen(p);
			v = array_valuebyindex(&dest->array, i++, 1);
			value_dstrn(v, n);
			strncpy(v->str, p, n);
			v->str[n] = '\0';
		}
	}
	else {
		value_null(dest);
	}
}

/**
 * Splits op.
 */
void value_strip(value *op, value *dest)
{
	char *p;
	char *q;
	int len;
	op = value_dereference(op);
	if ( VALUE_IS_STR(op) ) {
		if (strlen(op->str) == 0) {
			value_cstr(dest, "");
		}
		else {
			p = op->str;
			while ( isspace(*p) ) p++;
			if ( *p == '\0') {
				value_cstr(dest, "");
			}
			else {
				q = &op->str[strlen(op->str)-1];	/* Point to last character */
				while ( isspace(*q) ) q--;
				len = q - p + 1;
				value_dstrn(dest, len);
				strncpy(dest->str, p, len);
				dest->str[len] = '\0';
			}
		}
	}
	else {
		value_null(dest);
	}
}
