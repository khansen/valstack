#include "array.h"
#include "program.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition) do { \
	if (!(condition)) { \
		fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #condition); \
		exit(EXIT_FAILURE); \
	} \
} while (0)

static void test_stack_segments(void)
{
	stack s;
	int i;
	stack_init(&s);
	for (i = 0; i <= 2 * STACK_SEGMENT_SIZE; ++i) {
		stack_pushint(&s, i);
	}
	CHECK(stack_get(&s, STACK_SEGMENT_SIZE)->integer == STACK_SEGMENT_SIZE);
	CHECK(stack_get(&s, 2 * STACK_SEGMENT_SIZE)->integer == 0);
	for (i = 2 * STACK_SEGMENT_SIZE; i >= 0; --i) {
		CHECK(stack_popint(&s) == i);
	}
	CHECK(stack_index(&s) == 0);
	CHECK(stack_top(&s) == NULL);
	stack_finalize(&s);
}

static void test_named_array(void)
{
	array a, copy;
	char key[] = "first";
	value *first, *second;

	array_init(&a);
	first = array_valuebyname(&a, key);
	CHECK(VALUE_IS_NULL(first));
	value_dstr(first, "original");
	key[0] = 'X';
	CHECK(array_valuebyname(&a, "first") == first);
	CHECK(array_valuebyindex(&a, 0, 0) == first);

	/* Leave a gap for the next named element. */
	value_int(array_valuebyindex(&a, 4, 1), 42);
	second = array_valuebyname(&a, "second");
	CHECK(array_valuebyindex(&a, 1, 0) == second);
	CHECK(array_valuebyindex(&a, 2, 0) == NULL);
	CHECK(array_size(&a) == 3);
	CHECK(array_dim(&a) == 5);

	array_copy(&a, &copy);
	array_finalize(&a);
	first = array_valuebyname(&copy, "first");
	CHECK(VALUE_IS_DSTR(first) && strcmp(first->str, "original") == 0);
	CHECK(array_valuebyname(&copy, "second") == array_valuebyindex(&copy, 1, 0));
	CHECK(array_size(&copy) == 3);
	array_finalize(&copy);
}

static void test_bytecode_operands(void)
{
	bcode b;
	bcode_init(&b);
	/* Start at an odd offset and cross the initial allocation boundary. */
	bcode_set_pc(&b, INITIAL_BCODE_SIZE - 1);
	bcode_emit_i16(&b, 0x1234);
	bcode_emit_i32(&b, 0x89abcdef);
	bcode_emit_i64(&b, 0x123456789abcdef0ULL);
	bcode_emit_float(&b, -1.25f);
	bcode_emit_double(&b, 3.125);

	bcode_set_pc(&b, INITIAL_BCODE_SIZE - 1);
	CHECK(bcode_fetch_u16(&b) == 0x1234);
	CHECK(bcode_fetch_u32(&b) == 0x89abcdef);
	CHECK(bcode_fetch_u64(&b) == 0x123456789abcdef0ULL);
	CHECK(bcode_fetch_float(&b) == -1.25f);
	CHECK(bcode_fetch_double(&b) == 3.125);
	bcode_finalize(&b);
}

static void test_arithmetic(void)
{
	program p;
	value *result;
	program_init(&p);
	bcode_emit_i8(&p.bcode, bo_pushreal);
	bcode_emit_double(&p.bcode, -3.75);
	bcode_emit_i8(&p.bcode, bo_abs);
	bcode_emit_i8(&p.bcode, bo_pushu8);
	bcode_emit_i8(&p.bcode, 2);
	bcode_emit_i8(&p.bcode, bo_add);
	bcode_emit_i8(&p.bcode, bo_ret);

	CHECK(program_exec(&p) == PROGRAM_EXIT_OK);
	CHECK(stack_index(&p.stack) == 1);
	result = stack_top(&p.stack);
	CHECK(VALUE_IS_REAL(result) && result->real == 5.75);
	program_finalize(&p);
}

static void test_string_operands(void)
{
	program p;
	char file[] = "example";
	char text[] = "hello";
	value *result;
	program_init(&p);
	bcode_emit_i8(&p.bcode, bo_file);
	bcode_emit_cstr(&p.bcode, file);
	bcode_emit_i8(&p.bcode, bo_line);
	bcode_emit_i32(&p.bcode, 27);
	bcode_emit_i8(&p.bcode, bo_pushcstr);
	bcode_emit_cstr(&p.bcode, text);
	bcode_emit_i8(&p.bcode, bo_ret);

	CHECK(program_exec(&p) == PROGRAM_EXIT_OK);
	CHECK(p.file == file && p.line == 27);
	CHECK(stack_index(&p.stack) == 1);
	result = stack_top(&p.stack);
	CHECK(VALUE_IS_CSTR(result) && result->str == text);
	program_finalize(&p);
}

static void test_invalid_opcode(void)
{
	program p;
	program_init(&p);
	bcode_emit_i8(&p.bcode, 0xff);
	CHECK(program_exec(&p) == PROGRAM_EXIT_BAD_OP);
	program_finalize(&p);
}

static void test_split(void)
{
	value text, separator, result;
	const char *expected[] = { "first", "", "last" };
	int i;
	value_cstr(&text, "first,,last");
	value_cstr(&separator, ",");
	value_split(&text, &separator, &result);
	CHECK(VALUE_IS_ARRAY(&result) && array_size(&result.array) == 3);
	for (i = 0; i < 3; ++i) {
		value *part = array_valuebyindex(&result.array, i, 0);
		CHECK(part != NULL && VALUE_IS_STR(part));
		CHECK(strcmp(part->str, expected[i]) == 0);
	}
	value_finalize(&result);
}

static void test_number_formatting(void)
{
	value number;
	char buffer[VALUE_SCALAR_BUFSIZE];
	value_int(&number, -1234);
	value_scalarstr(&number, buffer);
	CHECK(strcmp(buffer, "-1234") == 0);
	value_real(&number, 0.125);
	value_scalarstr(&number, buffer);
	CHECK(strcmp(buffer, "0.125") == 0);
}

int main(void)
{
	test_stack_segments();
	test_named_array();
	test_bytecode_operands();
	test_arithmetic();
	test_string_operands();
	test_invalid_opcode();
	test_split();
	test_number_formatting();
	puts("VM tests passed");
	return 0;
}
