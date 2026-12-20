#ifndef BCODE_H
#define BCODE_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Initial size of code segment in bytes */
#define INITIAL_BCODE_SIZE 4096

/* Bytecode descriptor. */
struct tag_bcode {
	u32 pc;
	u32 size;
	u8 *bytes;
};

typedef struct tag_bcode bcode;

/* The possible kinds of bytecode opcodes. */
enum tag_bcode_opcode {
	/* Math operations */
	bo_add,
	bo_sub,
	bo_mul,
	bo_div,
	bo_mod,
	bo_pow,
	bo_abs,
	bo_ceil,
	bo_floor,
	bo_round,
	bo_sqrt,
	bo_rgb,
	/* Logic operations */
	bo_cmp,
	bo_eq,
	bo_ne,
	bo_gt,
	bo_lt,
	bo_ge,
	bo_le,
	bo_null,
	/* String operations */
	bo_cat,
	bo_print,
	bo_replace,
	bo_length,
	bo_lower,
	bo_upper,
	bo_substring,
	bo_instr,
	bo_systime,
	bo_format,
	bo_split,
	bo_strip,
	/* Array operations */
	bo_dim,
	bo_size,
	bo_index,
	bo_toarray,
	bo_range,
	bo_iter,
	bo_next,
	/* Memory */
	bo_store,
	bo_storef,
	bo_ldloc,
	bo_ldglob,
	/* Stack operations */
	bo_pushu8,
	bo_pushu16,
	bo_pushu32,
	bo_pushs8,
	bo_pushs16,
	bo_pushs32,
	bo_pushreal,
	bo_pushcstr,
	bo_pushnull,
	bo_pushfp,
	bo_popfp,
	bo_setfp,
	bo_alloc,
	bo_dup,
	bo_pop,
	bo_popn,
	/* Control flow */
	bo_jump,
	bo_gotrue,
	bo_gofalse,
	bo_call,
	bo_ret,
	/* Database */
	bo_begingroup,
	bo_endgroup,
	bo_beginrow,
	bo_endrow,
	bo_query,
	/* Drawing operations */
	bo_draw,
	bo_image,
	bo_bullet,
	/* Debug operations */
	bo_file,
	bo_line,
	/* No operation */
	bo_noop
};

typedef enum tag_bcode_opcode bcode_opcode;

/* Function prototypes */

void bcode_init(bcode *);
void bcode_finalize(bcode *);
u32 bcode_get_pc(bcode *);
void bcode_set_pc(bcode *, u32);
void bcode_inc_pc(bcode *, s32);
/* Code emitters */
void bcode_emit_i8(bcode *, u8);
void bcode_emit_i16(bcode *, u16);
void bcode_emit_i32(bcode *, u32);
void bcode_emit_i64(bcode *, u64);
void bcode_emit_float(bcode *, float);
void bcode_emit_double(bcode *, double);
/* bo_pushcstr and bo_file borrow the string for the lifetime of its use. */
void bcode_emit_cstr(bcode *, char *);
/* Code fetchers */
s8 bcode_fetch_s8(bcode *);
s16 bcode_fetch_s16(bcode *);
s32 bcode_fetch_s32(bcode *);
s64 bcode_fetch_s64(bcode *);
u8 bcode_fetch_u8(bcode *);
u16 bcode_fetch_u16(bcode *);
u32 bcode_fetch_u32(bcode *);
u64 bcode_fetch_u64(bcode *);
float bcode_fetch_float(bcode *);
double bcode_fetch_double(bcode *);
char *bcode_fetch_cstr(bcode *);
/* Code unfetchers */
void bcode_unfetch_i8(bcode *);
void bcode_unfetch_i16(bcode *);
void bcode_unfetch_i32(bcode *);
void bcode_unfetch_i64(bcode *);
void bcode_unfetch_float(bcode *);
void bcode_unfetch_double(bcode *);
void bcode_unfetch_cstr(bcode *);
void bcode_rewind(bcode *, s32);

#ifdef __cplusplus
}
#endif

#endif	/* !BCODE_H */
