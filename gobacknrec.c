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
    int welcomeSocket, newSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addr_size;
    int expected_rn = 0;

    srand(time(0)); // for packet loss simulation

    welcomeSocket = socket(AF_INET, SOCK_STREAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5600);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(welcomeSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
    listen(welcomeSocket, 5);

    printf("Receiver started...\n");

    addr_size = sizeof(clientAddr);
    newSocket = accept(welcomeSocket, (struct sockaddr *)&clientAddr, &addr_size);

    while (1) {
        Frame recv_frame;
        memset(&recv_frame, 0, sizeof(Frame));

        int n = recv(newSocket, &recv_frame, sizeof(Frame), 0);
        if (n <= 0) break;

        // Simulated loss
        if (rand() % 10 < 3) {
            printf("[RECEIVER] Frame %d LOST\n", recv_frame.seq_no);
            continue;
        }

        if (recv_frame.seq_no == expected_rn) {
            printf("[RECEIVER] Frame %d accepted\n", recv_frame.seq_no);

            expected_rn++;
        } else {
            printf("[RECEIVER] Frame %d discarded (expected %d)\n",
                   recv_frame.seq_no, expected_rn);
        }

        printf("[RECEIVER] Sending ACK %d\n", expected_rn);
        send(newSocket, &expected_rn, sizeof(int), 0);
    }

    close(newSocket);
    close(welcomeSocket);
    return 0;
}