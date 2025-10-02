/*
============================================================================
Name : 27rec.c
Author : Mohit Khapekar
Description : 27. Write a program to receive messages from the message queue.
                    a. with 0 as a flag
                    b. with IPC_NOWAIT as a flag
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <errno.h>

struct msgbuf {
    long mtype;
    char mtext[100];
};

int main() {
    key_t key;
    int msgid;
    struct msgbuf message;

    // Generate unique key
    key = ftok("progfile", 65);

    // Access the message queue
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("Receiver program running... (queue id = %d)\n", msgid);

    // ---- a. Blocking receive (flag = 0) ----
    printf("Waiting for message (blocking)...\n");
    if (msgrcv(msgid, &message, sizeof(message.mtext), 1, 0) == -1) {
        perror("msgrcv (blocking)");
    } else {
        printf("Blocking receive: %s\n", message.mtext);
    }

    // ---- b. Non-blocking receive (flag = IPC_NOWAIT) ----
    printf("Trying to receive message (non-blocking)...\n");
    if (msgrcv(msgid, &message, sizeof(message.mtext), 1, IPC_NOWAIT) == -1) {
        if (errno == ENOMSG) {
            printf("No message available (non-blocking).\n");
        } else {
            perror("msgrcv (non-blocking)");
        }
    } else {
        printf("Non-blocking receive: %s\n", message.mtext);
    }

    return 0;
}

//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/27a.c$ ./27rec
// Receiver program running... (queue id = 0)
// Waiting for message (blocking)...
// Blocking receive: Hello from sender!
// Trying to receive message (non-blocking)...
// No message available (non-blocking).

