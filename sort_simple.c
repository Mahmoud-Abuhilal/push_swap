/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabushai <rabushai@student.42amman.fr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 21:00:00 by rabushai          #+#    #+#             */
/*   Updated: 2026/11/28 21:50:06 by rabushai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	stack_size(t_list *stack)
{
	int	size;

	size = 0;
	while (stack)
	{
		size++;
		stack = stack->next;
	}
	return (size);
}

static int	find_min_pos(t_list *stack)
{
	int	min;
	int	min_pos;
	int	i;

	min = get_val(stack);
	min_pos = 0;
	i = 0;
	while (stack)
	{
		if (get_val(stack) < min)
		{
			min = get_val(stack);
			min_pos = i;
		}
		stack = stack->next;
		i++;
	}
	return (min_pos);
}

static void	bring_min_to_top(t_stacks *stacks, int size)
{
	int	min_pos;
	int	moves;

	min_pos = find_min_pos(stacks->a);
	if (min_pos <= size / 2)
	{
		moves = min_pos;
		while (moves-- > 0)
			ra(stacks);
	}
	else
	{
		moves = size - min_pos;
		while (moves-- > 0)
			rra(stacks);
	}
}

void	sort_simple(t_stacks *stacks)
{
	int	size;
	int	i;

	size = stack_size(stacks->a);
	i = 0;
	while (i < size)
	{
		bring_min_to_top(stacks, size - i);
		pb(stacks);
		i++;
	}
	while (stacks->b)
		pa(stacks);
}
