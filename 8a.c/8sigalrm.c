/*
============================================================================
Name : 8sigalrm.c
Author : Mohit Khapekar
Description : 8. Write a separate program using signal system call to catch the following signals.
                a. SIGSEGV
                b. SIGINT
                c. SIGFPE
                d. SIGALRM (use alarm system call)
                e. SIGALRM (use setitimer system call)
                f. SIGVTALRM (use setitimer system call)
                g. SIGPROF (use setitimer system call)
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGALRM (via alarm())!\n");
}

int main() {
    signal(SIGALRM, handler);

    printf("Setting alarm for 3 seconds...\n");
    alarm(3);

    pause(); // wait for signal
    return 0;
}


//====================================
//Output
// Setting alarm for 3 seconds...
// Caught SIGALRM (via alarm())!