/*
============================================================================
Name : 11a.c
Author : Mohit Khapekar
Description : 11. Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal -
                use sigaction system call.
Date: 18th Sept, 2025.
============================================================================
*/

#define _GNU_SOURCE
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main() {
    struct sigaction sa_ignore, sa_default;

    // 1. Ignore SIGINT
    sa_ignore.sa_handler = SIG_IGN;
    sigemptyset(&sa_ignore.sa_mask);
    sa_ignore.sa_flags = 0;

    if (sigaction(SIGINT, &sa_ignore, NULL) == -1) {
        perror("sigaction ignore");
        return 1;
    }

    printf("Step 1: SIGINT is ignored for 5 seconds. Try pressing Ctrl+C...\n");
    sleep(5);  // During this time, Ctrl+C is ignored

    // 2. Restore default action for SIGINT
    sa_default.sa_handler = SIG_DFL;
    sigemptyset(&sa_default.sa_mask);
    sa_default.sa_flags = 0;

    if (sigaction(SIGINT, &sa_default, NULL) == -1) {
        perror("sigaction default");
        return 1;
    }

    printf("Step 2: Default SIGINT restored. Ctrl+C will terminate the program now.\n");
    sleep(5);  // During this time, Ctrl+C will terminate the program

    printf("Program finished normally.\n");
    return 0;
}
//==============================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/11a.c$ ./11a
// Step 1: SIGINT is ignored for 5 seconds. Try pressing Ctrl+C...
// Step 2: Default SIGINT restored. Ctrl+C will terminate the program now.
// ^C
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/11a.c$ ./11a
// Step 1: SIGINT is ignored for 5 seconds. Try pressing Ctrl+C...
// ^C^CStep 2: Default SIGINT restored. Ctrl+C will terminate the program now.
// ^C
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/11a.c$ 