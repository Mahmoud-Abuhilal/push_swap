/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuhila <mabuhila@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 22:34:22 by mabuhila          #+#    #+#             */
/*   Updated: 2026/11/28 22:34:22 by mabuhila         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	get_min(t_stacks *stack)
{
	if (get_val(stack->a) < get_val(stack->b))
		ra(stack);
	else
	{
		pa(stack);
		ra(stack);
	}
}

void	merge(t_stacks *stack, int block_size, int size)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < (block_size * 2))
		{
			get_min(stack);
			j++;
		}
		i += block_size;
	}
}
