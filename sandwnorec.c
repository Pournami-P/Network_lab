#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

typedef struct {
    int seq_no;
} Frame;

int main() {
    int sockfd, newSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addr_size;
    int expected = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5600);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    srand(time(0));

    bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(sockfd, 5);

    printf("Receiver ready...\n");

    addr_size = sizeof(clientAddr);
    newSocket = accept(sockfd, (struct sockaddr*)&clientAddr, &addr_size);

    while (1) {
        Frame f;
        int n = recv(newSocket, &f, sizeof(f), 0);
        if (n <= 0) break;

        printf("Received frame %d\n", f.seq_no);

        // simulate loss
        if (rand() % 10 < 3) {
            printf("Frame %d lost\n", f.seq_no);
            continue;
        }

        if (f.seq_no == expected) {
            printf("Accepted frame %d\n", f.seq_no);
            expected++;
        }

        printf("Sending ACK %d\n", expected);
        send(newSocket, &expected, sizeof(int), 0);
    }

    close(newSocket);
    close(sockfd);
    return 0;
}