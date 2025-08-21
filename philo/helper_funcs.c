/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_funcs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kforfoli <kforfoli@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/23 18:06:53 by kforfoli          #+#    #+#             */
/*   Updated: 2024/12/26 20:30:24 by kforfoli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

long	current_timestamp(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

int	numeric_input(int argc, char **argv)
{
	int	i;

	i = 0;
	if (argc == 5)
		i = 4;
	else
		i = 5;
	while (i > 0)
	{
		if (ft_atoi(argv[i]) <= 0)
			return (0);
		i--;
	}
	return (1);
}

int	ft_error_msg(int argc, char **argv)
{
	if (argc < 5 || argc > 6 || numeric_input(argc, argv) == 0)
	{
		ft_printf("            🚨 Invalid Arguments Provided! 🚨 \n");
		ft_printf("\n");
		ft_printf("  📌 Usage:\n");
		ft_printf("       %s [👤] [⏳] [🍴] [💤] (🔁)\n", argv[0]);
		ft_printf("          \n");
		ft_printf("                                         \n");
		ft_printf("  📝 Description: \n");
		ft_printf("       👤 number_of_philosophers - total forks\n");
		ft_printf("       ⏳ time_to_die(ms)  \n");
		ft_printf("       🍴 time_to_eat(ms)  \n");
		ft_printf("       💤 time_to_sleep(ms)\n");
		ft_printf("       🔁 times_to_eat(optional)\n");
		ft_printf("\n");
		if (numeric_input(argc, argv) == 0)
			ft_printf("       🚨 Please only non zero positive numbers! 🚨 \n");
		return (1);
	}
	return (0);
}
