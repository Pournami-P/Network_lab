//TCP Socket Communication using Client–Server model
// server3.c

#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address, client;
    socklen_t addrlen = sizeof(client);
    char buffer[1024];
    char message[100];
    int opt = 1;

    // 1. Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // 2. Set socket options
    if (setsockopt(server_fd, SOL_SOCKET,
                   SO_REUSEADDR,
                   &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Clear structure
    memset(&address, 0, sizeof(address));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // 3. Bind
    if (bind(server_fd, (struct sockaddr *)&address,
             sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // 4. Listen
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // 5. Accept
    new_socket = accept(server_fd,
                        (struct sockaddr *)&client,
                        &addrlen);

    if (new_socket < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Client connected.\n");

    while (1) {
        memset(buffer, 0, sizeof(buffer));

        int valread = recv(new_socket, buffer, sizeof(buffer) - 1, 0);

        if (valread <= 0) {
            printf("Client disconnected.\n");
            break;
        }

        buffer[valread] = '\0';
        printf("Received from client: %s\n", buffer);

        if (strcmp(buffer, "exit") == 0) {
            printf("Client requested termination.\n");
            break;
        }

        printf("Enter message from server: ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = 0;

        send(new_socket, message, strlen(message), 0);

        if (strcmp(message, "exit") == 0) {
            printf("Server closing connection.\n");
            break;
        }
    }

    close(new_socket);
    close(server_fd);

    return 0;
}