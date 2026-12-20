#include "bcode.h"
#include <stdlib.h>
#include <string.h>

/**
 * Initializes bytecode.
 */
void bcode_init(bcode *b)
{
	b->pc = 0;
	b->size = INITIAL_BCODE_SIZE;
	/* Allocate initial space */
	b->bytes = (u8 *)malloc(b->size);
}

/**
 * Finalizes bytecode.
 */
void bcode_finalize(bcode *b)
{
	free(b->bytes);
}

/**
 * Gets the PC.
 */
u32 bcode_get_pc(bcode *b)
{
	return b->pc;
}

/**
 * Sets the PC.
 */
void bcode_set_pc(bcode *b, u32 new_pc)
{
	b->pc = new_pc;
}

/**
 * Increments the PC by signed amount.
 */
void bcode_inc_pc(bcode *b, s32 displ)
{
	b->pc = (u32)((s32)b->pc + displ);
}

/*-------------------------------- Code emitters ----------------------------*/

/* Operands follow single-byte opcodes, so they may be unaligned. */
static void emit(bcode *b, const void *src, u32 n)
{
	if ( (b->size - b->pc) < n) {
		/* Expand storage */
		b->size += INITIAL_BCODE_SIZE;
		b->bytes = (u8 *)realloc(b->bytes, b->size);
	}
	memcpy(b->bytes + b->pc, src, n);
	b->pc += n;
}

/**
 * Emits a byte and increments PC accordingly.
 * @param b Bytecode
 * @param value Byte
 */
void bcode_emit_i8(bcode *b, u8 value)
{
	emit(b, &value, sizeof(value));
}

/**
 * Emits a short and increments PC accordingly.
 * @param b Bytecode
 * @param value Short
 */
void bcode_emit_i16(bcode *b, u16 value)
{
	emit(b, &value, sizeof(value));
}

/**
 * Emits an int and increments PC accordingly.
 * @param b Bytecode
 * @param value Int
 */
void bcode_emit_i32(bcode *b, u32 value)
{
	emit(b, &value, sizeof(value));
}

/**
 * Emits a long int and increments PC accordingly.
 * @param b Bytecode
 * @param value Long int
 */
void bcode_emit_i64(bcode *b, u64 value)
{
	emit(b, &value, sizeof(value));
}

/**
 * Emits a float and increments PC accordingly.
 * @param b Bytecode
 * @param value Float
 */
void bcode_emit_float(bcode *b, float value)
{
	emit(b, &value, sizeof(value));
}

/**
 * Emits a double and increments PC accordingly.
 * @param b Bytecode
 * @param value Double
 */
void bcode_emit_double(bcode *b, double value)
{
	emit(b, &value, sizeof(value));
}

void bcode_emit_cstr(bcode *b, char *value)
{
	emit(b, &value, sizeof(value));
}

/*--------------------------------- Code fetchers ---------------------------*/

static void fetch(bcode *b, void *dest, u32 n)
{
	memcpy(dest, b->bytes + b->pc, n);
	b->pc += n;
}

/**
 * Fetches a signed byte and increments PC accordingly.
 * @param b Bytecode
 * @return signed byte
 */
s8 bcode_fetch_s8(bcode *b)
{
	s8 value;
	fetch(b, &value, sizeof(value));
	return value;
}

/**
 * Fetches a signed short and increments PC accordingly.
 * @param b Bytecode
 * @return signed short
 */
s16 bcode_fetch_s16(bcode *b)
{
	s16 value;
	fetch(b, &value, sizeof(value));
	return value;
}

/**
 * Fetches a signed int and increments PC accordingly.
 * @param b Bytecode
 * @return signed int
 */
s32 bcode_fetch_s32(bcode *b)
{
	s32 value;
	fetch(b, &value, sizeof(value));
	return value;
}

/**
 * Fetches a signed long int and increments PC accordingly.
 * @param b Bytecode
 * @return signed long int
 */
s64 bcode_fetch_s64(bcode *b)
{
	s64 value;
	fetch(b, &value, sizeof(value));
	return value;
}

/**
 * Fetches an unsigned byte and increments PC accordingly.
 * @param b Bytecode
 * @return unsigned byte
 */
u8 bcode_fetch_u8(bcode *b)
{
	u8 value;
	fetch(b, &value, sizeof(value));
	return value;
}

/**
 * Fetches an unsigned short and increments PC accordingly.
 * @param b Bytecode
 * @return unsigned short
 */
u16 bcode_fetch_u16(bcode *b)
{
	u16 value;
	fetch(b, &value, sizeof(value));
	return value;
}

/**
 * Fetches an unsigned int and increments PC accordingly.
 * @param b Bytecode
 * @return unsigned int
 */
u32 bcode_fetch_u32(bcode *b)
{
	u32 value;
	fetch(b, &value, sizeof(value));
	return value;
}

/**
 * Fetches an unsigned long int and increments PC accordingly.
 * @param b Bytecode
 * @return unsigned long int
 */
u64 bcode_fetch_u64(bcode *b)
{
	u64 value;
	fetch(b, &value, sizeof(value));
	return value;
}

/**
 * Fetches a float and increments PC accordingly.
 * @param b Bytecode
 * @return float
 */
float bcode_fetch_float(bcode *b)
{
	float value;
	fetch(b, &value, sizeof(value));
	return value;
}

/**
 * Fetches a double and increments PC accordingly.
 * @param b Bytecode
 * @return double
 */
double bcode_fetch_double(bcode *b)
{
	double value;
	fetch(b, &value, sizeof(value));
	return value;
}

char *bcode_fetch_cstr(bcode *b)
{
	char *value;
	fetch(b, &value, sizeof(value));
	return value;
}

/*------------------------------- Code unfetchers ---------------------------*/

void bcode_unfetch_i8(bcode *b)		{ bcode_rewind(b, sizeof(u8) ); }
void bcode_unfetch_i16(bcode *b)	{ bcode_rewind(b, sizeof(u16) ); }
void bcode_unfetch_i32(bcode *b)	{ bcode_rewind(b, sizeof(u32) ); }
void bcode_unfetch_i64(bcode *b)	{ bcode_rewind(b, sizeof(u64) ); }
void bcode_unfetch_float(bcode *b)	{ bcode_rewind(b, sizeof(float) ); }
void bcode_unfetch_double(bcode *b)	{ bcode_rewind(b, sizeof(double) ); }
void bcode_unfetch_cstr(bcode *b)	{ bcode_rewind(b, sizeof(char *) ); }

/**
 * Rewinds PC by specified amount.
 */
void bcode_rewind(bcode *b, s32 amount)
{
	bcode_inc_pc(b, -amount);
}
