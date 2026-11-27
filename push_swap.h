#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>

typedef struct	s_stack
{
	struct	s_stack	*prev;
	long			content;
	struct	s_stack	*next;
}					t_stack;

//para ficar ordenado pensa que o primeiro node tem de ser o mais pequeno



#endif