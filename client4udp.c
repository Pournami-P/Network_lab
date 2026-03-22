#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT 3004

int main() {
    int sockfd;
    char buffer[1024];
    struct sockaddr_in server;
    socklen_t len;

    // 1️⃣ Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // 2️⃣ Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 3️⃣ Get message from user
    printf("Enter message: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = 0;  

    // 4️⃣ Send to server
    sendto(sockfd, buffer, strlen(buffer), 0,
           (struct sockaddr*)&server, sizeof(server));

    // 5️⃣ Receive reply
    len = sizeof(server);
    int n = recvfrom(sockfd, buffer, sizeof(buffer)-1, 0,
                     (struct sockaddr*)&server, &len);

    buffer[n] = '\0';
    printf("Reply from server: %s\n", buffer);

    close(sockfd);
    return 0;
}