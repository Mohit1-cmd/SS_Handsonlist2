/*
============================================================================
Name : 8sigint.c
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
    printf("Caught SIGINT (Ctrl+C pressed)!\n");
}

int main() {
    signal(SIGINT, handler);

    printf("Press Ctrl+C to trigger SIGINT...\n");
    while (1) sleep(1);
    return 0;
}

//======================================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/8a.c$ ./8sigint
// Press Ctrl+C to trigger SIGINT...
// ^CCaught SIGINT (Ctrl+C pressed)!