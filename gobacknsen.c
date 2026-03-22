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
    int WINDOW_SIZE, MAX_FRAMES;
    int base = 0, next_seq = 0;

    printf("Enter number of frames: ");
    scanf("%d", &MAX_FRAMES);

    printf("Enter window size: ");
    scanf("%d", &WINDOW_SIZE);

    Frame window[MAX_FRAMES];

    client = socket(AF_INET, SOCK_STREAM, 0);

    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(5600);
    servAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client, (struct sockaddr *)&servAddr, sizeof(servAddr)) < 0) {
        printf("Connection failed\n");
        return 1;
    }

    struct timeval timeout = {2, 0};
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    printf("\nGo-Back-N Sender Started\n");

    while (base < MAX_FRAMES) {

        // Send frames in window
        while (next_seq < base + WINDOW_SIZE && next_seq < MAX_FRAMES) {
            window[next_seq].seq_no = next_seq;
            sprintf(window[next_seq].data, "Frame %d", next_seq);

            printf("[SENDER] Sending Frame %d\n", next_seq);
            send(client, &window[next_seq], sizeof(Frame), 0);

            next_seq++;
            sleep(1); // better visualization
        }

        // Receive ACK
        int ack_no;
        int n = recv(client, &ack_no, sizeof(int), 0);

        if (n > 0) {
            printf("[SENDER] ACK %d received\n", ack_no);

            if (ack_no > base)
                base = ack_no;
        } else {
            printf("[SENDER] Timeout! Resending from %d\n", base);
            next_seq = base;
        }
    }

    printf("\nAll frames successfully sent!\n");

    close(client);
    return 0;
}