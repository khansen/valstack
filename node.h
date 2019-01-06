#ifndef NODE_H
#define NODE_H

#ifdef __cplusplus
extern "C" {
#endif

enum tag_node_kind {
	nk_real,
	nk_integer,
	nk_string,
	nk_ident,
	nk_fun,
	nk_ifelse,
	nk_for,
	nk_while,
	nk_in,
	nk_unop,
	nk_binop,
	nk_print,
	nk_replace,
	nk_length,
	nk_lower,
	nk_upper,
	nk_substring,
	nk_instr,
	nk_systime,
	nk_format,
	nk_split,
	nk_strip,
	nk_dim,
	nk_size,
	nk_index,
	nk_range,
	nk_iter,
	nk_next,
};

struct tag_node {
	node_kind kind;
};

typedef struct tag_node node;

#ifdef __cplusplus
}
#endif

#endif	/* !NODE_H */
