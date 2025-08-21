/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   i_hate_norm.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kforfoli <kforfoli@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 17:04:14 by kforfoli          #+#    #+#             */
/*   Updated: 2024/12/26 17:04:16 by kforfoli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	log_status(t_philosopher *philosopher, char *status)
{
	t_params	*params;

	pthread_mutex_lock(&philosopher->params->meal_mutex);
	params = philosopher->params;
	if (params->simulation_running)
	{
		pthread_mutex_lock(&philosopher->params->output_mutex);
		ft_printf("%ld %d %s\n", current_timestamp(), philosopher->id, status);
		pthread_mutex_unlock(&philosopher->params->output_mutex);
	}
	pthread_mutex_unlock(&philosopher->params->meal_mutex);
}

void	choose_fork(t_philosopher *philosopher)
{
	if (philosopher->id % 2 != 0)
	{
		pthread_mutex_lock(&philosopher->left_fork->mutex);
		log_status(philosopher, "has taken a fork");
		pthread_mutex_lock(&philosopher->right_fork->mutex);
		log_status(philosopher, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(&philosopher->right_fork->mutex);
		log_status(philosopher, "has taken a fork");
		pthread_mutex_lock(&philosopher->left_fork->mutex);
		log_status(philosopher, "has taken a fork");
	}
}

void	unlock_fork(t_philosopher *philosopher)
{
	if (philosopher->id % 2 != 0)
	{
		pthread_mutex_unlock(&philosopher->right_fork->mutex);
		pthread_mutex_unlock(&philosopher->left_fork->mutex);
	}
	else
	{
		pthread_mutex_unlock(&philosopher->left_fork->mutex);
		pthread_mutex_unlock(&philosopher->right_fork->mutex);
	}
}

void	the_loop(t_philosopher *philosopher, t_params *params)
{
	while (1)
	{
		pthread_mutex_lock(&params->meal_mutex);
		if (!params->simulation_running)
		{
			pthread_mutex_unlock(&params->meal_mutex);
			break ;
		}
		pthread_mutex_unlock(&params->meal_mutex);
		log_status(philosopher, "is thinking");
		usleep(1000);
		choose_fork(philosopher);
		log_status(philosopher, "is eating");
		pthread_mutex_lock(&params->meal_mutex);
		philosopher->last_meal_time = current_timestamp();
		philosopher->meals_eaten++;
		pthread_mutex_unlock(&params->meal_mutex);
		usleep(params->time_to_eat * 1000);
		unlock_fork(philosopher);
		log_status(philosopher, "is sleeping");
		usleep(params->time_to_sleep * 1000);
	}
}

void	ft_case_one(t_params *params)
{
	t_philosopher	*philo;

	philo = &params->philosophers[0];
	log_status(philo, "is thinking");
	usleep(1000);
	log_status(philo, "has taken a fork");
	usleep(params->time_to_die * 1000);
	log_status(philo, "died");
}
