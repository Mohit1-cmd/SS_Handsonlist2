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
    int fd[2];  // fd[0] for read, fd[1] for write
    char write_msg[] = "Hello from parent to child through pipe!";
    char read_msg[100];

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
        write(fd[1], write_msg, strlen(write_msg)+1);  // +1 to include null terminator
        close(fd[1]);
    } else {
        // Child process
        close(fd[1]);  // Close write end
        read(fd[0], read_msg, sizeof(read_msg));
        printf("Child received message: %s\n", read_msg);
        close(fd[0]);
    }

    return 0;
}

//====================================================================
//Output
//Child received message: Hello from parent to child through pipe!