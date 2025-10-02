/*
============================================================================
Name : 4a.c
Author : Mohit Khapekar
Description : 4. Write a program to measure how much time is taken to execute 100 getppid ( ) system call. Use time stamp counter.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

// Function to read Time Stamp Counter (TSC)
static __inline__ unsigned long long rdtsc(void) {
    unsigned hi, lo;
    __asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi));
    return ((unsigned long long)lo) | (((unsigned long long)hi) << 32);
}

int main() {
    unsigned long long start, end;
    int i;

    // Start timestamp
    start = rdtsc();

    // Perform 100 getppid() calls
    for (i = 0; i < 100; i++) {
        getppid();
    }

    // End timestamp
    end = rdtsc();

    printf("Total cycles for 100 getppid() calls: %llu\n", end - start);
    printf("Average cycles per call: %llu\n", (end - start) / 100);

    return 0;
}

//===============================================
// Output
// Total cycles for 100 getppid() calls: 106022
// Average cycles per call: 1060