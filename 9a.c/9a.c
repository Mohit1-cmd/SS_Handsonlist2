/*
============================================================================
Name : 9a.c
Author : Mohit Khapekar
Description : 9. Write a program to ignore a SIGINT signal then reset the default action of the SIGINT
signal - Use signal system call.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main() {
    printf("Step 1: Ignoring SIGINT (Ctrl+C)...\n");
    signal(SIGINT, SIG_IGN);   // Ignore SIGINT

    sleep(5);  // During this time, Ctrl+C will do nothing

    printf("Step 2: Restoring default action for SIGINT...\n");
    signal(SIGINT, SIG_DFL);   // Reset to default

    sleep(5);  // During this time, Ctrl+C will terminate the program

    printf("Step 3: If not terminated, program ends normally.\n");
    return 0;
}


//==================================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/9a.c$ ./9a
// Step 1: Ignoring SIGINT (Ctrl+C)...
// ^CStep 2: Restoring default action for SIGINT...
// Step 3: If not terminated, program ends normally.