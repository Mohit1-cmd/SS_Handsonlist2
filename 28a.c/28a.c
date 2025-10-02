/*
============================================================================
Name : 28a.c
Author : Mohit Khapekar
Description : 28. Write a program to change the exiting message queue permission. (use msqid_ds structure)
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
    struct msqid_ds buf;

    // Generate a unique key
    key = ftok("progfile", 65);

    // Get message queue (create if not exists)
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    // Get current permissions
    if (msgctl(msgid, IPC_STAT, &buf) == -1) {
        perror("msgctl IPC_STAT");
        exit(1);
    }

    printf("Current permissions: %o\n", buf.msg_perm.mode);

    // Change permissions (e.g., 0666 → read/write for all)
    buf.msg_perm.mode = 0777;

    if (msgctl(msgid, IPC_SET, &buf) == -1) {
        perror("msgctl IPC_SET");
        exit(1);
    }

    printf("Permissions changed successfully.\n");

    // Verify
    if (msgctl(msgid, IPC_STAT, &buf) == -1) {
        perror("msgctl IPC_STAT");
        exit(1);
    }
    printf("New permissions: %o\n", buf.msg_perm.mode);

    return 0;
}


//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/28a.c$ ./28a
// Current permissions: 777
// Permissions changed successfully.
// New permissions: 777