/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_push_norm.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kforfoli <kforfoli@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 17:05:04 by kforfoli          #+#    #+#             */
/*   Updated: 2024/12/26 20:34:05 by kforfoli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	*lifecycle(void *arg)
{
	t_philosopher	*philosopher;
	t_params		*params;

	philosopher = (t_philosopher *)arg;
	params = philosopher->params;
	the_loop(philosopher, params);
	return (NULL);
}

void	for_death(t_params *params, t_philosopher *philosopher, int *all_done)
{
	int	i;

	*all_done = 1;
	i = 0;
	while (i < params->num_philosophers)
	{
		pthread_mutex_lock(&params->meal_mutex);
		philosopher = &params->philosophers[i];
		if (current_timestamp()
			- philosopher->last_meal_time > params->time_to_die)
		{
			ft_printf("%ld %d %s\n", current_timestamp(), philosopher->id,
				"died");
			params->simulation_running = 0;
			pthread_mutex_unlock(&params->meal_mutex);
			break ;
		}
		if (params->num_meals != -1
			&& philosopher->meals_eaten < params->num_meals)
			*all_done = 0;
		pthread_mutex_unlock(&params->meal_mutex);
		i++;
	}
}

void	another_loop(t_philosopher *philosopher, t_params *params)
{
	int	all_done;

	while (1)
	{
		all_done = 1;
		pthread_mutex_lock(&params->meal_mutex);
		if (!params->simulation_running)
		{
			pthread_mutex_unlock(&params->meal_mutex);
			break ;
		}
		pthread_mutex_unlock(&params->meal_mutex);
		for_death(params, philosopher, &all_done);
		pthread_mutex_lock(&params->meal_mutex);
		if (params->simulation_running && params->num_meals != -1 && all_done)
		{
			pthread_mutex_lock(&params->output_mutex);
			ft_printf("All ate :)\n");
			params->simulation_running = 0;
			pthread_mutex_unlock(&params->output_mutex);
		}
		pthread_mutex_unlock(&params->meal_mutex);
		usleep(10);
	}
}

void	*monitor(void *arg)
{
	t_params		*params;
	t_philosopher	*philosopher;

	philosopher = NULL;
	params = (t_params *)arg;
	another_loop(philosopher, params);
	return (NULL);
}

int	main(int argc, char **argv)
{
	t_params	params;
	pthread_t	monitor_thread;

	if (ft_error_msg(argc, argv) == 1)
		return (1);
	init_params(&params, argv, argc);
	init_philosophers(&params);
	if (params.num_philosophers == 1)
		ft_case_one(&params);
	else
	{
		pthread_create(&monitor_thread, NULL, monitor, &params);
		thread_func(params);
		pthread_join(monitor_thread, NULL);
	}
	destroy_mutex(params);
	free(params.forks);
	free(params.philosophers);
	return (0);
}
