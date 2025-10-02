/*
============================================================================
Name : 34client.c
Author : Mohit Khapekar
Description : 34. Write a program to create a concurrent server.
                a. Use fork
                b. use pthread_create
Date: 29th Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[1024] = {0};
    char message[1024];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Connect to server on localhost
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Invalid address/Address not supported");
        return -1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection Failed");
        return -1;
    }

    printf("Connected to server. Type a message:\n");
    fgets(message, sizeof(message), stdin);

    // Send message
    send(sock, message, strlen(message), 0);

    // Read reply
    read(sock, buffer, sizeof(buffer));
    printf("Server: %s\n", buffer);

    close(sock);
    return 0;
}

// Output for fork()
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/34a.c$ ./34client
// Connected to server. Type a message:
// Hi I'm Mohit MT2025074
// Server: Hello from fork() server!

// Output for pthread_create
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/34a.c$ ./34client
// Connected to server. Type a message:
// Hi I'm Mohit again MT2025074
// Server: Hello from pthread() server!