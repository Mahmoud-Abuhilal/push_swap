/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabuhila <mabuhila@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 12:09:38 by mabuhila          #+#    #+#             */
/*   Updated: 2026/12/13 19:49:13 by mabuhila         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

long	ft_atol(const char *nptr)
{
	long	result;
	int		i;
	int		sign;

	sign = 1;
	i = 0;
	while (nptr[i] == ' ' || (nptr[i] >= 9 && nptr[i] <= 13))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign *= -1;
		i++;
	}
	result = 0;
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		result *= 10;
		result += nptr[i] - 48;
		if (result > 2147483648L)
			return (2147483649L);
		i++;
	}
	return ((result * sign));
}

int	main(int argc, char **argv)
{
	t_stacks	stacks;

	if (argc < 2)
		return (0);
	ft_bzero(&stacks, sizeof(t_stacks));
	if (!parse_args(&stacks, argc, argv))
		return (free_stacks(&stacks, 1));
	stacks.disorder = compute_disorder(stacks.a);
	if (stacks.a && !is_sorted(stacks.a))
		sort_stack(&stacks);
	if (stacks.bench)
		print_bench(&stacks);
	return (free_stacks(&stacks, 0));
}
