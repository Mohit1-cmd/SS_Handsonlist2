/*
============================================================================
Name : 8sigfpe.c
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
    printf("Caught SIGFPE (Floating Point Exception)!\n");
    exit(1);
}

int main() {
    signal(SIGFPE, handler);

    printf("Triggering divide by zero...\n");
    int x = 1 / 0;  // causes SIGFPE
    return 0;
}

//=================================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/8a.c$ ./8sigfpe
// Triggering divide by zero...
// Caught SIGFPE (Floating Point Exception)!