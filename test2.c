
#include <stdio.h>
#include <stdlib.h>



typedef struct MAX_HEAP
{
    int *arr;
    int capacity ;
    int size_arr ;


}max_heap;

int left_child(int index ){
    return ( 2 * index + 1);
}

int right_child(int index){
    return ( 2 * index + 2);
}

int parent_node(int index ) {
    return ( (index - 1) / 2);
}
void swap ( int *a , int * b) {

    int tmp ;
    tmp = *a ;
    *a = *b ;
    *b = tmp ;
}

void fix_up(max_heap * my_heap , int index ){
    int i ;

    i = index ;
    while (i > 0 && (my_heap->arr[parent_node(i)] < my_heap->arr[i]) ) {
        
            swap(& my_heap->arr[parent_node(i)] , &my_heap->arr[i]);
            i = parent_node(index);
    
        // if ( i == 0) {
        //    if ( my_heap->arr[0] < my_heap->arr[index] )
        //         swap(& my_heap->arr[0] , & my_heap->arr[index]);
        // }
    }
}

void insert(max_heap *heap , int val) {

    
    heap -> arr = realloc(heap->arr , heap->capacity + 1);
    heap->arr[heap->size_arr] = val ;
    // heap ->capacity+=1;
    heap->size_arr+=1;
    fix_up(heap , heap ->size_arr - 1);
}



int main() {

    max_heap my_heap;
    my_heap.capacity = 8 ;
    my_heap.size_arr = 0;
    int arr[] = { 30 , 19 , 25 , 18 , 15 , 2 , 4 , 5};
    my_heap.arr = malloc( sizeof(int) * my_heap.capacity );
    if ( !my_heap.arr )
        return 1;
    
    int i ;

    i  = 0 ;

    while ( i < my_heap.capacity ) {
        insert(&my_heap ,arr[i++]);
    }

    i = 0;
    // printf("%d\n" , my_heap.arr[0]);
    // while ( (i * 2 + 2) <= my_heap.capacity ){
    //     printf("%d\n" , my_heap.arr[i]);
    //     printf("%d      " , my_heap.arr[left_child(i)]);
    //     if ( right_child(i) < my_heap.capacity){
    //         printf("%d\n" , my_heap.arr[right_child(i)]);
    //     }
    //     else {
    //         printf("\n");
    //     }
    //     i++;
    // }
    while ( i < my_heap.size_arr ){
        printf("%d  " , my_heap.arr[i]);
        i++;
    }
    printf("\n");
    insert(&my_heap , 36);
    i = 0;
    while ( i < my_heap.size_arr ){
        printf("%d  " , my_heap.arr[i]);
        i++;
    }
    
    return 0;
}

