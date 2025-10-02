/*
============================================================================
Name : 8sigvtalrm.c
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
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught SIGVTALRM (via setitimer())!\n");
}

int main() {
    struct itimerval timer;

    signal(SIGVTALRM, handler);

    // Fire after 1s, then every 1s (CPU time only)
    timer.it_value.tv_sec = 1;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 1;
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_VIRTUAL, &timer, NULL);

    while (1); // Busy loop consumes CPU
    return 0;
}

//=======================================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/8a.c$ ./8sigvtalrm
// Caught SIGVTALRM (via setitimer())!
// Caught SIGVTALRM (via setitimer())!
// Caught SIGVTALRM (via setitimer())!
// Caught SIGVTALRM (via setitimer())!
// Caught SIGVTALRM (via setitimer())!
// Caught SIGVTALRM (via setitimer())!
// Caught SIGVTALRM (via setitimer())!
// Caught SIGVTALRM (via setitimer())!
// Caught SIGVTALRM (via setitimer())!
// Caught SIGVTALRM (via setitimer())!
// Caught SIGVTALRM (via setitimer())!
// Caught SIGVTALRM (via setitimer())!