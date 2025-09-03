#include "philo.h"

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
