#include "array.h"
#include <stdlib.h>
#include <string.h>

/**
 * Copies one array element to another, dynamically.
 * @param src Source array element
 * @param dest Destination array element
 */
static void array_element_copy(array_element *src, array_element *dest)
{
	dest->index = src->index;
	value_copy(&src->value, &dest->value);
}

/**
 * Initializes an array.
 * @param a Array to initialize
 */
void array_init(array *a)
{
//	a->name2index = hashtab_create(8, HASHTAB_STRKEYHSH, HASHTAB_STRKEYCMP, HASHTAB_KEYFREE, NULL);
	a->name2index = NULL;	/* Created on demand */
	a->first = NULL;
}

/**
 * Copies one array to another, dynamically.
 * @param src Source array
 * @param dest Destination array
 */
void array_copy(array *src, array *dest)
{
	array_element *el;
	array_element *new_el;
	array_init(dest);
	if (src->first != NULL) {
		/* Copy first element. */
		dest->first = (array_element *)malloc( sizeof(array_element) );
		array_element_copy(src->first, dest->first);
		/* Copy rest of elements. */
		new_el = dest->first;
		for (el = src->first->next; el != NULL; el = el->next) {
			new_el->next = (array_element *)malloc( sizeof(array_element) );
			array_element_copy(el, new_el->next);
			new_el = new_el->next;
		}
		new_el->next = NULL;
	}
	/* TODO: Copy hash table */
}

/**
 * Finalizes an array.
 * @param a Array to finalize
 */
void array_finalize(array *a)
{
	array_element *el;
	array_element *n;
	if (a->name2index != NULL) {
		hashtab_finalize(a->name2index);
	}
	for (el = a->first; el != NULL; el = n) {
		n = el->next;
		value_finalize(&el->value);
		free(el);
	}
}

/**
 * Attempts to lookup an element by name in an array.
 * If it's found, the current value is returned.
 * It it's not found, a value of kind vkNull will be
 * created for it at the next available index in the
 * array, and a mapping from name to index established.
 * @param a Array to lookup
 * @param s Name
 * @return Value
 */
value *array_valuebyname(array *a, char *s)
{
	char *b;
	/* Try to look it up */
	int index = (int)hashtab_get(a->name2index, (void *)s);
	if (index == 0) {
		/* Not found. Get a free index. */
		index = array_availableindex(a) + 1;
		/* Add mapping. */
		b = (char *)malloc( strlen(s)+1 );
		strcpy(b, s);
		if (a->name2index == NULL) {
			a->name2index = hashtab_create(8, HASHTAB_STRKEYHSH, HASHTAB_STRKEYCMP, HASHTAB_KEYFREE, NULL);
		}
		hashtab_put(a->name2index, (void *)b, (void *)index);
	}
	/* Get the value by index. */
	return array_valuebyindex(a, index - 1, 1);
}

/**
 * Allocates an array element with index i and sets it to a null value.
 * @param i Index of element
 * @return Newly created element
 */
array_element *array_element_create(int i)
{
	array_element *el;
	el = (array_element *)malloc( sizeof(array_element) );
	el->index = i;
	el->value.kind = vk_null;
	el->next = NULL;
	return el;
}

/**
 * Gets array element value by index.
 * If no element exists at the given index, one is created and
 * its value kind is set to vkNull.
 * @param a Array
 * @param i Index
 * @param create Determines what is done when value not found. 1=create, 0=return NULL
 * @return Value (may be NULL)
 */
value *array_valuebyindex(array *a, int i, int create)
{
	array_element *el;
	array_element *t;
	for (el = a->first; (el != NULL) && (el->index != i); el = el->next) ;
	if (el == NULL) {
		if (create) {
			/* Element with index i not in array. Create it. */
			el = array_element_create(i);
			/* Put new element at head of list. */
			//el->next = a->first;
			//a->first = el;
			/* Insert element at correct place. */
			if (a->first == NULL) {
				/* Start the list. */
				a->first = el;
				el->next = NULL;
			}
			else if (a->first->index > el->index) {
				/* Make new head of list. */
				el->next = a->first;
				a->first = el;
			}
			else {
				for (t = a->first; ; t = t->next) {
					if (t->next == NULL) {
						/* Add as new tail. */
						t->next = el;
						el->next = NULL;
						break;
					}
					else if (t->next->index > el->index) {
						/* Squeeze between. */
						el->next = t->next;
						t->next = el;
						break;
					}
				}
			}
		}
		else {
			return NULL;
		}
	}
	return &el->value;
}

/**
 * Gets the first available index (index where no element exists) in the array.
 * @param a Array
 * @return First available index in array
 */
int array_availableindex(array *a)
{
	int i;
	int index;
	array_element *el;
	/* Brute-force style. */
	i = 0;
	do {
		index = i++;
		for (el = a->first; el != NULL; el = el->next) {
			if (el->index == index) {
				/* Sorry, this index is taken. */
				index = -1;
				break;
			}
		}

	} while( index == -1) ;
	return index;
}

