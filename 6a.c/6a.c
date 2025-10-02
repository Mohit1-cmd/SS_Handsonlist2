/*
============================================================================
Name : 6a.c
Author : Mohit Khapekar
Description : 6. Write a simple program to create three threads.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Thread function
void* thread_func(void* arg) {
    int id = *((int*)arg);
    printf("Hello from thread %d (Thread ID: %lu)\n", id, pthread_self());
    return NULL;
}

int main() {
    pthread_t threads[3];
    int ids[3];
    int i;

    for (i = 0; i < 3; i++) {
        ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, thread_func, &ids[i]) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished execution.\n");
    return 0;
}


//=================================================
//Output
// Hello from thread 2 (Thread ID: 125778700265152)
// Hello from thread 1 (Thread ID: 125778708657856)
// Hello from thread 3 (Thread ID: 125778691872448)
// All threads finished execution.