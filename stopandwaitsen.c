#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

typedef struct {
    int seq_no;
    char data[1024];
} Frame;

int main() {
    int client;
    struct sockaddr_in servAddr;
    int sn = 0;
    char buf[1024];

    client = socket(AF_INET, SOCK_STREAM, 0);

    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(5600);
    servAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client, (struct sockaddr *) &servAddr, sizeof(servAddr)) == -1) {
        printf("Connection Failed\n");
        return 1;
    }

    struct timeval timeout = {2, 0};
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    while (1) {
        Frame send_frame;
        send_frame.seq_no = sn;

        printf("\nEnter message: ");
        fgets(buf, sizeof(buf), stdin);

        buf[strcspn(buf, "\n")] = 0;

        if (strcmp(buf, "exit") == 0) {
            break;
        }

        strncpy(send_frame.data, buf, sizeof(send_frame.data));

        printf("\n[SENDER] Sending Frame %d: %s\n", sn, send_frame.data);
        send(client, &send_frame, sizeof(Frame), 0);

        int ack_no;

        if (recv(client, &ack_no, sizeof(int), 0) > 0) {
            if (ack_no == sn + 1) {
                printf("[SENDER] ACK %d received\n", ack_no);
                sn++;
            }
        } else {
            printf("[SENDER] Timeout! Resending Frame %d\n", sn);
        }
    }

    close(client);
    return 0;
}