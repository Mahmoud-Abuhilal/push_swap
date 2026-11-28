/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuhila <mabuhila@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 22:42:47 by mabuhila          #+#    #+#             */
/*   Updated: 2026/11/28 19:33:25 by mabuhila         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	flip_b(t_stacks *stack, int flip_num)
{
	int	i;

	i = 0;
	while (i < flip_num)
	{
		rb(stack);
		i++;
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
			j++;
			i++;
		}
		flip_b(stack, j);
	}
}

void	sort_complex(t_stacks *stack)
{
	int	n;
	int	block_size;

	n = ft_lstsize(stack->a);
	block_size = 1;
	while (block_size < n)
	{
		split_runs(stack, block_size, n);
		merge(stack, block_size, n);
		block_size *= 2;
	}
}
