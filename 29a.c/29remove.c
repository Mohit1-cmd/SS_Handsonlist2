/*
============================================================================
Name : 29remove.c
Author : Mohit Khapekar
Description : 29. Write a program to remove the message queue
Date: 18th Sept, 2025.
============================================================================
*/

// remove_static_queue.c
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key;
    int msqid;

    // Use a static file name and project id
    // Make sure this file exists before running the program
    key = ftok("file29a.txt", 65);
    if (key == -1) {
        perror("ftok failed");
        exit(EXIT_FAILURE);
    }

    // Get the message queue ID for the generated key
    msqid = msgget(key, 0666);
    if (msqid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    // Remove the message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl failed");
        exit(EXIT_FAILURE);
    }

    printf("Message queue removed successfully (ID = %d).\n", msqid);
    return 0;
}

//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/29a.c$ ./29remove
// Message queue removed successfully (ID = 1).