#include <stdio.h>
#include <stdlib.h>

#include "program.h"
#include "ops.h"

int main(void)
{
	program p;
	symtab_entry *mymain;
	int result;
	program_init(&p);

	mymain = symtab_enter(&p.funtab, "main", sk_fun);
	mymain->fun.address = p.bcode.pc;
	bcode_emit_i8(&p.bcode, bo_pushreal);
	bcode_emit_double(&p.bcode, 12.0);
	bcode_emit_i8(&p.bcode, bo_pushreal);
	bcode_emit_double(&p.bcode, 34.0);
	bcode_emit_i8(&p.bcode, bo_add);
	bcode_emit_i8(&p.bcode, bo_print);
	bcode_emit_i8(&p.bcode, bo_ret);

	result = program_exec(&p);

/*
	value v = { .kind = vk_null };
	stack_pushref(&p.stack, &v);
	stack_pushint(&p.stack, -10);
	stack_pushint(&p.stack, -100);
	stack_pushint(&p.stack, -30);
	op_range(&p);
	op_iter(&p);
	op_store(&p);
	stack_pushref(&p.stack, &v);
	op_next(&p);
	stack_pushref(&p.stack, &v);
	op_next(&p);
	stack_pushref(&p.stack, &v);
	op_next(&p);
	stack_pushref(&p.stack, &v);
	op_next(&p);

	stack_pushint(&p.stack, 10);
	stack_pushint(&p.stack, 20);
	stack_pushnull(&p.stack);
	op_range(&p);
	stack_pushint(&p.stack, 2);
	op_toarray(&p);
	op_store(&p);
	stack_pushref(&p.stack, &v);
	stack_pushint(&p.stack, 1);
	op_index(&p);
	stack_pushint(&p.stack, 3);
	op_index(&p);

	op_print(&p);
*/
/*
	stack_pushint(&p.stack, 99);
	stack_pushint(&p.stack, 1005);
	stack_pushcstr(&p.stack, "hei sveis");
	stack_pushint(&p.stack, 3);
	op_toarray(&p);
	op_print(&p);

	stack_pushref(&p.stack, &v);
	stack_pushcstr(&p.stack, "fanken");
	op_index(&p);
	op_dup(&p);
	stack_pushint(&p.stack, 3);
	op_index(&p);
	stack_pushreal(&p.stack, 99.5);
	op_store(&p);
	stack_pushint(&p.stack, 4);
	op_index(&p);
	stack_pushreal(&p.stack, 201.5);
	op_store(&p);

	stack_pushref(&p.stack, &v);
	stack_pushcstr(&p.stack, "fanken");
	op_index(&p);
	op_print(&p);
	printf("\n");

	stack_pushref(&p.stack, &v);
	stack_pushint(&p.stack, 3);
	op_index(&p);
	stack_pushcstr(&p.stack, "jalla");
	op_store(&p);

	stack_pushref(&p.stack, &v);
	op_print(&p);
	printf("\n");

	stack_pushref(&p.stack, &v);
	op_size(&p);
	stack_pushint(&p.stack, 2);
	op_cmp(&p);
	op_ge(&p);

	stack_pushcstr(&p.stack, ", sa mannen");
	op_cat(&p);
	stack_pushint(&p.stack, 6);
	stack_pushint(&p.stack, 20);
	op_substring(&p);

	stack_pushcstr(&p.stack, "mann");
	op_instr(&p);
	op_print(&p);
*/
/*
	stack_pushref(&p.stack, &v);
	stack_pushcstr(&p.stack, "hei din idiot");
	stack_pushcstr(&p.stack, "hei");
	stack_pushcstr(&p.stack, "HEI!!!");
	op_replace(&p);
	op_store(&p);
	stack_pushref(&p.stack, &v);
	op_lower(&p);
	stack_pushcstr(&p.stack, "idiot");
	op_instr(&p);
//	op_length(&p);
	op_print(&p);
	printf("\n");
	op_systime(&p);
	op_print(&p);
*/
	printf("\n");
	program_finalize(&p);
	return result;
}
