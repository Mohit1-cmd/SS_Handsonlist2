/*
============================================================================
Name : 10sigsegv.c
Author : Mohit Khapekar
Description : 10. Write a separate program using sigaction system call to catch the following signals.
                    a. SIGSEGV
                    b. SIGINT
                    c. SIGFPE
Date: 18th Sept, 2025.
============================================================================
*/

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

void handler(int sig, siginfo_t *info, void *ucontext) {
    printf("Caught SIGSEGV (Segmentation Fault)!\n");
    exit(1);
}

int main() {
    struct sigaction sa;

    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO;  // To use sa_sigaction
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGSEGV, &sa, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }

    printf("Triggering segmentation fault...\n");
    int *p = NULL;
    *p = 10;  // causes SIGSEGV

    return 0;
}


//===================================
//Outpput
// Triggering segmentation fault...
// Caught SIGSEGV (Segmentation Fault)!