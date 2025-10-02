/*
============================================================================
Name : 18a.c
Author : Mohit Khapekar
Description : 18. Write a program to find out total number of directories on the pwd.
execute ls -l | grep ^d | wc ? Use only dup2.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipe1[2], pipe2[2];

    // Create two pipes: ls->grep, grep->wc
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("pipe");
        exit(1);
    }

    // ---- Child 1: ls -la ----
    if (fork() == 0) {
        dup2(pipe1[1], STDOUT_FILENO);   // stdout -> pipe1 write
        close(pipe1[0]); close(pipe1[1]);
        close(pipe2[0]); close(pipe2[1]);
        execlp("ls", "ls", "-la", NULL);
        perror("execlp ls");
        exit(1);
    }

    // ---- Child 2: grep ^d ----
    if (fork() == 0) {
        dup2(pipe1[0], STDIN_FILENO);    // stdin <- pipe1 read
        dup2(pipe2[1], STDOUT_FILENO);   // stdout -> pipe2 write
        close(pipe1[0]); close(pipe1[1]);
        close(pipe2[0]); close(pipe2[1]);
        execlp("grep", "grep", "^d", NULL);
        perror("execlp grep");
        exit(1);
    }

    // ---- Child 3: wc -l ----
    if (fork() == 0) {
        dup2(pipe2[0], STDIN_FILENO);    // stdin <- pipe2 read
        close(pipe1[0]); close(pipe1[1]);
        close(pipe2[0]); close(pipe2[1]);
        execlp("wc", "wc", "-l", NULL);
        perror("execlp wc");
        exit(1);
    }

    // ---- Parent ----
    close(pipe1[0]); close(pipe1[1]);
    close(pipe2[0]); close(pipe2[1]);

    // Wait for all children
    for (int i = 0; i < 3; i++) {
        wait(NULL);
    }

    // Now we want to subtract 2 (for . and ..)
    // Run the pipeline again but capture output
    FILE *fp = popen("ls -la | grep ^d | wc -l", "r");
    if (!fp) {
        perror("popen");
        exit(1);
    }
    int count;
    fscanf(fp, "%d", &count);
    pclose(fp);

    // Subtract '.' and '..'
    printf("Total directories (excluding . and ..): %d\n", count - 2);

    return 0;
}


//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/18a.c$ ./18a
// 2
// Total directories (excluding . and ..): 0