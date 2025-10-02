/*
============================================================================
Name : 10sigint.c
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
#include <signal.h>
#include <unistd.h>

void handler(int sig, siginfo_t *info, void *ucontext) {
    printf("Caught SIGINT (Ctrl+C pressed)!\n");
}

int main() {
    struct sigaction sa;

    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    printf("Press Ctrl+C to trigger SIGINT...\n");
    while (1) sleep(1);

    return 0;
}


//==================================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/10a.c$ ./10sigint
// Press Ctrl+C to trigger SIGINT...
// ^CCaught SIGINT (Ctrl+C pressed)!
// ^CCaught SIGINT (Ctrl+C pressed)!