/**
 * Gets the dimension of an array, which is the highest index plus one.
 * @param a Array whose dimension to get
 * @return Dimension of array
 */
int array_dim(array *a)
{
	array_element *el;
	int max_index = -1;
	for (el = a->first; el != NULL; el = el->next) {
		if (el->index > max_index) {
			max_index = el->index;
		}
	}
	return max_index + 1;
}

/**
 * Gets the size of an array, which is the number of (possibly non-contiguous) elements in it.
 * @param a Array whose size to get
 * @return Size of array
 */
int array_size(array *a)
{
	array_element *el;
	int count;
	for (count = 0, el = a->first; el != NULL; count++, el = el->next) ;
	return count;
}

/**
 * Compares two arrays.
 * @param a1 An array
 * @param a2 Another array
 * @param result Where to store result of comparison
 * @return 0 if a1 is semantically equal to a2. < 0 if a1 is "less than" a2. > 0 if a1 is "greater" than a2.
 */
void array_compare(array *a1, array *a2, value *result)
{
	array_element *el;
	value *v1;
	value *v2;
	int dim1, dim2, size1, size2;
	/* First, test if dimension and size match. */
	dim1 = array_dim(a1);
	dim2 = array_dim(a2);
	if (dim1 != dim2) {
		value_int(result, dim1 - dim2);
		return;
	}
	size1 = array_size(a1);
	size2 = array_size(a2);
	if (size1 != size2) {
		value_int(result, size1 - size2);
		return;
	}
	/* Test if elements equal. */
	for (el = a1->first; el != NULL; el = el->next) {
		v2 = array_valuebyindex(a2, el->index, 0);
		if (v2 == NULL) {
			/* Sorry, indices don't match. */
			value_int(result, -1);
			return;
		}
		/* Compare values. */
		v1 = &el->value;
		value_compare(v1, v2, result);
		if ( VALUE_IS_NULL(result) || (value_toreal_ok(result) != 0) ) {
			return;
		}
	}
	/* Equal. */
	value_int(result, 0);
}

/**
 * Concatenates v as a single element to a.
 * @param a Array
 * @param v Value
 */
void array_cat(array *a, value *v)
{
	value *dest;
	int index = array_availableindex(a);
	dest = array_valuebyindex(a, index, 1);
	value_copy(dest, v);
}

/**
 * Gets string representation of array.
 * @param a Array
 * @param s Storage which is large enough to hold result (allocate with array_strlen() )
 */
void array_tostring(array *a, char *s)
{
	value *v;
	char *arraystr;
	char numstr[32];
	array_element *el;
	strcpy(s, "[");
	// TODO: should be ordered according to index!!!
	for (el = a->first; el != NULL; el = el->next) {
		if (strlen(s) > 1) {
			strcat(s, ", ");
		}
		v = &el->value;
		/* Handle every possible value_kind (see value.h) */
		switch (v->kind) {
			case vk_null:	/* Null */
			strcat(s, "(null)");
			break;

			case vk_real:	/* Real */
			REAL2STR(v->real, numstr);
			strcat(s, numstr);
			break;

			case vk_cstr:	/* String constant */
			case vk_dstr:	/* Dynamic string */
			strcat(s, v->str);
			break;

			case vk_array:	/* Array */
			arraystr = (char *)malloc( array_strlen(&v->array) );
			array_tostring(&v->array, arraystr);
			strcat(s, arraystr);
			free(arraystr);
			break;

			case vk_ref:	/* Reference to value */
			strcat(s, "(ref)");
			break;

			case vk_int:	/* Integer */
			sprintf(numstr, "%d", v->integer);
			strcat(s, numstr);
			break;

			case vk_res:	/* Resource descriptor */
			strcat(s, "(res)");
			break;

			case vk_bool:	/* Boolean */
			strcat(s, v->boolean == 0 ? "false" : "true" );
			break;

			case vk_complex:	/* Complex number */
			REAL2STR(v->complex.re, numstr);
			strcat(s, numstr);
			strcat(s, " + i*");
			REAL2STR(v->complex.im, numstr);
			strcat(s, numstr);
			break;

			case vk_iter:	/* Iterator */
			strcat(s, "(iter)");
			break;

			default:
			strcat(s, "ERROR");
		}
	}
	strcat(s, "]");
}

/**
 * Gets number of bytes of storage required to hold string representation
 * of an array.
 * @param a Array
 * @return Number of characters in string representation
 */
int array_strlen(array *a)
{
	array_element *el;
	int len = 0;
	for (el = a->first; el != NULL; el = el->next) {
		len += value_length(&el->value) + 2;	/* Extra two for ,  */
	}
	return len + 2;	/* Extra two for surrounding [] */
}
