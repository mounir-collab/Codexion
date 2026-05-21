/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manzar <manzar@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 09:31:32 by manzar            #+#    #+#             */
/*   Updated: 2026/05/21 14:30:32 by manzar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// int init_p_queue(t_queue * pq , int num_dong) {
	
// 	pq->buff = malloc(sizeof(t_dongle ) * num_dong);
// 	if (!pq->buff)
// 		return 0;
// 	pq->size = 0;

// 	return 1;
// }

int init_pq(t_p_queue **queue , int num_coders ) {
	t_p_queue q ;
	*queue = &q;
	(*queue)->requests = malloc(sizeof(t_request) * num_coders);
	// queue->requests = malloc(sizeof(t_request) * num_coders);
	if ( !(*queue)->requests ){
		return 0;
	}
	
	(*queue)->capacity = num_coders ;
	(*queue)->size = 0;
	
	pthread_mutex_init(& ((*queue)->pq_mutex) , NULL);
	pthread_cond_init(& ((*queue)->cond_var) , NULL);
	
	// *queue = &q;
	// printf("%d\n" , queue->capacity);
	// printf("good job\n");
	return 1;
}

int	init_stimulation(t_sim *sim, t_args *args)
{
	sim->args = args;
	// sim->start_time = get_time_ms();
	sim->simulation_over = 0;
	// printf("sim = %d\n\n", sim->simulation_over);
	
	// printf("number of coders: %d\n", sim->args->number_of_coders);
	sim->coders = malloc(sizeof(t_coder) * (args->number_of_coders));
	if (!sim->coders)
		return (-1);
	
	sim->dongles = malloc(sizeof(t_dongle) * (args->number_of_coders));
	if (!sim->dongles)
		return (-1);
		
	if (pthread_mutex_init(&sim->log_mutex, NULL) != 0)
		return (-1);
	if (pthread_mutex_init(&sim->stop_mutex, NULL) != 0)
		return (-1);
		
	if (!init_dongles(sim))
		return (-1);
	// printf("%d\n" ,1 );
	if (!init_coders(sim))
		return (-1);
	// printf("good job\n");
	if (!init_pq(&sim->queue , sim->args->number_of_coders)){
		printf("wayli\n");
		return (-1);
	}
	// printf("phhhh\n");
}


int launch_simulation(t_sim *sim){
   int i;
   i = 0;

   while ( i < sim->args->number_of_coders ){
      if ( pthread_create(& sim->coders[i].thread , NULL , &coder_routine , & sim->coders[i]) )
	  	return 0;
      i++;
   }
   pthread_create(& sim->monitor , NULL , &monitor_routine , sim);
   return 1;
}


int cleanup_simulation(t_sim *sim){

   return 1;
}

