/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabushai <rabushai@student.42amman.fr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:46:56 by rabushai          #+#    #+#             */
/*   Updated: 2026/12/05 15:27:18 by rabushai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_smaller(int val, t_list *stack)
{
	int	count;

	count = 0;
	while (stack)
	{
		if (get_val(stack) < val)
			count++;
		stack = stack->next;
	}
	return (count);
}

static void	apply_ranks(t_list *stack, int *ranks)
{
	int	i;

	i = 0;
	while (stack)
	{
		stack->content = (void *)(intptr_t)ranks[i];
		stack = stack->next;
		i++;
	}
}

int	medium_normalize(t_list *stack)
{
	int		*ranks;
	int		i;
	t_list	*node;

	ranks = malloc(sizeof(int) * ft_lstsize(stack));
	if (!ranks)
		return (0);
	i = 0;
	node = stack;
	while (node)
	{
		ranks[i] = count_smaller(get_val(node), stack);
		node = node->next;
		i++;
	}
	apply_ranks(stack, ranks);
	free(ranks);
	return (1);
}

int	medium_max_pos(t_list *stack)
{
	int	pos;
	int	max_pos;
	int	max;

	pos = 0;
	max_pos = 0;
	max = get_val(stack);
	while (stack)
	{
		if (get_val(stack) > max)
		{
			max = get_val(stack);
			max_pos = pos;
		}
		stack = stack->next;
		pos++;
	}
	return (max_pos);
}

void	medium_b_to_top(t_stacks *s, int pos)
{
	int	size;

	size = (int)ft_lstsize(s->b);
	if (pos <= size / 2)
	{
		while (pos-- > 0)
			rb(s);
	}
	else
	{
		pos = size - pos;
		while (pos-- > 0)
			rrb(s);
	}
}
