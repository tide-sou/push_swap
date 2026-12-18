/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:50:16 by matduart          #+#    #+#             */
/*   Updated: 2026/12/18 04:11:12 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

typedef struct s_stack
{
	struct s_stack	*prev;
	long			content;
	struct s_stack	*next;
	int             index;
}					t_stack;

typedef struct s_data
{
	t_stack	*a;
	t_stack	*b;
	char	*names[11];
	int		n_ops[11];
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