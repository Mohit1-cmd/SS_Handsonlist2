/*
============================================================================
Name : 34pthread.c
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
#include <pthread.h>

#define PORT 8080

void *handle_client(void *arg) {
    int client_sock = *(int*)arg;
    free(arg);

    char buffer[1024] = {0};
    char *reply = "Hello from pthread() server!\n";

    read(client_sock, buffer, sizeof(buffer));
    printf("Client: %s\n", buffer);

    send(client_sock, reply, strlen(reply), 0);
    close(client_sock);

    pthread_exit(NULL);
}

int main() {
    int server_fd, *client_sock;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    pthread_t tid;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) { perror("socket"); exit(1); }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind"); exit(1);
    }

    listen(server_fd, 5);
    printf("Thread-based server listening on port %d...\n", PORT);

    while (1) {
        client_sock = malloc(sizeof(int));
        *client_sock = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);
        if (*client_sock < 0) { perror("accept"); free(client_sock); continue; }

        pthread_create(&tid, NULL, handle_client, client_sock);
        pthread_detach(tid);  // auto-clean resources when thread ends
    }

    close(server_fd);
    return 0;
}

//Output
// mohitkhapekar@mohitkhapekar-ASUS-TUF-Gaming:~/Documents/SS_Hands_on_List_2_Solved/34a.c$ ./34pthread
// Thread-based server listening on port 8080...
// Client: Hi I'm Mohit again MT2025074