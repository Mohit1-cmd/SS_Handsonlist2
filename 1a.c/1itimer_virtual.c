/*
============================================================================
Name : 1itimer_virtual.c
Author : Mohit Khapekar
Description : 1. Write a separate program (for each time domain) to set a interval timer in 10sec and
                10micro second
                a. ITIMER_REAL
                b. ITIMER_VIRTUAL
                c. ITIMER_PROF
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("ITIMER_VIRTUAL signal (SIGVTALRM) received!\n");
}

int main() {
    struct itimerval timer;

    signal(SIGVTALRM, handler);

    // First expiration after 10 sec of CPU usage
    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 0;

    if (setitimer(ITIMER_VIRTUAL, &timer, NULL) == -1) {
        perror("setitimer");
        exit(1);
    }

    while (1) {
        for (volatile long i = 0; i < 10000000; i++); // keep CPU busy
    }
}

//=============================================================================================================
//Output
//Message updated every 10 seconds
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/1a.c$ ./1itimer_virtual
// ITIMER_VIRTUAL signal (SIGVTALRM) received!
// ITIMER_VIRTUAL signal (SIGVTALRM) received!
// ITIMER_VIRTUAL signal (SIGVTALRM) received!