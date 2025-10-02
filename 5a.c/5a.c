/*
============================================================================
Name : 5a.c
Author : Mohit Khapekar
Description : 5. Write a program to print the system limitation of
                    a. maximum length of the arguments to the exec family of functions.
                    b. maximum number of simultaneous process per user id.
                    c. number of clock ticks (jiffy) per second.
                    d. maximum number of open files
                    e. size of a page
                    f. total number of pages in the physical memory
                    g. number of currently available pages in the physical memory.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <limits.h>

int main() {
    long val;

    // a. Maximum length of the arguments to exec family of functions
    val = sysconf(_SC_ARG_MAX);
    if (val == -1) perror("sysconf(_SC_ARG_MAX)");
    else printf("a. Max length of arguments to exec family: %ld\n", val);

    // b. Maximum number of simultaneous processes per user ID
    val = sysconf(_SC_CHILD_MAX);
    if (val == -1) perror("sysconf(_SC_CHILD_MAX)");
    else printf("b. Max number of simultaneous processes per user ID: %ld\n", val);

    // c. Number of clock ticks (jiffy) per second
    val = sysconf(_SC_CLK_TCK);
    if (val == -1) perror("sysconf(_SC_CLK_TCK)");
    else printf("c. Number of clock ticks per second: %ld\n", val);

    // d. Maximum number of open files
    val = sysconf(_SC_OPEN_MAX);
    if (val == -1) perror("sysconf(_SC_OPEN_MAX)");
    else printf("d. Max number of open files: %ld\n", val);

    // e. Size of a page
    val = sysconf(_SC_PAGESIZE);
    if (val == -1) perror("sysconf(_SC_PAGESIZE)");
    else printf("e. Size of a page: %ld bytes\n", val);

    // f. Total number of pages in the physical memory
    val = sysconf(_SC_PHYS_PAGES);
    if (val == -1) perror("sysconf(_SC_PHYS_PAGES)");
    else printf("f. Total number of physical pages: %ld\n", val);

    // g. Number of currently available pages in the physical memory
    val = sysconf(_SC_AVPHYS_PAGES);
    if (val == -1) perror("sysconf(_SC_AVPHYS_PAGES)");
    else printf("g. Available physical pages: %ld\n", val);

    return 0;
}

//=======================================================================
//Output
// Write a program to print the system limitation of
// a. maximum length of the arguments to the exec family of functions.
// b. maximum number of simultaneous process per user id.
// c. number of clock ticks (jiffy) per second.
// d. maximum number of open files
// e. size of a page
// f. total number of pages in the physical memory
// g. number of currently available pages in the physical memory.