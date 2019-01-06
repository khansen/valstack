#include "program.h"
#include "ops.h"

/**
 * Initializes a program.
 * @param p Program to initialize
 */
void program_init(program *p)
{
	stack_init(&p->stack);
	bcode_init(&p->bcode);
	symtab_init(&p->funtab);
	p->fp = 0;
}

/**
 * Finalizes a program.
 * @param p Program to finalize
 */
void program_finalize(program *p)
{
	stack_finalize(&p->stack);
	bcode_finalize(&p->bcode);
	symtab_finalize(&p->funtab);
}

/**
 * Executes a program.
 * @param p Program to execute
 */
int program_exec(program *p)
{
	int result;
	bcode *b = &p->bcode;
	bcode_set_pc(b, 0);
	program_set_fp(p, 0);
	if ( (result = setjmp(p->env)) == 0) {
		while (1) {
			switch ( (bcode_opcode)bcode_fetch_u8(b) ) {
				/* Math operations */
				case bo_add:		op_add(p);	break;
				case bo_sub:		op_sub(p);	break;
				case bo_mul:		op_mul(p);	break;
				case bo_div:		op_div(p);	break;
				case bo_mod:		op_mod(p);	break;
				case bo_pow:		op_pow(p);	break;
				case bo_abs:		op_abs(p);	break;
				case bo_ceil:		op_ceil(p);	break;
				case bo_floor:		op_floor(p);	break;
				case bo_round:		op_round(p);	break;
				case bo_sqrt:		op_sqrt(p);	break;
				case bo_rgb:		op_rgb(p);	break;
				/* Logic operations */
				case bo_cmp:		op_cmp(p);	break;
				case bo_eq:		op_eq(p);	break;
				case bo_ne:		op_ne(p);	break;
				case bo_gt:		op_gt(p);	break;
				case bo_lt:		op_lt(p);	break;
				case bo_ge:		op_ge(p);	break;
				case bo_le:		op_le(p);	break;
				case bo_null:		op_null(p);	break;
				/* String operations */
				case bo_cat:		op_cat(p);	break;
				case bo_print:		op_print(p);	break;
				case bo_replace:	op_replace(p);	break;
				case bo_length:		op_length(p);	break;
				case bo_lower:		op_lower(p);	break;
				case bo_upper:		op_upper(p);	break;
				case bo_substring:	op_substring(p); break;
				case bo_instr:		op_instr(p);	break;
				case bo_systime:	op_systime(p);	break;
				case bo_format:		op_format(p);	break;
				case bo_split:		op_split(p);	break;
				case bo_strip:		op_strip(p);	break;
				/* Array operations */
				case bo_dim:		op_dim(p);	break;
				case bo_size:		op_size(p);	break;
				case bo_index:		op_index(p);	break;
				case bo_toarray:	op_toarray(p);	break;
				case bo_range:		op_range(p);	break;
				case bo_iter:		op_iter(p);	break;
				case bo_next:		op_next(p);	break;
				/* Memory operations */
				case bo_store:		op_store(p);	break;
				case bo_storef:		op_storef(p);	break;
				case bo_ldloc:		op_ldloc(p);	break;
				case bo_ldglob:		op_ldglob(p);	break;
				/* Stack operations */
				case bo_pushu8:		op_pushu8(p);	break;
				case bo_pushu16:	op_pushu16(p);	break;
				case bo_pushu32:	op_pushu32(p);	break;
				case bo_pushs8:		op_pushs8(p);	break;
				case bo_pushs16:	op_pushs16(p);	break;
				case bo_pushs32:	op_pushs32(p);	break;
				case bo_pushreal:	op_pushreal(p); break;
				case bo_pushcstr:	op_pushcstr(p); break;
				case bo_pushnull:	op_pushnull(p);	break;
				case bo_pushfp:		op_pushfp(p);	break;
				case bo_popfp:		op_popfp(p);	break;
				case bo_setfp:		op_setfp(p);	break;
				case bo_alloc:		op_alloc(p);	break;
				case bo_dup:		op_dup(p);	break;
				case bo_pop:		op_pop(p);	break;
				case bo_popn:		op_popn(p);	break;
				/* Control flow */
				case bo_jump:		op_jump(p);	break;
				case bo_gotrue:		op_gotrue(p);	break;
				case bo_gofalse:	op_gofalse(p);	break;
				case bo_call:		op_call(p);	break;
				case bo_ret:		op_ret(p);	break;
				/* Database */
				case bo_begingroup:	op_begingroup(p); break;
				case bo_endgroup:	op_endgroup(p);	break;
				case bo_beginrow:	op_beginrow(p);	break;
				case bo_endrow:		op_endrow(p);	break;
				case bo_query:		op_query(p);	break;
				/* Drawing operations */
				case bo_draw:		op_draw(p);	break;
				case bo_image:		op_image(p);	break;
				case bo_bullet:		op_bullet(p);	break;
				/* Debug operations */
				case bo_file:		op_file(p);	break;
				case bo_line:		op_line(p);	break;

				case bo_noop:		break;

				default:
				/* Error, bad opcode */
				program_exit(p, PROGRAM_EXIT_BAD_OP);
			}
		}
	}
	return result-1;
}

/**
 * Exits a program and returns the given exit code.
 */
void program_exit(program *p, int exitcode)
{
	longjmp(p->env, exitcode+1);
}

/**
 * Gets the program's Frame Pointer.
 */
u32 program_get_fp(program *p)
{
	return p->fp;
}

/**
 * Sets the program's Frame Pointer.
 */
void program_set_fp(program *p, u32 new_fp)
{
	p->fp = new_fp;
}
