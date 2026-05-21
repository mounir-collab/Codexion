/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manzar <manzar@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 13:28:37 by manzar            #+#    #+#             */
/*   Updated: 2026/05/19 11:25:53 by manzar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// void    *monitor_routine(void *arg){
//     int i ;

//     i = 0;

//     t_sim * sim = (t_sim *) arg ;
//     while ( 1 ) {
//         if ( sim->coders[i
	// % sim->args->number_of_coders].last_compile_start > sim->args->time_to_burnout ){
//             printf("the simulation is over !!! the coder
	// %d is burned out\n" , sim->coders[i].coder_id);
//             exit(1);
//         }
//         i++;
//     }
// }

int	check_coders_compile(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->args->number_of_coders)
	{
		
        if (sim->coders[i].compile_count < sim->args->number_of_compiles_required)
			return (0);
		i++;
	}
	return (1);
}

int check_coders_burnout(t_sim *sim){
    int i ;
    i = 0;
    
    while ( i < sim->args->number_of_coders ){
        
        if (sim->coders[i].last_compile_start > sim->args->time_to_compile
			+ sim->args->time_to_burnout)
		{
			// print the coder is burned out
			return (1);
		}
        i++;
    }
    return 0 ;
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	while (1)
	{
		// check coder burnout and number of compiles

        if ( check_coders_burnout(sim) ){
            pthread_mutex_lock(&sim->stop_mutex);
			sim->simulation_over = 1;
			pthread_mutex_unlock(&sim->stop_mutex);
			return (NULL);
        }

		if (check_coders_compile(sim))
		{
			pthread_mutex_lock(&sim->stop_mutex);
			sim->simulation_over= 1;
			pthread_mutex_unlock(&sim->stop_mutex);
			return (NULL);
		}
	}
    return NULL; // why
}
