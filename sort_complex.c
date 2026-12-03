/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuhila <mabuhila@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 22:42:47 by mabuhila          #+#    #+#             */
/*   Updated: 2026/12/03 17:40:49 by mabuhila         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	prep_chunk(t_stacks *stack, int *rem_a, int *rem_b)
{
	if (*rem_b == 2)
	{
		pb(stack);
		pb(stack);
		if (get_val(stack->b) > get_val(stack->b->next))
			sb(stack);
	}
	else if (*rem_b == 1)
		pb(stack);
	if (*rem_a == 2 && get_val(stack->a) > get_val(stack->a->next))
		sa(stack);
}

static void	pre_sort(t_stacks *stack, int size)
{
	int	i;
	int	rem;
	int	rem_a;
	int	rem_b;

	i = 0;
	while (i < size)
	{
		rem = size - i;
		if (rem > 4)
			rem = 4;
		rem_b = rem / 2;
		rem_a = rem - rem_b;
		prep_chunk(stack, &rem_a, &rem_b);
		while (rem_a > 0 || rem_b > 0)
			get_min(stack, &rem_a, &rem_b);
		i += rem;
	}
}

static void	split_runs(t_stacks *stack, int block_size, int size)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < block_size && i < size)
		{
			ra(stack);
			j++;
			i++;
		}
		j = 0;
		while (j < block_size && i < size)
		{
			pb(stack);
			rb(stack);
			j++;
			i++;
		}
	}
}

void	sort_complex(t_stacks *stack)
{
	int	n;
	int	block_size;

	n = ft_lstsize(stack->a);
	pre_sort(stack, n);
	block_size = 4;
	while (block_size < n)
	{
		split_runs(stack, block_size, n);
		merge(stack, block_size, n);
		block_size *= 2;
	}
}
