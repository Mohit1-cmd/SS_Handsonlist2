/*
============================================================================
Name : 17dup.c
Author : Mohit Khapekar
Description : 17. Write a program to execute ls -l | wc.
                a. use dup
                b. use dup2
                c. use fcntl
Date: 18th Sept, 2025.
============================================================================
*/

//using dup
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int fd[2];
    pipe(fd);

    if (fork() == 0) {
        // Child: ls -l
        close(fd[0]); // Close read end
        dup(fd[1]);   // duplicate write end to stdout (fd 1)
        close(fd[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls");
        exit(1);
    }

    if (fork() == 0) {
        // Child: wc
        close(fd[1]); // Close write end
        dup(fd[0]);   // duplicate read end to stdin (fd 0)
        close(fd[0]);
        execlp("wc", "wc", NULL);
        perror("execlp wc");
        exit(1);
    }

    // Parent
    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);
    return 0;
}


//================================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/17a.c$ ./17dup
// total 20
// -rwxrwxr-x 1 mohitkhapekar mohitkhapekar 16304 Sep 18 23:30 17dup
// -rw-rw-r-- 1 mohitkhapekar mohitkhapekar  1061 Sep 18 23:30 17dup.c