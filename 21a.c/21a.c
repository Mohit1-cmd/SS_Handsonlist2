/*
============================================================================
Name : 21a.c
Author : Mohit Khapekar
Description : 21. Write two programs so that both can communicate by FIFO -Use two way communications.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

int main() {
    char *fifo1 = "fifo1";
    char *fifo2 = "fifo2";

    // Create the FIFOs if they don’t exist
    mkfifo(fifo1, 0666);
    mkfifo(fifo2, 0666);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid > 0) {
        // ---------------- Parent Process ----------------
        int fdw, fdr;
        char parent_msg[] = "Hello from Parent!";
        char buffer[100];

        // Open FIFO1 for writing, FIFO2 for reading
        fdw = open(fifo1, O_WRONLY);
        fdr = open(fifo2, O_RDONLY);

        // Write to child
        write(fdw, parent_msg, strlen(parent_msg) + 1);
        printf("Parent sent: %s\n", parent_msg);

        // Read from child
        read(fdr, buffer, sizeof(buffer));
        printf("Parent received: %s\n", buffer);

        close(fdw);
        close(fdr);
    } else {
        // ---------------- Child Process ----------------
        int fdr, fdw;
        char child_msg[] = "Hello from Child!";
        char buffer[100];

        // Open FIFO1 for reading, FIFO2 for writing
        fdr = open(fifo1, O_RDONLY);
        fdw = open(fifo2, O_WRONLY);

        // Read from parent
        read(fdr, buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);

        // Write to parent
        write(fdw, child_msg, strlen(child_msg) + 1);
        printf("Child sent: %s\n", child_msg);

        close(fdr);
        close(fdw);
    }

    return 0;
}


//================================================================================================
// Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/21a.c$ ./21a
// Parent sent: Hello from Parent!
// Child received: Hello from Parent!
// Child sent: Hello from Child!
// Parent received: Hello from Child!