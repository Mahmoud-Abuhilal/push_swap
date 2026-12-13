/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_adaptive.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuhila <mabuhila@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 21:15:16 by mabuhila          #+#    #+#             */
/*   Updated: 2026/12/13 15:27:38 by mabuhila         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_stacks *s)
{
	int	a;
	int	b;
	int	c;

	a = get_val(s->a);
	b = get_val(s->a->next);
	c = get_val(s->a->next->next);
	if (a > b && b < c && a < c)
		sa(s);
	else if (a > b && b > c)
	{
		sa(s);
		rra(s);
	}
	else if (a > b && b < c && a > c)
		ra(s);
	else if (a < b && b > c && a < c)
	{
		sa(s);
		ra(s);
	}
	else if (a < b && b > c && a > c)
		rra(s);
}

static void	push_min_to_b(t_stacks *s)
{
	t_list	*cur;
	int		min;
	int		idx;
	int		min_idx;

	cur = s->a;
	min = get_val(cur);
	idx = 0;
	min_idx = 0;
	while (cur)
	{
		if (get_val(cur) < min)
			min = get_val(cur);
		if (get_val(cur) == min)
			min_idx = idx;
		cur = cur->next;
		idx++;
	}
	if (min_idx <= idx / 2)
		while (min_idx-- > 0)
			ra(s);
	else
		while (min_idx++ < idx)
			rra(s);
	pb(s);
}

static void	sort_under_five(t_stacks *s)
{
	int	size;

	if (is_sorted(s->a))
		return ;
	size = (int)ft_lstsize(s->a);
	if (size == 2)
		return (sa(s));
	while (size-- > 3)
		push_min_to_b(s);
	sort_three(s);
	while (s->b)
		pa(s);
}

void	sort_adaptive(t_stacks *stacks)
{
	if (ft_lstsize(stacks->a) <= 5)
		return (sort_under_five(stacks));
	if (stacks->disorder < 0.2)
		sort_simple(stacks);
	else if (stacks->disorder < 0.5)
		sort_medium(stacks);
	else
		sort_complex(stacks);
}
