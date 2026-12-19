/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:50:16 by matduart          #+#    #+#             */
/*   Updated: 2026/12/18 17:48:45 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

# define ALG_ADAPTIVE 0
# define ALG_SIMPLE 1
# define ALG_MEDIUM 2
# define ALG_COMPLEX 3

typedef struct s_stack
{
	struct s_stack	*prev;
	long			content;
	int				index;
	struct s_stack	*next;
}					t_stack;

typedef struct s_data
{
	t_stack	*a;
	t_stack	*b;
	char	*names[11];
	int		n_ops[11];
	int		t_ops;
	int		bench;
	int		type;
	int		used;
	double	disorder;
}			t_data;

t_stack	*last_node(t_stack **stack);
void	next_is_head(t_stack **to_take);
void	prevnext_is_null(t_stack *node);
void	swap(t_stack **stack);
double	compute_disorder(t_stack **stack);
void	action(char *action);
int		test_dups(t_stack **stack);
void	free_all(t_stack **stack);
int		check_flag(char *arg);
void	assign_index(t_stack *a);
t_stack	*build_stack(char **argv);
void	radix_sort(t_data *data);
int		ps_read_number(const char *s, int *i, long *value);

char	*sa(t_stack **a);
char	*sb(t_stack **b);
char	*ss(t_stack **a, t_stack **b);
char	*pa(t_stack **b, t_stack **a);
char	*pb(t_stack **a, t_stack **b);
char	*ra(t_stack **a);
char	*rb(t_stack **b);
char	*rr(t_stack **a, t_stack **b);
char	*rra(t_stack **a);
char	*rrb(t_stack **b);
char	*rrr(t_stack **a, t_stack **b);

#endif