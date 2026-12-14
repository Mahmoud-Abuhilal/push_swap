/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuhila <mabuhila@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:00:10 by mabuhila          #+#    #+#             */
/*   Updated: 2026/12/14 14:00:10 by mabuhila         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	compute_disorder(t_list *stack)
{
	long	mistakes;
	long	pairs;
	t_list	*current;
	t_list	*temp;

	mistakes = 0;
	pairs = 0;
	current = stack;
	while (current)
	{
		temp = current->next;
		while (temp)
		{
			if (get_val(current) > get_val(temp))
				mistakes++;
			pairs++;
			temp = temp->next;
		}
		current = current->next;
	}
	if (pairs == 0)
		return (0.0);
	return ((double)mistakes / (double)pairs);
}
