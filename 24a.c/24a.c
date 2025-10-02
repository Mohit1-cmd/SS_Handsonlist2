/*
============================================================================
Name : 21a.c
Author : Mohit Khapekar
Description : 24. Write a program to create a message queue and print the key and message queue id.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key;
    int msgid;

    // Generate a unique key (using current directory + project id)
    key = ftok(".", 'A');   // 'A' can be any character
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Create a message queue (permissions: read+write for owner)
    msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("Message Queue created successfully!\n");
    printf("Key: %d\n", key);
    printf("Message Queue ID: %d\n", msgid);

    return 0;
}


//=================================================================================================
// Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/24a.c$ ./24a
// Message Queue created successfully!
// Key: 1091070750
// Message Queue ID: 0