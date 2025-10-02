/*
============================================================================
Name : 16a.c
Author : Mohit Khapekar
Description : 16. Write a program to send and receive data from parent to child vice versa. Use two way communication.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>

int main() {
    int pipe1[2]; // parent -> child
    int pipe2[2]; // child -> parent
    char parent_msg[] = "Hello Child! This is Parent.";
    char child_msg[] = "Hello Parent! This is Child.";
    char buffer[100];

    // Create pipes
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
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
        close(pipe1[0]); // Close read end of pipe1
        close(pipe2[1]); // Close write end of pipe2

        // Send message to child
        write(pipe1[1], parent_msg, strlen(parent_msg)+1);
        printf("Parent sent: %s\n", parent_msg);

        // Receive message from child
        read(pipe2[0], buffer, sizeof(buffer));
        printf("Parent received: %s\n", buffer);

        close(pipe1[1]);
        close(pipe2[0]);
    } else {
        // Child process
        close(pipe1[1]); // Close write end of pipe1
        close(pipe2[0]); // Close read end of pipe2

        // Receive message from parent
        read(pipe1[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);

        // Send reply to parent
        write(pipe2[1], child_msg, strlen(child_msg)+1);
        printf("Child sent: %s\n", child_msg);

        close(pipe1[0]);
        close(pipe2[1]);
    }

    return 0;
}

//===============================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/16a.c$ ./16a
// Parent sent: Hello Child! This is Parent.
// Child received: Hello Child! This is Parent.
// Child sent: Hello Parent! This is Child.
// Parent received: Hello Parent! This is Child.