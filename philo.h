#ifndef PHILO_H
#define PHILO_H

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

typedef struct s_philo
{
    int             id;
    pthread_t       thread;
    long long       last_meal;
    int             meals_eaten;
    pthread_mutex_t *left_fork;
    pthread_mutex_t *right_fork;
    struct s_rules  *rules;   // acceso a la "mesa" (reglas + demás)
}   t_philo;

typedef struct s_rules
{
    int             nb_philos;
    int             time_to_die;
    int             time_to_eat;
    int             time_to_sleep;
    int             must_eat;
    int             end_simulation;
    long long       start_time;

		pthread_mutex_t *forks;
    pthread_mutex_t print_lock;
    pthread_mutex_t meal_lock;

		t_philo					*philos;
} t_rules;


long long get_time_ms(void);
int				parsing_args(int argc, char **argv, t_rules *rules);
int				print_error(const char *msg);
int				init_all(t_rules *rules);
int				init_forks(t_rules *rules);
int				init_philos(t_rules *rules);
int				start_sim(t_rules *rules);
void			cleanup(t_rules *rules);
void			one_philo(t_philo *philo, t_rules *rules);
void			print_action(t_rules *rules, int id, char *action);
void			precise_usleep(long long time_ms, t_rules *rules);
void      *philo_routine(void *arg);
void			philo_eat(t_philo *philo);

#endif
