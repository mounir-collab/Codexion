
#include <sys/time.h>
#include <stdio.h>
#include <unistd.h>
// #define _GNU_SOURCE
#include <pthread.h>
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER ;

#define BIG 100000000UL
#define current get_current_task()

// void * my_turn( void *arg ){
//     int *iptr = (int *) arg;

//     for (int i = 0 ; i <= 5 ; i++ ) {
//         printf("Myturn %d : inc : %d \n " , i , (*iptr)++);
//         sleep(1);
        
//     }
//     return NULL;
// }

// void your_turn(){

//     for  (int i = 0 ; i <= 1 ; i++)
//     {
//         printf("Your turn %d \n" , i);
//         sleep(1);
//     }
    
// }

// void *calculate_result_1(void *a){

//     // * (int *) a = *(int *) a  + 1;
//     int *res = (int *) a;
//     pthread_mutex_lock(&lock);
//     for ( int i = 0 ; i<= 5 ; i++){
            
//         *res += 1;
        
//         printf("thread 1 : %d\n",*res);
//         // sleep(1);
        
//     }
//     pthread_mutex_unlock(&lock);
    
//     return NULL;
// }

// void * calculate_result2(void *b){
//     // *b +=  1;
//     pthread_mutex_lock(&lock);
//     for ( int i = 0 ; i <= 5 ; i++){
        
//         * (int *) b = * (int *) b + 1;
        
//         printf("thread 2 : %d\n", *(int *)b);
//     }
//     pthread_mutex_unlock(&lock);
//     return NULL;

// }

void *just_test(void *a ){
    int *counter = (int *) a;
    for ( unsigned int i = 0 ; i < BIG ; i++){
        // printf("%d\n", *counter);
        // pthread_mutex_lock(&lock);
        (*counter)++;
        // pthread_mutex_unlock(&lock);
    }
    return NULL;
}
int main() {
    // // int *a ;
    // int b = 0;
    // // // a = &b;
    // // // printf("hell");
    // pthread_t new_thread ;
    // pthread_attr_t attr ;

    // pthread_attr_init(&attr);

    // pthread_attr_setstacksize(&attr ,512 * 1024);
    // // pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    // // // pthread_create(&new_thread , NULL , my_turn , a);
    // // // // my_turn();
    // // // // void *(*start_routine)(void *)
    // // // your_turn();
    // // // pthread_join(new_thread , NULL);
    // // // // sleep(5);

    // // // pthread_t new_thread ;
    // // // pthread_t t1 ;
    
    // // // pthread_create(&new_thread , NULL , calculate_result_1 , &b);
    // // // pthread_create(&t1 , NULL , calculate_result2 , &b);
    // // // sleep(3);
    // // // calculate_result(&b);
    // // // printf("%d\n",b);

    // // pthread_create(&new_thread , NULL , just_test , &b);
    // // just_test(&b);
    // // // just_test(&b);

    // // pthread_join(new_thread , NULL);
    // // // pthread_join(t1 , NULL);
    // // struct task_struct *p = current;

    // pthread_create(&new_thread , &attr , just_test , &b);
    // // just_test(&b);
    // // pthread_attr_init(3);
    
    // pthread_join(new_thread , NULL);
    printf("process id : %d\n" , getpid());
    while (1)
    {
        /* code */
    }
    
    // // printf("%d\n");
    // printf("%d\n",b);
    // // printf("%d\n",pthread_getattr_np(pthread_self(), &attr)); //— get its own attributes (stack size,
    // pthread_attr_destroy(&attr);

    // struct timeval tv ;
    
    // gettimeofday(&tv , NULL);
    // long int in_sec = tv.tv_sec
    // long int in_min = in_sec / 60 ;
    // long int in_hour = in_min / 60 ;
    // long int in_day = in_hour / 24 ;
    // long int in_month = in_day / 30 ;
    // long int in_years = in_month / 12;
    // printf("%ld\n" , in_sec);
    // printf("%ld\n" , in_min);
    // printf("%ld\n" , in_hour);
    // printf("%ld\n" , in_day);
    // printf("%ld\n" , in_month);
    // printf("%ld\n" , in_years);



    return 0;
}
