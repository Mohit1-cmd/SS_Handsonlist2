/*
============================================================================
Name : 26a.c
Author : Mohit Khapekar
Description : 26. Write a program to send messages to the message queue. Check $ipcs -q
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define message structure
struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int main() {
    key_t key;
    int msgid;
    struct msg_buffer message;

    // Generate unique key
    key = ftok(".", 'A');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Create or get message queue
    msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    // Prepare message
    message.msg_type = 1; // message type > 0
    printf("Enter a message to send: ");
    fgets(message.msg_text, sizeof(message.msg_text), stdin);

    // Send message
    if (msgsnd(msgid, &message, strlen(message.msg_text) + 1, 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    printf("Message sent successfully!\n");
    printf("Check queue with: ipcs -q\n");

    return 0;
}


//=======================================================================================
// Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/26a.c$ ./26a
// Enter a message to send: I'm Mohit Khapkar MT2025074
// Message sent successfully!
// Check queue with: ipcs -q
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/26a.c$ ipcs -q

// ------ Message Queues --------
// key        msqid      owner      perms      used-bytes   messages    
// 0x41086b1e 0          mohitkhape 666        0            0           
// 0x41086b0e 1          mohitkhape 666        0            0           
// 0x41086b80 2          mohitkhape 666        29           1   