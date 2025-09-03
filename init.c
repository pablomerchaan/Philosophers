#include "philo.h"

long long get_time_ms(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000));
}

int init_rules(t_rules *rules)
{
    rules->end_simulation = 0;
    rules->start_time = get_time_ms();
    rules->forks = malloc(sizeof(pthread_mutex_t) * rules->nb_philos);
    if (!rules->forks)
        return (print_error("Malloc failed (forks)"));
    rules->philos = malloc(sizeof(t_philo) * rules->nb_philos);
    if (!rules->philos)
        return (print_error("Malloc failed (philos)"));
    if (pthread_mutex_init(&rules->print_lock, NULL) != 0)
        return (print_error("Mutex init failed (print_lock)"));
    return (0);
}

int init_forks(t_rules *rules)
{
    int i = 0;
    while (i < rules->nb_philos)
    {
        if (pthread_mutex_init(&rules->forks[i], NULL) != 0)
            return (print_error("Mutex init failed (fork)"));
        i++;
    }
    return (0);
}

int init_philos(t_rules *rules)
{
    int i = 0;
    while (i < rules->nb_philos)
    {
        rules->philos[i].id = i + 1;
        rules->philos[i].meals_eaten = 0;
        rules->philos[i].last_meal = rules->start_time;
        rules->philos[i].left_fork = &rules->forks[i];
        rules->philos[i].right_fork = &rules->forks[(i + 1) % rules->nb_philos];
        rules->philos[i].rules = rules;
        i++;
    }
    return (0);
}

int init_all(t_rules *rules)
{
    if (init_rules(rules) != 0)
        return (1);
    if (init_forks(rules) != 0)
        return (1);
    if (init_philos(rules) != 0)
        return (1);
    return (0);
}
