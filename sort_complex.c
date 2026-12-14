/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuhila <mabuhila@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 22:42:47 by mabuhila          #+#    #+#             */
/*   Updated: 2026/12/14 15:33:15 by mabuhila         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	qsort_b(t_stacks *s, int len, int min_rank);

static void	rewind_stack(t_stacks *s, int count, int is_a)
{
	if (is_a && count == (int)ft_lstsize(s->a))
		return ;
	if (!is_a && count == (int)ft_lstsize(s->b))
		return ;
	while (count-- > 0)
	{
		if (is_a)
			rra(s);
		else
			rrb(s);
	}
}

static void	qsort_a(t_stacks *s, int len, int min_rank)
{
	int	pivot;
	int	pushed;
	int	rotated;

	if (len <= 1 || complex_is_sorted_n(s->a, len, 1))
		return ;
	if (len == 2)
		return (sa(s));
	if (len == 3)
		return (complex_sort_three_a(s));
	pivot = min_rank + (len / 2);
	pushed = 0;
	rotated = 0;
	while (pushed + rotated < len)
	{
		if (get_val(s->a) < pivot && ++pushed)
			pb(s);
		else if (++rotated)
			ra(s);
	}
	rewind_stack(s, rotated, 1);
	qsort_a(s, rotated, pivot);
	qsort_b(s, pushed, min_rank);
}

static void	qsort_b_base(t_stacks *s, int len)
{
	if (len == 1)
		return (pa(s));
	if (len == 2)
	{
		if (get_val(s->b) < get_val(s->b->next))
			sb(s);
		pa(s);
		pa(s);
	}
}

static void	qsort_b(t_stacks *s, int len, int min_rank)
{
	int	pivot;
	int	pushed;
	int	rotated;

	if (len <= 2)
		return (qsort_b_base(s, len));
	pivot = min_rank + (len / 2);
	pushed = 0;
	rotated = 0;
	while (pushed + rotated < len)
	{
		if (get_val(s->b) >= pivot && ++pushed)
			pa(s);
		else if (++rotated)
			rb(s);
	}
	rewind_stack(s, rotated, 0);
	qsort_a(s, pushed, pivot);
	qsort_b(s, rotated, min_rank);
}

void	sort_complex(t_stacks *s)
{
	int	size;

	if (is_sorted(s->a))
		return ;
	size = (int)ft_lstsize(s->a);
	if (size == 2)
		return (sa(s));
	if (!complex_normalize(s->a))
		return ;
	qsort_a(s, size, 0);
}
