/*
============================================================================
Name : 23a.c
Author : Mohit Khapekar
Description : 23. Write a program to print the maximum number of files can be opened within a process and
size of a pipe (circular buffer).
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>
#include <fcntl.h>

#ifndef F_GETPIPE_SZ
#define F_GETPIPE_SZ 1032
#endif

int main() {
    struct rlimit limit;

    // 1. Maximum number of open files
    if (getrlimit(RLIMIT_NOFILE, &limit) == 0) {
        printf("Maximum number of open files per process: %ld\n", (long)limit.rlim_cur);
    } else {
        perror("getrlimit");
    }

    // 2. Pipe size (circular buffer)
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    int pipe_size = fcntl(fd[0], F_GETPIPE_SZ);
    if (pipe_size == -1) {
        perror("fcntl");
        close(fd[0]);
        close(fd[1]);
        exit(1);
    }

    printf("Size of a pipe (circular buffer): %d bytes\n", pipe_size);

    close(fd[0]);
    close(fd[1]);
    return 0;
}

//==================================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/23a.c$ ./23a
// Maximum number of open files per process: 1048576
// Size of a pipe (circular buffer): 65536 bytes