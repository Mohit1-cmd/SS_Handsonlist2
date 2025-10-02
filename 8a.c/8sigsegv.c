/*
============================================================================
Name : 8sigsegv.c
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
#include <stdlib.h>

void handler(int sig) {
    printf("Caught SIGSEGV (Segmentation Fault)!\n");
    exit(1);
}

int main() {
    signal(SIGSEGV, handler);

    printf("Triggering segmentation fault...\n");
    int *p = NULL;
    *p = 10;  // causes SIGSEGV
    return 0;
}

//==========================================
//Output
// Triggering segmentation fault...
// Caught SIGSEGV (Segmentation Fault)!