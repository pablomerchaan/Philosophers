#include "philo.h"

void	cleanup(t_rules *rules)
{
	int	i;

	i = 0;
	if (!rules)
		return ;
	if (rules->forks)
	{
		while (i < rules->nb_philos)
		{
			pthread_mutex_destroy(&rules->forks[i]);
			i++;
		}
		free (rules->forks);
	}
	pthread_mutex_destroy(&rules->print_lock);
	pthread_mutex_destroy(&rules->meal_lock);
	if (rules->philos)
		free(rules->philos);
}

void	one_philo(t_philo *philo, t_rules *rules)
{
		pthread_mutex_lock(philo->left_fork);
    print_action(rules, philo->id, "has taken a fork");
    precise_usleep(rules->time_to_die, rules);
    print_action(rules, philo->id, "died");
    rules->end_simulation = 1;
    pthread_mutex_unlock(philo->left_fork);
}

void precise_usleep(long long time_ms, t_rules *rules)
{
    long long start = get_time_ms();
    while ((get_time_ms() - start) < time_ms)
		{
      usleep(500);
			if (rules->end_simulation)
        break;
		}
}

void print_action(t_rules *rules, int id, char *action)
{
    pthread_mutex_lock(&rules->print_lock);
    if (!rules->end_simulation)
        printf("%lld %d %s\n", get_time_ms() - rules->start_time, id, action);
    pthread_mutex_unlock(&rules->print_lock);
}

int	main(int argc, char **argv)
{
	t_rules rules;

	if (parsing_args(argc, argv, &rules) != 0)
		return (print_error("Invalid arguments"));
	if (init_all(&rules) != 0)
		return (print_error("Initiation failed"));
	if (start_sim(&rules))
		return (print_error("Simulation failed"));
	cleanup(&rules);
	return (0);
}
