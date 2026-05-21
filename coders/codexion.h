/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manzar <manzar@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 17:45:35 by manzar            #+#    #+#             */
/*   Updated: 2026/05/21 13:28:34 by manzar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <sys/types.h>
# include <unistd.h>

# define MAX_INT 2147483647
# define MAX_LONG 9223372036854775807

typedef struct s_sim	t_sim;
typedef struct s_coder	t_coder;
typedef struct s_dongle	t_dongle;
typedef struct s_args	t_args;
typedef struct s_queue t_queue ;
typedef struct s_min_heap t_min_heap ;
typedef struct s_request t_request ;

typedef struct s_request {
	int coder_id ;
	long request_time ;
	long deadline ;
	
}t_request;

typedef struct p_queue {
	t_request * requests ;
	int capacity ;
	int size ;
	// add a mutex here
	pthread_mutex_t pq_mutex;
	// also a cond variable here
	pthread_cond_t cond_var;
}   t_p_queue ;


typedef struct s_args
{
	int					number_of_coders;
	long				time_to_burnout;
	long				time_to_compile;
	long				time_to_debug;
	long				time_to_refactor;
	int					number_of_compiles_required;
	long				dongle_cooldown;
	int					scheduler; // 0 for fifo, 1 for edf
	
}						t_args;

typedef struct s_dongle
{
	int					dongle_id;

	pthread_mutex_t		mutex;
	long				dongle_cooldown;

	long				available_at;

	int					is_free;

}						t_dongle;

typedef struct s_coder
{
	int					coder_id;

	t_dongle			*right_dongle;
	t_dongle			*left_dongle;

	pthread_t			thread;

	int					compile_count;
	long				last_compile_start;
	long 				start_time;
	t_sim				*simulation_back;

}						t_coder;

typedef struct s_sim
{
	t_args				*args;
	t_coder				*coders;
	t_dongle			*dongles;
	pthread_mutex_t		log_mutex;
	pthread_mutex_t		stop_mutex;
	int					simulation_over;
	// long				start_time;
	pthread_t			monitor;
	t_p_queue 			*queue ;
}						t_sim;


// typedef struct s_queue {
// 	t_dongle *buff ;
// 	int capacity ;
// 	int size ;
// }t_queue ;

// typedef struct s_min_heap {
// 	t_coder buff[2] ;
// }t_min_heap ;

// typedef struct s_pqueue_entry
// {
//     int     coder_id;
//     long    key;  // arrival time FIFO or deadline EDF
// }   t_pqueue_entry;

// typedef struct s_pqueue
// {
//     t_pqueue_entry  *entries;   // heap array
//     int             size;
//     int             capacity;
// }   t_pqueue;

int						is_int(char *str);
int						ft_atoi(char *str, unsigned long int Overflow_area);
int						validate_arg1(char *str);
int						validate_time_args(char *arg1, char *arg2, char *arg3,
							char *arg4);
int						validate_compiles(char *str);
int						validate_dongle_cooldown(char *str);
int						validate_scheduler(char *str);
int						ft_parse_args(char **argv, int argc, t_args *args);
long int				get_time_ms(void);
int						init_coders(t_sim *sim);
int						init_dongles(t_sim *sim);
void					*monitor_routine(void *arg);
void					*coder_routine(void *arg);
// int						take_dongle(t_dongle *dongle , t_sim *sim);
int	take_dongles(t_coder *coder);
int						init_stimulation(t_sim *sim, t_args *args);
int						launch_simulation(t_sim *sim);
void					release_dongle(t_coder * coder);
void 					pq_insert(t_p_queue *pq , t_request *request , int scheduler );
t_request 				*pq_extract(t_p_queue *pq );
void 					safe_print(pthread_mutex_t *log_mutex , long time , int id , char *message);
int						request_dongles(t_coder *coder);
#endif
