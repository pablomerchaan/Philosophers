#include "philo.h"

static int ft_atoi_positive(const char *str)
{
    long num = 0;
    int i = 0;

    while (str[i] >= '0' && str[i] <= '9')
    {
        num = num * 10 + (str[i] - '0');
        if (num > 2147483647) // control overflow int
            return (-1);
        i++;
    }
    if (str[i] != '\0') // carácter no numérico
        return (-1);
    return ((int)num);
}

int parsing_args(int argc, char **argv, t_rules *rules)
{
   if (argc != 5 && argc != 6)
        return (1);

    rules->nb_philos = ft_atoi_positive(argv[1]);
    rules->time_to_die = ft_atoi_positive(argv[2]);
    rules->time_to_eat = ft_atoi_positive(argv[3]);
    rules->time_to_sleep = ft_atoi_positive(argv[4]);
    rules->must_eat = (argc == 6) ? ft_atoi_positive(argv[5]) : -1;

    if (rules->nb_philos <= 0 || rules->time_to_die <= 0
        || rules->time_to_eat <= 0 || rules->time_to_sleep <= 0
        || (argc == 6 && rules->must_eat <= 0))
        return (1);

    rules->end_simulation = 0;
    return (0);
}

int print_error(const char *msg)
{
    int i = 0;

    while (msg[i])
        i++;
    write(2, "Error: ", 7);
    write(2, msg, i);
    write(2, "\n", 1);
		return (1);
}
