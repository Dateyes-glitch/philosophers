/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kforfoli <kforfoli@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/23 16:44:45 by kforfoli          #+#    #+#             */
/*   Updated: 2024/12/26 17:09:15 by kforfoli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_fork
{
	int				id;
	pthread_mutex_t	mutex;
}					t_fork;

typedef struct s_philosopher
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	t_fork			*left_fork;
	t_fork			*right_fork;
	pthread_t		thread;
	struct s_params	*params;
}					t_philosopher;

typedef struct s_params
{
	int				num_philosophers;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				num_meals;
	t_fork			*forks;
	t_philosopher	*philosophers;
	pthread_mutex_t	output_mutex;
	pthread_mutex_t	meal_mutex;
	int				simulation_running;
}					t_params;

void				*lifecycle(void *arg);
void				init_philosophers(t_params *params);
int					ft_printf(const char *f, ...);
int					ft_atoi(const char *str);
void				destroy_mutex(t_params params);
void				thread_func(t_params params);
int					ft_error_msg(int argc, char **argv);
void				init_params(t_params *params, char **argv, int argc);
long				current_timestamp(void);
void				log_status(t_philosopher *philosopher, char *status);
void				choose_fork(t_philosopher *philosopher);
void				unlock_fork(t_philosopher *philosopher);
void				the_loop(t_philosopher *philosopher, t_params *params);
void				ft_case_one(t_params *params);

#endif
