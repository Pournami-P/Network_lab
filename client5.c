#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    char buf[100];
    int k;
    int sock_desc;
    socklen_t len;
    struct sockaddr_in client;

    sock_desc = socket(AF_INET, SOCK_DGRAM, 0);
    if(sock_desc == -1)
        printf("Error in socket creation\n");

    client.sin_family = AF_INET;
    client.sin_addr.s_addr = inet_addr("127.0.0.1");
    client.sin_port = htons(3004);

    while(1) 
    {
        printf("Client: ");
        fgets(buf, 100, stdin);

        if(strncmp(buf, "exit", 4) == 0) 
        {
            printf("Connection closed.\n");
            break;
        }

        k = sendto(sock_desc, buf, strlen(buf), 0,
                   (struct sockaddr*)&client , sizeof(client));

        len = sizeof(client);

        recvfrom(sock_desc, buf, 100, 0,
                 (struct sockaddr*)&client, &len);

        printf("Server: %s", buf);
    }

    close(sock_desc);
    return 0;
}