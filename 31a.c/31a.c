/*
============================================================================
Name : 31a.c
Author : Mohit Khapekar
Description : 31. Write a program to create a semaphore and initialize value to the semaphore.
                a. create a binary semaphore
                b. create a counting semaphore
Date: 29th Sept, 2025.
============================================================================
*/

// semaphore_demo.c
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <unistd.h>

// union semun is needed for semctl()
union semun {
    int val;                // value for SETVAL
    struct semid_ds *buf;   // buffer for IPC_STAT, IPC_SET
    unsigned short *array;  // array for GETALL, SETALL
};

int main() {
    key_t key1, key2;
    int semid_binary, semid_counting;
    union semun arg;

    // Step 1: Generate keys
    key1 = ftok("file30a.txt", 65);   // must exist
    key2 = ftok("file30b.txt", 75);   // must exist
    if (key1 == -1 || key2 == -1) {
        perror("ftok");
        exit(EXIT_FAILURE);
    }

    // Step 2a: Create a binary semaphore (value = 1)
    semid_binary = semget(key1, 1, 0666 | IPC_CREAT);
    if (semid_binary == -1) {
        perror("semget binary");
        exit(EXIT_FAILURE);
    }
    arg.val = 1; // binary semaphore initialized to 1
    if (semctl(semid_binary, 0, SETVAL, arg) == -1) {
        perror("semctl binary");
        exit(EXIT_FAILURE);
    }
    printf("Binary semaphore created with ID %d, initial value = 1\n", semid_binary);

    // Step 2b: Create a counting semaphore (value = 3)
    semid_counting = semget(key2, 1, 0666 | IPC_CREAT);
    if (semid_counting == -1) {
        perror("semget counting");
        exit(EXIT_FAILURE);
    }
    arg.val = 3; // counting semaphore initialized to 3
    if (semctl(semid_counting, 0, SETVAL, arg) == -1) {
        perror("semctl counting");
        exit(EXIT_FAILURE);
    }
    printf("Counting semaphore created with ID %d, initial value = 3\n", semid_counting);

    // Wait a bit so you can check with `ipcs -s`
    printf("Check semaphores with: ipcs -s\n");
    sleep(5);

    // Step 3: Remove semaphores
    if (semctl(semid_binary, 0, IPC_RMID) == -1) {
        perror("remove binary");
    }
    if (semctl(semid_counting, 0, IPC_RMID) == -1) {
        perror("remove counting");
    }
    printf("Semaphores removed.\n");

    return 0;
}


//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/31a.c$ ./31a
// Binary semaphore created with ID 4, initial value = 1
// Counting semaphore created with ID 5, initial value = 3
// Check semaphores with: ipcs -s
// Semaphores removed.

// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/31a.c$ ipcs -s
// ------ Semaphore Arrays --------
// key        semid      owner      perms      nsems     
// 0x41086ca0 4          mohitkhape 666        1         
// 0x4b086c78 5          mohitkhape 666        1     