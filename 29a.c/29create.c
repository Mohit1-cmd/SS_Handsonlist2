/*
============================================================================
Name : 29create.c
Author : Mohit Khapekar
Description : 29. Write a program to remove the message queue
Date: 18th Sept, 2025.
============================================================================
*/

// create_static_queue.c
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key;
    int msqid;

    // Generate key from static file
    key = ftok("file29a.txt", 65);
    if (key == -1) {
        perror("ftok failed");
        exit(EXIT_FAILURE);
    }

    // Create the message queue (0666 perms)
    msqid = msgget(key, 0666 | IPC_CREAT);
    if (msqid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    printf("Message queue created successfully (ID = %d).\n", msqid);
    return 0;
}

//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/29a.c$ ./29create
// Message queue created successfully (ID = 0).