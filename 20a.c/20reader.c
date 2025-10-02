/*
============================================================================
Name : 20reader.c
Author : Mohit Khapekar
Description : 20. Write two programs so that both can communicate by FIFO -Use one way communication.
Date: 18th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    int fd;
    char buffer[100];

    // Open FIFO for reading
    fd = open("myfifo", O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Read message
    read(fd, buffer, sizeof(buffer));
    printf("Reader received: %s\n", buffer);

    close(fd);
    return 0;
}


//====================================================================================================
//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/20a.c$ ./20reader
// Reader received: Hello from Writer process!