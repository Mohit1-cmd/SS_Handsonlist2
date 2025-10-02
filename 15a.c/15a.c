/*
============================================================================
Name : 14a.c
Author : Mohit Khapekar
Description : 14. Write a simple program to create a pipe, write to the pipe, read from pipe and display on
                the monitor.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>

int main() {
    int fd[2];  // fd[0] = read end, fd[1] = write end
    char msg[] = "Hello Child! This is Parent.";
    char buffer[100];

    // Create pipe
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        // Parent process
        close(fd[0]);  // Close read end
        write(fd[1], msg, strlen(msg) + 1); // +1 to include null terminator
        close(fd[1]);
        printf("Parent sent message to child.\n");
    } else {
        // Child process
        close(fd[1]);  // Close write end
        read(fd[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);
        close(fd[0]);
    }

    return 0;
}

//==================================================================================================
// Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/15a.c$ ./15a
// Parent sent message to child.
// Child received: Hello Child! This is Parent.