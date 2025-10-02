/*
============================================================================
Name : 17dup2.c
Author : Mohit Khapekar
Description : 17. Write a program to execute ls -l | wc.
                a. use dup
                b. use dup2
                c. use fcntl
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    pipe(fd);

    if (fork() == 0) {
        // Child: ls -l
        close(fd[0]); // close read end
        int newfd = fcntl(fd[1], F_DUPFD, 1); // duplicate write end to stdout
        close(fd[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls");
        exit(1);
    }

    if (fork() == 0) {
        // Child: wc
        close(fd[1]); // close write end
        int newfd = fcntl(fd[0], F_DUPFD, 0); // duplicate read end to stdin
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

//===================================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/17a.c$ ./17fcntl
// total 60
// -rwxrwxr-x 1 mohitkhapekar mohitkhapekar 16304 Sep 18 23:30 17dup
// -rwxrwxr-x 1 mohitkhapekar mohitkhapekar 16304 Sep 18 23:32 17dup2
// -rw-rw-r-- 1 mohitkhapekar mohitkhapekar  1396 Sep 18 23:33 17dup2.c
// -rw-rw-r-- 1 mohitkhapekar mohitkhapekar  1456 Sep 18 23:31 17dup.c
// -rwxrwxr-x 1 mohitkhapekar mohitkhapekar 16304 Sep 18 23:34 17fcntl
// -rw-rw-r-- 1 mohitkhapekar mohitkhapekar  1160 Sep 18 23:34 17fcntl.c