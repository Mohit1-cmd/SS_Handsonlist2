/*
============================================================================
Name : 3a.c
Author : Mohit Khapekar
Description : 3. Write a program to set (any one) system resource limit. Use setrlimit system call.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <errno.h>

int main() {
    struct rlimit limit;

    // Get current limits
    if (getrlimit(RLIMIT_NOFILE, &limit) == -1) {
        perror("getrlimit");
        exit(EXIT_FAILURE);
    }

    printf("Before change:\n");
    printf("Soft = %ld, Hard = %ld\n", (long)limit.rlim_cur, (long)limit.rlim_max);

    // Try setting new limit
    limit.rlim_cur = 512;   // new soft limit
    limit.rlim_max = 1024;  // new hard limit (may require root privileges)

    if (setrlimit(RLIMIT_NOFILE, &limit) == -1) {
        perror("setrlimit");
        exit(EXIT_FAILURE);
    }

    // Check again
    if (getrlimit(RLIMIT_NOFILE, &limit) == -1) {
        perror("getrlimit");
        exit(EXIT_FAILURE);
    }

    printf("\nAfter change:\n");
    printf("Soft = %ld, Hard = %ld\n", (long)limit.rlim_cur, (long)limit.rlim_max);

    return 0;
}

//=================================
//Output
// Before change:
// Soft = 1048576, Hard = 1048576

// After change:
// Soft = 512, Hard = 1024