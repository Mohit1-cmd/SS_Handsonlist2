/*
============================================================================
Name : 2a.c
Author : Mohit Khapekar
Description : 2. Write a program to print the system resource limits. Use getrlimit system call.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <errno.h>

void print_limit(int resource, const char *name) {
    struct rlimit limit;

    if (getrlimit(resource, &limit) == -1) {
        perror("getrlimit");
        return;
    }

    printf("%-20s : ", name);

    if (limit.rlim_cur == RLIM_INFINITY)
        printf("Soft = unlimited, ");
    else
        printf("Soft = %ld, ", (long)limit.rlim_cur);

    if (limit.rlim_max == RLIM_INFINITY)
        printf("Hard = unlimited\n");
    else
        printf("Hard = %ld\n", (long)limit.rlim_max);
}

int main() {
    printf("System Resource Limits (using getrlimit):\n\n");

    print_limit(RLIMIT_CPU, "CPU time");
    print_limit(RLIMIT_FSIZE, "File size");
    print_limit(RLIMIT_DATA, "Data seg size");
    print_limit(RLIMIT_STACK, "Stack size");
    print_limit(RLIMIT_CORE, "Core file size");
    print_limit(RLIMIT_RSS, "Resident set");
    print_limit(RLIMIT_NPROC, "Processes");
    print_limit(RLIMIT_NOFILE, "Open files");
    print_limit(RLIMIT_MEMLOCK, "Locked memory");
    print_limit(RLIMIT_AS, "Address space");
    print_limit(RLIMIT_LOCKS, "File locks");
#ifdef RLIMIT_SIGPENDING
    print_limit(RLIMIT_SIGPENDING, "Pending signals");
#endif
#ifdef RLIMIT_MSGQUEUE
    print_limit(RLIMIT_MSGQUEUE, "Message queue");
#endif
#ifdef RLIMIT_NICE
    print_limit(RLIMIT_NICE, "Nice priority");
#endif
#ifdef RLIMIT_RTPRIO
    print_limit(RLIMIT_RTPRIO, "Realtime priority");
#endif
#ifdef RLIMIT_RTTIME
    print_limit(RLIMIT_RTTIME, "Realtime timeout");
#endif

    return 0;
}


//====================================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/2a.c$ ./2a
// System Resource Limits (using getrlimit):

// CPU time             : Soft = unlimited, Hard = unlimited
// File size            : Soft = unlimited, Hard = unlimited
// Data seg size        : Soft = unlimited, Hard = unlimited
// Stack size           : Soft = 8388608, Hard = unlimited
// Core file size       : Soft = 0, Hard = unlimited
// Resident set         : Soft = unlimited, Hard = unlimited
// Processes            : Soft = 30242, Hard = 30242
// Open files           : Soft = 1048576, Hard = 1048576
// Locked memory        : Soft = 1019432960, Hard = 1019432960
// Address space        : Soft = unlimited, Hard = unlimited
// File locks           : Soft = unlimited, Hard = unlimited
// Pending signals      : Soft = 30242, Hard = 30242
// Message queue        : Soft = 819200, Hard = 819200
// Nice priority        : Soft = 0, Hard = 0
// Realtime priority    : Soft = 0, Hard = 0
// Realtime timeout     : Soft = unlimited, Hard = unlimited