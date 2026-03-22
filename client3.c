// client3.c

#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>

#define PORT 8080

int main() {
    int client_fd;
    struct sockaddr_in serv_addr;
    char message[100];
    char buffer[1024];

    // 1. Create socket
    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Clear structure
    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IP address
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Invalid address");
        close(client_fd);
        return 1;
    }

    // 2. Connect to server
    if (connect(client_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection failed");
        close(client_fd);
        return 1;
    }

    printf("Connected to server. Type 'exit' to quit.\n");

    while (1) {
        printf("Enter message from client: ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = 0;   // remove newline

        // Send message
        if (send(client_fd, message, strlen(message), 0) < 0) {
            perror("Send failed");
            break;
        }

        if (strcmp(message, "exit") == 0) {
            printf("Closing connection...\n");
            break;
        }

        // Receive reply
        memset(buffer, 0, sizeof(buffer));
        int valread = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

        if (valread <= 0) {
            printf("Server disconnected.\n");
            break;
        }

        buffer[valread] = '\0';
        printf("Received from server: %s\n\n", buffer);

        if (strcmp(buffer, "exit") == 0) {
            printf("Server terminated connection.\n");
            break;
        }
    }

    close(client_fd);
    return 0;
}