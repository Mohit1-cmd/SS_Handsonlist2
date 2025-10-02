/*
============================================================================
Name : 32a.c
Author : Mohit Khapekar
Description : 32. Write a program to implement semaphore to protect any critical section.
                a. rewrite the ticket number creation program using semaphore
                b. protect shared memory from concurrent write access
                c. protect multiple pseudo resources ( may be two) using counting semaphore
                d. remove the created semaphore
Date: 29th Sept, 2025.
============================================================================
*/

// semaphore_critical.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/types.h>

// semun definition for semctl()
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

// Semaphore P (wait) operation
void sem_wait(int semid, int semnum) {
    struct sembuf sb = {semnum, -1, 0};
    if (semop(semid, &sb, 1) == -1) {
        perror("semop wait");
        exit(EXIT_FAILURE);
    }
}

// Semaphore V (signal) operation
void sem_signal(int semid, int semnum) {
    struct sembuf sb = {semnum, +1, 0};
    if (semop(semid, &sb, 1) == -1) {
        perror("semop signal");
        exit(EXIT_FAILURE);
    }
}

int main() {
    key_t key_sem, key_shm;
    int semid, shmid;
    char *shmdata;
    union semun arg;

    // ====== Part (a) Ticket number creation using binary semaphore ======
    key_sem = ftok("file32a.txt", 65);
    if (key_sem == -1) { perror("ftok"); exit(1); }

    semid = semget(key_sem, 2, 0666 | IPC_CREAT); // 2 semaphores: [0]=binary, [1]=counting
    if (semid == -1) { perror("semget"); exit(1); }

    // Initialize semaphores
    arg.val = 1; // binary semaphore for mutual exclusion
    if (semctl(semid, 0, SETVAL, arg) == -1) { perror("semctl binary"); exit(1); }

    arg.val = 2; // counting semaphore for "two resources"
    if (semctl(semid, 1, SETVAL, arg) == -1) { perror("semctl counting"); exit(1); }

    printf("Semaphores created. Binary(1), Counting(2).\n");

    // ====== Part (b) Shared memory with protection ======
    key_shm = ftok("file32b.txt", 75);
    if (key_shm == -1) { perror("ftok shm"); exit(1); }

    shmid = shmget(key_shm, 1024, 0666 | IPC_CREAT);
    if (shmid == -1) { perror("shmget"); exit(1); }

    shmdata = (char*) shmat(shmid, NULL, 0);
    if (shmdata == (char*)-1) { perror("shmat"); exit(1); }

    // ====== Critical Section 1: Ticket counter ======
    static int ticket = 0;
    printf("\n--- Ticket Counter Demo ---\n");
    sem_wait(semid, 0); // lock
    ticket++;
    printf("Ticket issued: %d\n", ticket);
    sem_signal(semid, 0); // unlock

    // ====== Critical Section 2: Shared memory write ======
    printf("\n--- Shared Memory Demo ---\n");
    sem_wait(semid, 0); // lock
    strcpy(shmdata, "Critical write to shared memory!");
    printf("Wrote to shared memory: %s\n", shmdata);
    sem_signal(semid, 0); // unlock

    // ====== Critical Section 3: Protecting multiple resources ======
    printf("\n--- Counting Semaphore Demo (2 pseudo resources) ---\n");
    sem_wait(semid, 1); // acquire one resource
    printf("Process acquired a resource (remaining resources ↓)\n");
    sleep(2); // simulate work
    sem_signal(semid, 1); // release
    printf("Process released a resource (available resources ↑)\n");

    // ====== Cleanup ======
    if (shmdt(shmdata) == -1) perror("shmdt");
    if (shmctl(shmid, IPC_RMID, NULL) == -1) perror("shmctl");

    if (semctl(semid, 0, IPC_RMID) == -1) perror("semctl remove");

    printf("\nShared memory and semaphores removed successfully.\n");

    return 0;
}

//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/32a.c$ ./32a
// Semaphores created. Binary(1), Counting(2).

// --- Ticket Counter Demo ---
// Ticket issued: 1

// --- Shared Memory Demo ---
// Wrote to shared memory: Critical write to shared memory!

// --- Counting Semaphore Demo (2 pseudo resources) ---
// Process acquired a resource (remaining resources ↓)
// Process released a resource (available resources ↑)

// Shared memory and semaphores removed successfully.