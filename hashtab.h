#ifndef HASHTAB_H
#define HASHTAB_H

/** Linked list of entries in hash table slot */
struct tag_hashtab_slot
{
	void *key;
	void *data;
	struct tag_hashtab_slot *next;
};

typedef struct tag_hashtab_slot hashtab_slot;

/** Signature for procedure that hashes a key to a slot */
typedef int (*keyhashproc)(void *);

/** Signature for procedure that compares two keys */
typedef int (*keycompareproc)(void *, void *);

/** Signature for procedure that destroys key */
typedef void (*keydestructor)(void *);

/** Signature for procedure that destroys value */
typedef void (*valuedestructor)(void *);

/** Hash table */
struct tag_hashtab
{
	hashtab_slot **slots;
	int size;
	keyhashproc keyhsh;
	keycompareproc keycmp;
	keydestructor keydstr;
	valuedestructor valdstr;
};

typedef struct tag_hashtab hashtab;

/** Function prototypes */
hashtab *hashtab_create(int, keyhashproc, keycompareproc, keydestructor, valuedestructor);
void hashtab_put(hashtab *, void *, void *);
void *hashtab_get(hashtab *, void *);
void *hashtab_remove(hashtab *, void *);
void hashtab_finalize(hashtab *);

extern int HASHTAB_STRKEYHSH(void *);
extern int HASHTAB_STRKEYCMP(void *, void *);
extern void HASHTAB_KEYFREE(void *);

#endif	/* !HASHTAB_H */
