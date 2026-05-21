/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manzar <manzar@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/01 21:12:28 by manzar            #+#    #+#             */
/*   Updated: 2026/05/21 18:21:29 by manzar           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int req_compare(t_request *req_1 , t_request * req_2 , int scheduler ) {
    
    printf("%d\n",scheduler);
    // printf("%ld\n" , req_1->request_time);
    // printf("%ld\n" , req_2->request_time);
    if (scheduler == 0 ){ // fifo
        if ( req_1->request_time < req_2->request_time )
            return 1;
        // else if ( req_1->request_time == req_1->request_time ){ // it was on the correction sheet 
        //     if ( req_1->coder_id > req_2->coder_id )
        //         return 0;
        // }
    }

    else if ( scheduler == 1){ // edf
        if ( req_1->deadline < req_2->deadline )
            return 1;
        // else if ( req_1->deadline == req_2 ->deadline ) { // the same thing for that
        //     if ( req_1->coder_id > req_2 ->coder_id )
        //         return 0;
        // }
    }

    return 0 ; // req_1 > req_2
}

static void req_swap(t_request * req_1 , t_request * req_2 ){
    t_request tmp = *req_1 ;
    *req_1 = *req_2 ;
    *req_2 = tmp ;
}



static void fix_down(t_p_queue *pq  , int index , int scheduler ) {
    
    int left = (2 * index ) + 1 ;
    int right = ( 2 * index ) + 2;
    
    while ( 1 ){
        if ( req_compare(& pq->requests[index] , & pq->requests[left] , scheduler ) == 0 ){
            req_swap(& pq->requests[index] , & pq->requests[left] );
            index = left ;
        }
        else if ( req_compare(& pq->requests[index] , & pq->requests[right] , scheduler ) == 0 ){
            req_swap(& pq->requests[index] , & pq->requests[right] );
            index = right ;
        }
        else {
            break;
        }
        left = (2 * index ) + 1 ;
        right = (2 * index ) + 2 ; 
    }
}


void pq_insert(t_p_queue *pq , t_request *request , int scheduler ){
    
    int parent ;
    int curr ;
    printf("%d\n",scheduler);
    pq->requests[pq->size] = *request ;
    pq->size++;
    curr = pq->size ;
    
    // do a fix_up here ;
    
    printf("curr %d\n",curr);
    while ( curr > 0 ){
        parent = ( curr - 1) / 2 ;
        if ( req_compare(& pq->requests[curr] , & pq->requests[parent] , scheduler ) ){
            req_swap(& pq->requests[curr] ,& pq->requests[parent]);
            curr = parent;
            // printf("%d\n",scheduler);
        }
        else {
            break;
        }
    }
}


t_request * pq_extract(t_p_queue *pq ){
   t_request * root = &pq->requests[0];
   pq->requests[0] = pq->requests[pq->size - 1];
   pq->size--;
   
   // fix_down 
   fix_down(pq , 0 , 0);
   
   return root;
}