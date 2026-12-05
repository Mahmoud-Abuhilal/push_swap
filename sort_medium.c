/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabushai <rabushai@student.42amman.fr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:05:27 by rabushai          #+#    #+#             */
/*   Updated: 2026/12/05 22:57:06 by mabuhila         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	int_sqrt(int n)
{
	int	i;

	i = 1;
	while (i * i < n)
		i++;
	return (i);
}

static void	push_chunks_to_b(t_stacks *s, int chunk)
{
	int	pushed;
	int	rank;

	pushed = 0;
	while (s->a)
	{
		rank = get_val(s->a);
		if (rank <= pushed)
		{
			pb(s);
			if (pushed > 0)
				rb(s);
			pushed++;
		}
		else if (rank <= pushed + chunk)
		{
			pb(s);
			pushed++;
		}
		else
			ra(s);
	}
}

static void	push_back_to_a(t_stacks *s)
{
	while (s->b)
	{
		medium_b_to_top(s, medium_max_pos(s->b));
		pa(s);
	}
}

void	sort_medium(t_stacks *s)
{
	int	size;

	if (is_sorted(s->a))
		return ;
	size = (int)ft_lstsize(s->a);
	if (size == 2)
	{
		sa(s);
		return ;
	}
	if (!medium_normalize(s->a))
		return ;
	push_chunks_to_b(s, int_sqrt(size));
	push_back_to_a(s);
}
