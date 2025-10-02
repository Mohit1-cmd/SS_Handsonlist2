/*
============================================================================
Name : 13sends.c
Author : Mohit Khapekar
Description : 13. Write two programs: first program is waiting to catch SIGSTOP signal, the second program
                will send the signal (using kill system call). Find out whether the first program is able to catch
                the signal or not.
Date: 18th Sept, 2025.
============================================================================
*/

//Sends sigstop
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <pid>\n", argv[0]);
        return 1;
    }

    int pid = atoi(argv[1]);
    if (kill(pid, SIGSTOP) == 0) {
        printf("Sent SIGSTOP to process %d\n", pid);
    } else {
        perror("kill");
    }

    return 0;
}


//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/13a.c$ ./13sends 6902
// Sending SIGSTOP to PID 6902
// SIGSTOP sent!