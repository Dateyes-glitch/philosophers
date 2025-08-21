/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_extra.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kforfoli <kforfoli@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/23 18:07:54 by kforfoli          #+#    #+#             */
/*   Updated: 2024/12/26 18:39:24 by kforfoli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	init_philosophers(t_params *params)
{
	int	i;

	params->forks = malloc(sizeof(t_fork) * params->num_philosophers);
	params->philosophers = malloc(sizeof(t_philosopher)
			* params->num_philosophers);
	i = 0;
	while (i < params->num_philosophers)
	{
		params->forks[i].id = i;
		pthread_mutex_init(&params->forks[i].mutex, NULL);
		params->philosophers[i].id = i + 1;
		params->philosophers[i].meals_eaten = 0;
		params->philosophers[i].last_meal_time = current_timestamp();
		params->philosophers[i].left_fork = &params->forks[i];
		params->philosophers[i].right_fork = &params->forks[(i + 1)
			% params->num_philosophers];
		params->philosophers[i].params = params;
		i++;
	}
	pthread_mutex_init(&params->output_mutex, NULL);
	pthread_mutex_init(&params->meal_mutex, NULL);
	params->simulation_running = 1;
}

void	init_params(t_params *params, char **argv, int argc)
{
	params->num_philosophers = ft_atoi(argv[1]);
	params->time_to_die = ft_atoi(argv[2]);
	params->time_to_eat = ft_atoi(argv[3]);
	params->time_to_sleep = ft_atoi(argv[4]);
	if (argc == 6)
		params->num_meals = ft_atoi(argv[5]);
	else
		params->num_meals = -1;
}

void	thread_func(t_params params)
{
	int	i;

	i = 0;
	while (i < params.num_philosophers)
	{
		pthread_create(&params.philosophers[i].thread, NULL, lifecycle,
			&params.philosophers[i]);
		usleep(400);
		i++;
	}
	i = 0;
	while (i < params.num_philosophers)
	{
		pthread_join(params.philosophers[i].thread, NULL);
		i++;
	}
}

void	destroy_mutex(t_params params)
{
	int	i;

	i = 0;
	while (i < params.num_philosophers)
	{
		pthread_mutex_destroy(&params.forks[i].mutex);
		i++;
	}
	pthread_mutex_destroy(&params.output_mutex);
	pthread_mutex_destroy(&params.meal_mutex);
}
