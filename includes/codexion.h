/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdedieu <fdedieu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 07:18:56 by fdedieu           #+#    #+#             */
/*   Updated: 2026/06/04 18:15:49 by fdedieu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

// ----------LES LIBRAIRIES----------
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <pthread.h>
# include <sys/time.h>
# include <stdbool.h>
# include <string.h>

// ----------LES STRUCTURES----------
typedef struct s_coder
{
	int					id;
	pthread_t			thread;
	long				last_compile;
	int					compile_count;

	struct s_dongle		*left;
	struct s_dongle		*right;

	struct s_dongle		*first;
	struct s_dongle		*second;

	bool				first_locked;
	bool				second_locked;

	struct s_simulation	*sim;
	pthread_mutex_t		state_mutex;
}	t_coder;

typedef struct s_request
{
	t_coder	*coder;
	long	deadline;
	long	timestamp;
}	t_request;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;

	int				available;
	long			last_release;

	t_request		*queue;
	int				queue_size;
}	t_dongle;

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef struct s_simulation
{
	int				number_of_coders;
	long			start_time;
	int				stop;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				compiles_require;
	int				dongle_cooldown;

	pthread_mutex_t	log_mutex;
	pthread_mutex_t	stop_mutex;
	pthread_t		monitor_thread;

	t_coder			*coders;
	t_dongle		*dongles;
	t_scheduler		scheduler;
}	t_simulation;

// ----------LES PROTOTYPES-----------

// action.c
void			precise_sleep(long time, t_simulation *sim);
void			compile(t_coder *coder);
void			debug(t_coder *coder);
void			refactor(t_coder *coder);

// cleanup.c
void			destroy_mutexes(t_simulation *sim);
void			free_simulation(t_simulation *sim);

// dongles.c
void			get_dongles_order(t_coder *coder);
void			take_dongles(t_coder *coder);
void			release_dongles(t_coder *coder);

// heap_push.c
bool			request_has_priority(t_request *a, t_request *b,
					t_simulation *sim);
void			heap_push(t_dongle *dongle, t_request req, t_simulation *sim);

// heap_remove.c
void			heap_remove(t_dongle *dongle, t_coder *coder,
					t_simulation *sim);

// init.c
t_simulation	*init_sim(char *argv[]);
void			init_coders(t_simulation *sim);
void			init_dongles(t_simulation *sim);

// logging.c
void			log_state(t_coder *coder, char *msg);
void			log_burnout(t_coder *coder, char *msg);

// monitor.c
void			*monitor_routine(void *arg);
int				check_finished(t_simulation *sim);
int				check_burnout(t_simulation *sim);

// parsing.c
int				parsing_args(char *argv[]);
int				check_len(char *argv[]);
int				check_arg(char *arg, int id);
int				check_digit(char *arg);
int				check_positive(int num);

// routine.c
void			*coder_routine(void *arg);

// scheduler.c
void			add_request(t_dongle *dongle, t_request req, t_simulation *sim);
void			remove_request(t_dongle *dongle, t_request *req,
					t_simulation *sim);

// threads.c
int				create_threads(t_simulation *sim);
void			join_threads(t_simulation *sim);

// utils.c
long			get_time_ms(void);
void			define_scheduler(t_simulation *sim, char *arg);
int				simulation_stopped(t_simulation *sim);
void			stop_simulation(t_simulation *sim);
int				ft_isdigit(int c);

#endif