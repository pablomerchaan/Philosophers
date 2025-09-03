#include "philo.h"

void precise_usleep(long long time_ms)
{
    long long start = get_time_ms();
    while ((get_time_ms() - start) < time_ms)
        usleep(500);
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
	rules.end_simulation = 0;
	return (0);
}
