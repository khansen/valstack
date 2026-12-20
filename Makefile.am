## Makefile.am -- Process this file with automake to produce Makefile.in

bin_PROGRAMS = valstack
check_PROGRAMS = test-valstack

vm_sources = \
common.h \
array.c array.h \
hashtab.c hashtab.h \
stack.c stack.h \
value.c value.h \
symtab.c symtab.h \
bcode.c bcode.h \
program.c program.h \
sql.c sql.h \
arrayop.c arrayop.h \
logicop.c logicop.h \
mathop.c mathop.h \
stringop.c stringop.h \
memop.c memop.h \
dbop.c dbop.h \
drawop.c drawop.h \
flowop.c flowop.h \
stackop.c stackop.h \
debugop.c debugop.h \
ops.h

valstack_SOURCES = main.c $(vm_sources)
test_valstack_SOURCES = test-valstack.c $(vm_sources)

AM_CFLAGS = -Wall -Wextra
LDADD = -lm

check-local: $(check_PROGRAMS) $(bin_PROGRAMS)
	./test-valstack$(EXEEXT)
	@output=$$(./valstack$(EXEEXT)) && test "$$output" = 46 || { \
		echo "Demo failed. Expected 46, got '$$output'." >&2; exit 1; \
	}
	@echo "Demo passed"
