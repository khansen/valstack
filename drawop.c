#include "drawop.h"

/* TODO: Draw using the color, value, command and description. */
void op_draw(program *p)
{
	stack_popn(&p->stack, 4);
}

/* TODO: Return an array of images for the given width and height. */
void op_image(program *p)
{
	stack_popn(&p->stack, 2);
}

/* TODO: Generate a bullet image for the given width and height. */
void op_bullet(program *p)
{
	stack_popn(&p->stack, 2);
	stack_pushdstr(&p->stack, "bullet.png");
}
