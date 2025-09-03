#include "philo.h"

void philo_eat(t_philo *philo)
{
    pthread_mutex_lock(philo->left_fork);
    print_action(philo->rules, philo->id, "has taken a fork");
    pthread_mutex_lock(philo->right_fork);
    print_action(philo->rules, philo->id, "has taken a fork");
    pthread_mutex_lock(&philo->rules->meal_lock);
    philo->last_meal = get_time_ms();
    philo->meals_eaten++;
    pthread_mutex_unlock(&philo->rules->meal_lock);
    print_action(philo->rules, philo->id, "is eating");
    precise_usleep(philo->rules->time_to_eat, philo->rules);
    pthread_mutex_unlock(philo->right_fork);
    pthread_mutex_unlock(philo->left_fork);
}

void *routine(void *arg)
{
    t_philo *philo;
    t_rules *rules;

		philo = (t_philo *)arg;
		rules = philo->rules;
		if (philo->rules->nb_philos == 1)
		{
			one_philo(philo, rules);
			return (NULL);
		}
    if (philo->id % 2 == 0)
        usleep(1000);
    while (!rules->end_simulation)
    {
        print_action(rules, philo->id, "is thinking");
        philo_eat(philo);
        print_action(rules, philo->id, "is sleeping");
        precise_usleep(rules->time_to_sleep, rules);
    }
    return (NULL);
}

int	check_must_eat(t_rules *rules)
{
	int	i;
	int	j;

	j = 0;
	i = 0;
	if (rules->must_eat < 0)
		return (0);
	while (i < rules->nb_philos)
	{
		if (rules->philos[i].meals_eaten >= rules->must_eat)
			j++;
		i++;
	}
	if (i == j)
		return (1);
	return (0);
}

void	run_sim(t_rules *rules)
{
	int	i;

	while (!rules->end_simulation)
	{
		i = 0;
		while (i < rules->nb_philos && !rules->end_simulation)
		{
			pthread_mutex_lock(&rules->meal_lock);
			if (get_time_ms() - rules->philos[i].last_meal > rules->time_to_die)
			{
				print_action(rules, rules->philos[i].id, "died");
				rules->end_simulation = 1;
				pthread_mutex_unlock(&rules->meal_lock);
				return ;
			}
			if (check_must_eat(rules) != 0)
				rules->end_simulation = 1;
			pthread_mutex_unlock(&rules->meal_lock);
			i++;
		}
		usleep(500);
	}
}

int	start_sim(t_rules *rules)
{
	int	i;

	i = 0;
	if (!rules->philos || !rules->forks ||
			rules->nb_philos <= 0)
		return (1);
	rules->start_time = get_time_ms();
	while (i < rules->nb_philos)
	{
		if (pthread_create(&rules->philos[i].thread,
					NULL, routine, &rules->philos[i]) != 0)
				return (print_error("pthead_create failed"));
		i++;
	}
	run_sim(rules);
	i = 0;
	while (i < rules->nb_philos)
	{
		pthread_join(rules->philos[i].thread, NULL);
		i++;
	}
	return (0);
}
