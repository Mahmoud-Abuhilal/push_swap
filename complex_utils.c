/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuhila <mabuhila@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 22:34:22 by mabuhila          #+#    #+#             */
/*   Updated: 2026/12/03 15:02:48 by mabuhila         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	get_min(t_stacks *stack, int *rem_a, int *rem_b, int desc)
{
	if (!*rem_a)
	{
		pa(stack);
		ra(stack);
		(*rem_b)--;
	}
	else if (!*rem_b)
	{
		ra(stack);
		(*rem_a)--;
	}
	else if ((!desc && get_val(stack->a) < get_val(stack->b)) || (desc
			&& get_val(stack->a) > get_val(stack->b)))
	{
		ra(stack);
		(*rem_a)--;
	}
	else
	{
		pa(stack);
		ra(stack);
		(*rem_b)--;
	}
}

static void	calculate_rem(int rem, int *rem_a, int *rem_b, int block_size)
{
	*rem_a = block_size;
	if (rem < block_size)
		*rem_a = rem;
	*rem_b = rem - *rem_a;
	if (*rem_b > block_size)
		*rem_b = block_size;
}

void	merge(t_stacks *stack, int block_size, int size)
{
	int	i;
	int	rem_a;
	int	rem_b;
	int	pair;

	pair = 0;
	i = 0;
	while (i < size)
	{
		calculate_rem(size - i, &rem_a, &rem_b, block_size);
		while (rem_a > 0 || rem_b > 0)
		{
			get_min(stack, &rem_a, &rem_b, pair % 2);
		}
		i += (block_size * 2);
		pair++;
	}
}
