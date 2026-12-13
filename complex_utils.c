/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuhila <mabuhila@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 22:34:22 by mabuhila          #+#    #+#             */
/*   Updated: 2026/12/03 17:31:46 by mabuhila         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_rank(t_list *a, int val)
{
	int	rank;

	rank = 0;
	while (a)
	{
		if (get_val(a) < val)
			rank++;
		a = a->next;
	}
	return (rank);
}

int	complex_normalize(t_list *a)
{
	t_list	*cur;
	int		*ranks;
	int		i;

	ranks = malloc(sizeof(int) * ft_lstsize(a));
	if (!ranks)
		return (0);
	cur = a;
	i = 0;
	while (cur)
	{
		ranks[i++] = get_rank(a, get_val(cur));
		cur = cur->next;
	}
	cur = a;
	i = 0;
	while (cur)
	{
		cur->content = (void *)(long)ranks[i++];
		cur = cur->next;
	}
	free(ranks);
	return (1);
}

void	complex_sort_three_a(t_stacks *s)
{
	int	a;
	int	b;
	int	c;

	a = get_val(s->a);
	b = get_val(s->a->next);
	c = get_val(s->a->next->next);
	if (a > b && a > c)
	{
		sa(s);
		ra(s);
		sa(s);
		rra(s);
	}
	else if (b > a && b > c)
	{
		ra(s);
		sa(s);
		rra(s);
	}
	if (get_val(s->a) > get_val(s->a->next))
		sa(s);
}

int	complex_is_sorted_n(t_list *stack, int len, int ascending)
{
	int	i;

	i = 0;
	while (stack && stack->next && i < len - 1)
	{
		if (ascending && get_val(stack) > get_val(stack->next))
			return (0);
		if (!ascending && get_val(stack) < get_val(stack->next))
			return (0);
		stack = stack->next;
		i++;
	}
	return (1);
}
