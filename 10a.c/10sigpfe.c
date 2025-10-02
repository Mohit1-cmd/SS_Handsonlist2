/*
============================================================================
Name : 10sigpfe.c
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
    printf("Caught SIGFPE (Floating Point Exception)!\n");
    exit(1);
}

int main() {
    struct sigaction sa;

    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGFPE, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    printf("Triggering divide by zero...\n");
    int x = 1 / 0;  // causes SIGFPE

    return 0;
}


//======================================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/10a.c$ ./10sigpfe
// Triggering divide by zero...
// Caught SIGFPE (Floating Point Exception)!