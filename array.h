#ifndef ARRAY_H
#define ARRAY_H

#include "value.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function prototypes */
void array_init(array *);
void array_copy(array *, array *);
void array_cat(array *, value *);
void array_finalize(array *);
value *array_valuebyname(array *, char *);
value *array_valuebyindex(array *, int, int);
int array_availableindex(array *);
int array_dim(array *);
int array_size(array *);
void array_compare(array *, array *, value *);
void array_tostring(array *, char *);
int array_strlen(array *);
array_element *array_element_create(int);

#ifdef __cplusplus
}
#endif

#endif	/* !ARRAY_H */
