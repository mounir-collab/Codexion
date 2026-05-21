
#include <pthread.h>
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>

int fuel = 0 ;
pthread_mutex_t FuelMutex ;
pthread_mutex_t print_mutex ;
pthread_cond_t Cond_mutex ;



void * fueling(void *arg ) {
    for ( int i = 0 ; i < 4 ; i ++ ){
    printf("fueling ...\n");
    pthread_mutex_lock(&FuelMutex);
    fuel += 50 ;
    pthread_mutex_unlock(&FuelMutex);
    pthread_cond_broadcast(&Cond_mutex);
    sleep(1); 
    pthread_mutex_lock(&print_mutex);
    printf("Now fuel : %d \n" , fuel);
    pthread_mutex_unlock(&print_mutex);
    }
}

void * car ( void * arg ) {
    int *num_car = (int *) arg;


    pthread_mutex_lock(&FuelMutex);
    while ( fuel < 40 ){
        // pthread_mutex_lock(&print_mutex);
        printf("Now fueling car [%d] waiting....\n" , *num_car);
        // pthread_mutex_unlock(&print_mutex);
        pthread_cond_wait(&Cond_mutex , &FuelMutex);
        // mutex unlock ()
        // wait signal 
        // lock ()
    }
    fuel -= 40 ;
    pthread_mutex_unlock(&FuelMutex);
    // pthread_mutex_lock(&print_mutex);
    printf("now car-fuel [%d] is : %d \n" , *num_car ,fuel);
    // pthread_mutex_unlock(&print_mutex);
}




int main() {

    pthread_t fueler_thread ;
    pthread_t my_car_thread ;

    pthread_t threads[5];

    int ids[5] ;
    pthread_mutex_init(&FuelMutex , NULL);
    pthread_mutex_init(&print_mutex , NULL);
    pthread_cond_init(&Cond_mutex , NULL);
    for ( int i = 0 ; i < 5 ; i++ ){

        ids[i] = i;

        if ( i == 4)
            pthread_create(&threads[i] , NULL , fueling , NULL );
        else 
            pthread_create(&threads[i] , NULL , car , &ids[i]);
    }

    for ( int i = 0 ; i < 5 ; i++ ){
        pthread_join(threads[i] , NULL);
    }
    // pthread_join(fueler_thread , NULL );
    // pthread_join(my_car_thread , NULL);

    return 0;


}