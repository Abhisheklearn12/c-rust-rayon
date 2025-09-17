// main.c, this is the main C file.

#include "wrapper.h"
#include <stdio.h>
#include <stdint.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARR_SIZE 8

// Data for threads
typedef struct {
    int32_t arr[ARR_SIZE];
    int thread_id;
} thread_data_t;

// Thread function
void* thread_func(void* arg) {
    thread_data_t* data = (thread_data_t*)arg;

    int32_t sum = parallel_square_sum(data->arr, ARR_SIZE);
    printf("Thread %d: Parallel square sum = %d\n", data->thread_id, sum);

    int32_t prefix[ARR_SIZE];
    parallel_prefix_sum(data->arr, prefix, ARR_SIZE);
    printf("Thread %d: Parallel prefix sum: ", data->thread_id);
    for(int i=0;i<ARR_SIZE;i++) printf("%d ", prefix[i]);
    printf("\n");

    int32_t max_val = parallel_max(data->arr, ARR_SIZE);
    printf("Thread %d: Parallel max = %d\n", data->thread_id, max_val);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    // Initialize arrays differently for each thread
    for(int t = 0; t < NUM_THREADS; t++) {
        for(int i=0;i<ARR_SIZE;i++) {
            thread_data[t].arr[i] = (i+1)*(t+1); // 1..8, 2..16, etc.
        }
        thread_data[t].thread_id = t;
        pthread_create(&threads[t], NULL, thread_func, &thread_data[t]);
    }

    // Wait for all threads to finish
    for(int t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    return 0;
}
