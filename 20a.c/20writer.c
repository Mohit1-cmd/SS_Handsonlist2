/*
============================================================================
Name : 20writer.c
Author : Mohit Khapekar
Description : 20. Write two programs so that both can communicate by FIFO -Use one way communication.
Date: 18th Sept, 2025.
============================================================================
*/

//mkfifo myfifo

//writer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main() {
    int fd;
    char msg[] = "Hello from Writer process!";

    // Open FIFO for writing
    fd = open("myfifo", O_WRONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Write message
    write(fd, msg, strlen(msg)+1); // +1 for null terminator
    printf("Writer sent: %s\n", msg);

    close(fd);
    return 0;
}




//======================================================================================================
//Output
//mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/20a.c$ mkfifo myfifo

// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/20a.c$ ./20writer
// Writer sent: Hello from Writer process!