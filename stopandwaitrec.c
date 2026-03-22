#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

typedef struct {
    int seq_no;
    char data[1024];
} Frame;

int main() {
    int sockfd, newSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addr_size;
    int rn = 0;

    srand(time(0));

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5600);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
    listen(sockfd, 5);

    printf("Receiver waiting...\n");

    addr_size = sizeof(clientAddr);
    newSocket = accept(sockfd, (struct sockaddr *)&clientAddr, &addr_size);

    while (1) {
        Frame recv_frame;

        int n = recv(newSocket, &recv_frame, sizeof(Frame), 0);
        if (n <= 0) break;

        if (rand() % 10 < 4) {
            printf("Frame lost %d\n", recv_frame.seq_no);
            continue;
        }

        printf("Received frame %d\n", recv_frame.seq_no);

        if (recv_frame.seq_no == rn) {
            printf("Accepted: %s", recv_frame.data);
            rn++;
        } else {
            printf("Discarded. Expected %d\n", rn);
        }

        printf("Sending ACK %d\n", rn);
        send(newSocket, &rn, sizeof(int), 0);
    }

    close(newSocket);
    close(sockfd);
    return 0;
}