/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tide-sou <tide-sou@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:50:16 by matduart          #+#    #+#             */
/*   Updated: 2026/12/20 03:26:10 by tide-sou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

# define ALGORITHM_ADAPTIVE 0
# define ALGORITHM_SIMPLE 1
# define ALGORITHM_MEDIUM 2
# define ALGORITHM_COMPLEX 3

# define FLAG_INVALID -1
# define FLAG_NOT_FOUND 0
# define FLAG_BENCH 1
# define FLAG_SIMPLE 2
# define FLAG_MEDIUM 3
# define FLAG_COMPLEX 4
# define FLAG_ADAPTIVE 5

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
	int		algorithm;
	double	disorder;
}			t_data;

void	radix_sort(t_data *data);

double	compute_disorder(t_stack **stack);

char	*pa(t_stack **b, t_stack **a);
char	*pb(t_stack **a, t_stack **b);

char	*rra(t_stack **a);
char	*rrb(t_stack **b);
char	*rrr(t_stack **a, t_stack **b);

char	*ra(t_stack **a);
char	*rb(t_stack **b);
char	*rr(t_stack **a, t_stack **b);

void	swap(t_stack **stack);
char	*sa(t_stack **a);
char	*sb(t_stack **b);
char	*ss(t_stack **a, t_stack **b);

t_stack	*last_node(t_stack **stack);
void	next_is_head(t_stack **to_take);
void	prevnext_is_null(t_stack *node);
void	action(char *action, t_data *data);
int		test_dups(t_stack **stack);

void	free_all(t_data *data);
int		check_flag(char *arg);
void	assign_index(t_stack *a);
void	run_sort(t_data *data);

void	bubble(t_data *data);

void	build_stack(char **argv, t_data *data);

int		ps_read_number(const char *s, int *i, long *value);

void	show_bench(t_data *data);

void	rotate_a(t_data *data, int steps);
void	rotate_b(t_data *data, int steps);
int		size_of_stack(t_data *data);
int		shortest_way(int pos, int size);
void	pull_back(t_data *data);
int		size_of_stackb(t_data *data);
int		position_of(t_stack *stack, int index);
void	scatter_buckets(t_data *data, int size);
int		last_in_range(t_stack *a, int lo, int hi);
int		first_in_range(t_stack *a, int lo, int hi);
void	bucket_sort(t_data *data);

#endif