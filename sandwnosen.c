#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

typedef struct {
    int seq_no;
} Frame;

int main() {
    int client;
    struct sockaddr_in servAddr;
    int n, sn = 0;

    printf("Enter number of frames: ");
    scanf("%d", &n);

    client = socket(AF_INET, SOCK_STREAM, 0);

    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(5600);
    servAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(client, (struct sockaddr*)&servAddr, sizeof(servAddr));

    struct timeval timeout = {2, 0};
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    while (sn < n) {
        Frame f;
        f.seq_no = sn;

        printf("\nSending frame %d\n", sn);
        send(client, &f, sizeof(f), 0);

        int ack;

        if (recv(client, &ack, sizeof(int), 0) > 0) {
            if (ack == sn + 1) {
                printf("Ack received for frame %d\n", sn);
                sn++;
            }
        } else {
            printf("Timeout... Resending frame %d\n", sn);
        }
    }

    printf("\nAll frames sent successfully\n");

    close(client);
    return 0;
}   