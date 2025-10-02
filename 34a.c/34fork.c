/*
============================================================================
Name : 34fork.c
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
#include <sys/wait.h>

#define PORT 8080

void handle_client(int client_sock) {
    char buffer[1024] = {0};
    char *reply = "Hello from fork() server!\n";

    read(client_sock, buffer, sizeof(buffer));
    printf("Client: %s\n", buffer);

    send(client_sock, reply, strlen(reply), 0);
    close(client_sock);
}

int main() {
    int server_fd, client_sock;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) { perror("socket"); exit(1); }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind"); exit(1);
    }

    listen(server_fd, 5);
    printf("Fork-based server listening on port %d...\n", PORT);

    while (1) {
        client_sock = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);
        if (client_sock < 0) { perror("accept"); continue; }

        if (fork() == 0) {  // child process
            close(server_fd); // child doesn’t need server fd
            handle_client(client_sock);
            exit(0);
        } else {
            close(client_sock); // parent doesn’t need client fd
            waitpid(-1, NULL, WNOHANG); // reap zombies
        }
    }

    close(server_fd);
    return 0;
}

//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/34a.c$ ./34fork
// Fork-based server listening on port 8080...
// Client: Hi I'm Mohit MT2025074
