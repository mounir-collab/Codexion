/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manzar <manzar@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 17:43:20 by manzar            #+#    #+#             */
/*   Updated: 2026/05/21 14:34:31 by manzar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void print_error_messages(){
	printf("Error: invalid arguments\n");
	printf("Usage: ./codexion [number_of_coders] [time_to_burnout] [time_to_compile]\n");
	printf("                  [time_to_debug] [time_to_refactor] [number_of_compiles_required]\n");
	printf("                  [dongle_cooldown] [scheduler]\n");
	printf("  number_of_coders          : number of coders and dongles (> 0)\n");
	printf("  time_to_burnout           : time in ms before burnout (> 0)\n");
	printf("  time_to_compile           : time in ms to compile (> 0)\n");
	printf("  time_to_debug             : time in ms to debug (> 0)\n");
	printf("  time_to_refactor          : time in ms to refactor (> 0)\n");
	printf("  number_of_compiles_required: number of compiles before stopping (> 0)\n");
	printf("  dongle_cooldown           : cooldown in ms after dongle release (>= 0)\n");
	printf("  scheduler                 : fifo or edf\n");
}


int	main(int argc, char **argv){
	t_args arguments ;
	t_sim sim;
	
	if (ft_parse_args(argv + 1, argc - 1 , &arguments ) != 0)
	{
		// printf("all is good\n");
		// printf("%d\n",arguments.scheduler);
		if (init_stimulation(&sim , &arguments) == -1)
			{
				printf("error bro init\n");
				return 1;
			}

		// for ( int i = 0 ; i < 4 ; i++ ) {
		// 	// pthread_mutex_lock(& sim.log_mutex);
		// 	printf("%d 	 " , sim.dongles[i].dongle_id);
		// 	// pthread_mutex_unlock(& sim.log_mutex);
			
		// }
		// printf("\n");

		// printf("number of coders: %d\n", sim.args->number_of_coders);

		
		if ( launch_simulation(&sim) == 0){
			printf("error");
			return 1;
		}
		for ( int i = 0 ; i <= sim.args->number_of_coders ; i++){
			pthread_join( sim.coders[i].thread ,  NULL);
		}

		// sleep(2);
		// argv[8] = "scheduler" ;
		// printf("%s\n",argv[8]);
		exit(0);
	}
	print_error_messages();
	// printf("no");
	return 1;
}