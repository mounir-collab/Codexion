/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manzar <manzar@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 13:14:20 by manzar            #+#    #+#             */
/*   Updated: 2026/05/21 15:46:16 by manzar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_coders(t_sim *sim)
{
	int	i;
	int	N;
	t_dongle *temp; 
	
	i = 0;
	N = sim->args->number_of_coders;
	while (i < sim->args->number_of_coders)
	{
		sim->coders[i].coder_id = i + 1;
		// sim->coders[i].left_dongle = &sim->dongles[(i - 1 + N) % N];
		// sim->coders[i].right_dongle = &sim->dongles[i];
		sim->coders[i].compile_count = 0;
		sim->coders[i].simulation_back = sim;
		sim->coders[i].last_compile_start += 0;
		sim->coders[i].start_time = get_time_ms();
		sim->coders[i].left_dongle = &sim->dongles[i];
		sim->coders[i].right_dongle = &sim->dongles[(i + 1) % sim->args->number_of_coders];
		if (sim->coders[i].left_dongle->dongle_id > sim->coders[i].right_dongle->dongle_id)
		{
			temp = sim->coders[i].left_dongle;
			sim->coders[i].left_dongle = sim->coders[i].right_dongle;
			sim->coders[i].right_dongle = temp;
		}
		i++;
	}
	return (1);
}

int	check_simulation_stop(t_coder *coder)
{
	pthread_mutex_lock(&coder->simulation_back->stop_mutex);
	if (coder->simulation_back->simulation_over == 1)
	{
		pthread_mutex_unlock(&coder->simulation_back->stop_mutex);
        return (1);
	}
	pthread_mutex_unlock(&coder->simulation_back->stop_mutex);
    return (0);
}

int	compile(t_coder *coder)
{
	long	time_to_compile;

	time_to_compile = coder->simulation_back->args->time_to_compile * 1000;
	pthread_mutex_lock(&coder->simulation_back->stop_mutex);
	if (coder->simulation_back->simulation_over == 1)
	{
		pthread_mutex_unlock(&coder->simulation_back->stop_mutex);
		return (0);
	}
	pthread_mutex_unlock(&coder->simulation_back->stop_mutex);
	// print is compiling
	safe_print(& coder->simulation_back->log_mutex , get_time_ms() - coder->start_time , coder->coder_id , "is compiling");
	coder->last_compile_start = get_time_ms();
	usleep(time_to_compile);
	coder->compile_count++;
	return (1);
}
int debug(t_coder *coder){
    pthread_mutex_lock(&coder->simulation_back->stop_mutex);
    if ( coder->simulation_back->simulation_over == 1){
        pthread_mutex_unlock(&coder->simulation_back->stop_mutex);
        return 0;
    }
    pthread_mutex_unlock(&coder->simulation_back->stop_mutex);
    // message of coder is debugging
	safe_print(& coder->simulation_back->log_mutex , get_time_ms() - coder->start_time , coder->coder_id , "is debuging");
    return 1;
}
int refactor(t_coder *coder){
    pthread_mutex_lock(&coder->simulation_back->stop_mutex);
    if ( coder->simulation_back->simulation_over == 1){
        pthread_mutex_unlock(&coder->simulation_back->stop_mutex);
        return 0;
    }
    pthread_mutex_unlock(&coder->simulation_back->stop_mutex);
    // message of refactoring 
    return 1;
}
// void *coder_routine(void *arg) {

//     // t_dongle * dong = (t_dongle *) arg;
//     t_coder * coder = (t_coder *) arg;

//     // printf(" coder [%d] dkhl \n" , coder->coder_id);

//     pthread_mutex_lock( & coder->simulation_back->stop_mutex);

//     take_dongle(coder->right_dongle , coder->simulation_back);
//     // pthread_mutex_lock(&coder->right_dongle->mutex);

//     printf("coder [%d] : Taking a dongle [%d]\n" , coder->coder_id ,coder->right_dongle->dongle_id);

//     sleep(1);

//     // pthread_mutex_unlock( & coder->right_dongle->mutex);

//     take_dongle(coder->left_dongle , coder->simulation_back);
//     // pthread_mutex_lock(&coder->left_dongle->mutex);

//     // long start = get_time_ms();
//     printf("coder [%d] : Taking a dongle [%d]\n" , coder->coder_id ,coder->left_dongle->dongle_id);

//     printf("coder [%d] is compiling... \n" , coder->coder_id);

//     // usleep(coder->simulation_back->args->time_to_compile);
//     // long end = get_time_ms();

//     // coder->last_compile_start+= (end - start);

//     // release_dongle(coder ->right_dongle);
//     // release_dongle(coder -> left_dongle);
//     pthread_mutex_unlock( & coder ->right_dongle->mutex);
//     pthread_mutex_unlock( & coder ->left_dongle->mutex);
//     pthread_mutex_unlock( & coder->simulation_back->stop_mutex);

//     return (NULL);
// }

void	*coder_routine(void *arg){
	t_coder	*coder;

	coder = (t_coder *)arg;
	long start_time ;
	start_time = get_time_ms();
	// printf("hello world\n");
	while (1)
	{
		// printf("hello as\n");
		// check coder if reach the number of compile count
		if (check_simulation_stop(coder) == 1)
			break ;
		// request dongles
		// printf("hello wayli\n");
		request_dongles(coder);
		printf("hello world\n");
		// compile
		// printf("hays");
		if ( compile(coder) == 0)
			return NULL;
		// release both dongles of the coder
		// printf("hello kandn\n");
		release_dongle(coder);
		// debug
        if ( debug(coder) == 0 )
			return NULL;
		// refactor
        if ( refactor(coder) == 0 )
			return NULL;
	}
	return (NULL);
}

void safe_print(pthread_mutex_t *log_mutex , long time , int id , char *message){
	pthread_mutex_lock(log_mutex);
	printf("%ld %d %s",time , id , message);
	pthread_mutex_unlock(log_mutex);
}