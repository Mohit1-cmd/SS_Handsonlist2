/*
============================================================================
Name : 25a.c
Author : Mohit Khapekar
Description : 25. Write a program to print a message queue's (use msqid_ds and ipc_perm structures)
                    a. access permission
                    b. uid, gid
                    c. time of last message sent and received
                    d. time of last change in the message queue
                    d. size of the queue
                    f. number of messages in the queue
                    g. maximum number of bytes allowed
                    h. pid of the msgsnd and msgrcv
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <time.h>

int main() {
    key_t key;
    int msgid;
    struct msqid_ds buf;

    // Generate key
    key = ftok(".", 'A');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Get/create message queue
    msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    // Get queue info
    if (msgctl(msgid, IPC_STAT, &buf) == -1) {
        perror("msgctl");
        exit(1);
    }

    printf("Message Queue Information:\n");
    printf("a. Access permissions: %o\n", buf.msg_perm.mode);
    printf("b. UID: %d, GID: %d\n", buf.msg_perm.uid, buf.msg_perm.gid);

    printf("c. Last msg sent time: %s", buf.msg_stime ? ctime(&buf.msg_stime) : "Not sent yet\n");
    printf("   Last msg received time: %s", buf.msg_rtime ? ctime(&buf.msg_rtime) : "Not received yet\n");

    printf("d. Last change time: %s", ctime(&buf.msg_ctime));

    printf("e. Current queue size (bytes): %lu\n", buf.__msg_cbytes);
    printf("f. Number of messages in queue: %lu\n", buf.msg_qnum);
    printf("g. Maximum bytes allowed: %lu\n", buf.msg_qbytes);

    printf("h. PID of last msgsnd: %d\n", buf.msg_lspid);
    printf("   PID of last msgrcv: %d\n", buf.msg_lrpid);

    return 0;
}


//================================================================================================
// Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/25a.c$ ./25a
// Message Queue Information:
// a. Access permissions: 666
// b. UID: 1000, GID: 1000
// c. Last msg sent time: Not sent yet
//    Last msg received time: Not received yet
// d. Last change time: Fri Sep 19 00:16:27 2025
// e. Current queue size (bytes): 0
// f. Number of messages in queue: 0
// g. Maximum bytes allowed: 16384
// h. PID of last msgsnd: 0
//    PID of last msgrcv: 0