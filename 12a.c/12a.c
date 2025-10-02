/*
============================================================================
Name : 12a.c
Author : Mohit Khapekar
Description : 12. Write a program to create an orphan process. Use kill system call to send SIGKILL signal to
                the parent process from the child process.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

int main() {
    pid_t pid;

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process
        printf("Child process (PID=%d) running...\n", getpid());
        sleep(2);  // Give parent some time to start printing

        printf("Child is killing parent (PID=%d) now!\n", getppid());
        kill(getppid(), SIGKILL);  // Kill parent

        sleep(2);  // Wait a bit to observe orphan status
        printf("Child process: my new parent (PPID) = %d\n", getppid());  // Should be 1 (init/systemd)
    } else {
        // Parent process
        printf("Parent process (PID=%d) running...\n", getpid());
        while (1) {
            printf("Parent alive...\n");
            sleep(1);  // This will stop when child kills parent
        }
    }

    return 0;
}


//==============================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/12a.c$ ./12a
// Parent process (PID=10343) running...
// Parent alive...
// Child process (PID=10344) running...
// Parent alive...
// Child is killing parent (PID=10343) now!
// Killed
