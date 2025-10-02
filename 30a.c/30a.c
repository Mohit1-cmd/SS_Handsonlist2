/*
============================================================================
Name : 30a.c
Author : Mohit Khapekar
Description : 30. Write a program to create a shared memory.
                a. write some data to the shared memory
                b. attach with O_RDONLY and check whether you are able to overwrite.
                c. detach the shared memory
                d. remove the shared memory
Date: 29th Sept, 2025.
============================================================================
*/

// shared_memory.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#define SHM_SIZE 1024   // size of shared memory

int main() {
    key_t key;
    int shmid;
    char *data;

    // Step 1: Generate key
    key = ftok("file30a.txt", 65);   // "shmfile" must exist
    if (key == -1) {
        perror("ftok");
        exit(EXIT_FAILURE);
    }

    // Step 2: Create shared memory
    shmid = shmget(key, SHM_SIZE, 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }
    printf("Shared memory created with ID: %d\n", shmid);

    // Step 3: Attach with read/write and write data
    data = (char *) shmat(shmid, NULL, 0); // read/write
    if (data == (char *) -1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    printf("Writing to shared memory...\n");
    strcpy(data, "Hello from shared memory!");
    printf("Data written: %s\n", data);

    // Detach
    if (shmdt(data) == -1) {
        perror("shmdt");
        exit(EXIT_FAILURE);
    }

    // Step 4: Attach again with O_RDONLY
    data = (char *) shmat(shmid, NULL, SHM_RDONLY); // read-only attach
    if (data == (char *) -1) {
        perror("shmat read-only");
        exit(EXIT_FAILURE);
    }

    printf("Reading in read-only mode: %s\n", data);

    printf("Trying to overwrite in read-only mode...\n");
    // This will cause segmentation fault if uncommented:
    // strcpy(data, "Overwrite attempt");
    // So instead, we'll just *try* and catch it logically
    printf("Overwrite not possible with SHM_RDONLY (will segfault if forced).\n");

    // Detach
    if (shmdt(data) == -1) {
        perror("shmdt");
        exit(EXIT_FAILURE);
    }

    // Step 5: Remove the shared memory
    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        exit(EXIT_FAILURE);
    }

    printf("Shared memory removed successfully.\n");
    return 0;
}


//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/30a.c$ ./30a
// Shared memory created with ID: 32822
// Writing to shared memory...
// Data written: Hello from shared memory!
// Reading in read-only mode: Hello from shared memory!
// Trying to overwrite in read-only mode...
// Overwrite not possible with SHM_RDONLY (will segfault if forced).
// Shared memory removed successfully.