#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT 3004

int main() {
    int sockfd;
    char buffer[1024];
    struct sockaddr_in server, client;
    socklen_t len;

    // 1️⃣ Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // 2️⃣ Configure server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // 3️⃣ Bind socket
    if (bind(sockfd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    printf("UDP Server listening on port %d...\n", PORT);

    // 4️⃣ Receive data from client
    len = sizeof(client);
    int n = recvfrom(sockfd, buffer, sizeof(buffer)-1, 0,
                     (struct sockaddr*)&client, &len);

    if (n < 0) {
        perror("Receive failed");
        exit(1);
    }

    buffer[n] = '\0';
    printf("Message from client: %s\n", buffer);

    // 5️⃣ Send reply to client
    char reply[] = "Message received by server";
    sendto(sockfd, reply, strlen(reply), 0,
           (struct sockaddr*)&client, len);

    close(sockfd);
    return 0;
}