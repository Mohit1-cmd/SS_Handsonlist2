/*
============================================================================
Name : 22a.c
Author : Mohit Khapekar
Description : 22. Write a program to wait for data to be written into FIFO within 10 seconds, use select
system call with FIFO.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>

int main() {
    char *fifo_name = "myfifo";
    int fd;
    char buffer[100];

    // Create FIFO if it doesn't exist
    if (mkfifo(fifo_name, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        exit(1);
    }

    // Open FIFO for reading (non-blocking)
    fd = open(fifo_name, O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Setup select
    fd_set readfds;
    struct timeval timeout;

    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);

    timeout.tv_sec = 10;   // wait 10 seconds
    timeout.tv_usec = 0;

    printf("Waiting for data in FIFO (10 seconds)...\n");

    int ret = select(fd + 1, &readfds, NULL, NULL, &timeout);

    if (ret == -1) {
        perror("select");
        close(fd);
        exit(1);
    } else if (ret == 0) {
        printf("Timeout! No data written into FIFO.\n");
    } else {
        if (FD_ISSET(fd, &readfds)) {
            int n = read(fd, buffer, sizeof(buffer));
            if (n > 0) {
                buffer[n] = '\0';
                printf("Data received from FIFO: %s\n", buffer);
            } else {
                printf("No data read (writer closed FIFO).\n");
            }
        }
    }

    close(fd);
    return 0;
}

//=================================================================================================
// Output
// While no input is given
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/22a.c$ ./22a
// Waiting for data in FIFO (10 seconds)...
// Timeout! No data written into FIFO.

//While input is provided
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/22a.c$ ./22a
// Waiting for data in FIFO (10 seconds)...
// Data received from FIFO: Hello via FIFO