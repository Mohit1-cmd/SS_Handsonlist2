/*
============================================================================
Name : 7a.c
Author : Mohit Khapekar
Description : 7. Write a simple program to print the created thread ids.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Thread function
void* thread_func(void* arg) {
    printf("Thread running. Thread ID: %lu\n", pthread_self());
    return NULL;
}

int main() {
    pthread_t threads[3];
    int i;

    // Create 3 threads
    for (i = 0; i < 3; i++) {
        if (pthread_create(&threads[i], NULL, thread_func, NULL) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for threads to finish
    for (i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished.\n");
    return 0;
}


//===============================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/7a.c$ ./7a
// Thread running. Thread ID: 136587321013952
// Thread running. Thread ID: 136587304228544
// Thread running. Thread ID: 136587312621248
// All threads finished.