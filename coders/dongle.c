/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manzar <manzar@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 13:15:41 by manzar            #+#    #+#             */
/*   Updated: 2026/05/21 17:57:28 by manzar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	// printf("hey coders count : %d \n" , sim->args->number_of_coders);
	while (i < sim->args->number_of_coders)
	{
		sim->dongles[i].dongle_id = i;
		// pthread_mutex_lock( & sim->log_mutex);
		// flockfile(stdout);
		// printf("%d      " , sim->dongles[i].dongle_id);
		// fflush(stdout);
		// funlockfile(stdout);
		// pthread_mutex_unlock(& sim->log_mutex);
		sim->dongles[i].dongle_cooldown = sim->args->dongle_cooldown;
		pthread_mutex_init(&sim->dongles[i].mutex, NULL);
		sim->dongles[i].available_at = get_time_ms();
		sim->dongles[i].is_free = 1;
		// sim->dongles[i].queue
		i++;
	}
	// printf("\n");
	return (1);
}

// int take_dongle(t_dongle * dongle , t_sim * sim) {

//     if ( dongle->is_free == 1) {
//         if ( get_time_ms() >= dongle->available_at ) {
//             pthread_mutex_lock(& dongle->mutex);
//             dongle->is_free = 0 ;
//         }
//     }
//     // else i should append to the queue ;
//     sim ->queue->buff[sim->queue->size] = *dongle ;

//     sleep(1);

//     // return (1);

// }

int is_simulation_over(t_sim *sim){
    pthread_mutex_lock(& sim->stop_mutex);
    if ( sim->simulation_over == 1 ){
        pthread_mutex_unlock(& sim->stop_mutex);
        return 1 ;
    }
    pthread_mutex_unlock(& sim->stop_mutex);
    return 0 ;
}

int	take_dongles(t_coder *coder)
{	
	long pv;
	
	while (1)
	{
        if ( is_simulation_over(coder->simulation_back) )
            return 0;
		pthread_mutex_lock(&coder->right_dongle->mutex);
		if (coder->right_dongle->is_free == 1
			&& coder->right_dongle->available_at <= get_time_ms())
		{
			pv = get_time_ms();
			pthread_mutex_lock(&coder->left_dongle->mutex);
			if (coder->left_dongle->is_free == 1
				&& coder->left_dongle->available_at <= get_time_ms())
			{
                coder->right_dongle->is_free = 0;
                coder->left_dongle->is_free = 0;
				safe_print(& coder->simulation_back->log_mutex , pv , coder->coder_id , " has taken a dongle");
				safe_print(& coder->simulation_back->log_mutex , get_time_ms() - coder->start_time , coder ->coder_id , " has taken a dongle");
                pthread_mutex_unlock(&coder->right_dongle->mutex);
                pthread_mutex_unlock(&coder->left_dongle->mutex);
                return 1 ;
			}
            pthread_mutex_unlock(& coder->left_dongle->mutex);
		}
		pthread_mutex_unlock(&coder->right_dongle->mutex);
        usleep(500); // why
	}
    return 0; // why 
}

int	request_dongles(t_coder *coder)
{
	t_request	req;
	// printf("gooo\n");
	// lock mutex of queue
	// printf("%d\n",coder->simulation_back->queue->capacity);
	pthread_mutex_lock(&coder->simulation_back->queue->pq_mutex);
	
	// printf("as\n");
	req.coder_id = coder->coder_id;
	// printf("gooo\n");
	req.request_time = get_time_ms();
	req.deadline = coder->last_compile_start + coder->simulation_back->args->time_to_burnout;
	// printf("%d\n" , coder->simulation_back->args->scheduler);
	pq_insert(coder->simulation_back->queue, &req, coder->simulation_back->args->scheduler);
	while (coder->simulation_back->queue->requests[0].coder_id  != coder->coder_id)
	{
		// wait
	// printf("gooo\n");

		pthread_cond_wait(& coder->simulation_back->queue->cond_var , & coder->simulation_back->queue->pq_mutex);
	}
    // extract the prioritaire
	pq_extract(coder->simulation_back->queue);
	// brodcast all the other waiters
	pthread_cond_broadcast(& coder->simulation_back->queue->cond_var);
	// unlock mutex of queue
	pthread_mutex_unlock(&coder->simulation_back->queue->pq_mutex);
	// aquerir two dongles
	if ( !take_dongles(coder) )
		return 0;
	// write the message of dongle is taked
	return 1;
}

void	release_dongle(t_coder * coder)
{
	if (!coder->left_dongle->is_free)
	{
		pthread_mutex_lock(& coder->left_dongle->mutex);
		coder->left_dongle->is_free = 1;
		coder->left_dongle->available_at += coder->left_dongle->dongle_cooldown;
		pthread_mutex_unlock(& coder->left_dongle->mutex);
	}
	
	if (!coder->right_dongle->is_free)
	{
		pthread_mutex_lock(& coder->right_dongle->mutex);
		coder->right_dongle->is_free = 1;
		coder->right_dongle->available_at += coder->right_dongle->dongle_cooldown;
		pthread_mutex_unlock(& coder->right_dongle->mutex);
	}
}
