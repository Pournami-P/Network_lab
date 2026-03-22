#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main()
{
    char buf[100];
    int k;
    socklen_t len;
    int sock_desc;
    struct sockaddr_in server,client;
    time_t T;
    char* S;

    sock_desc = socket(AF_INET, SOCK_DGRAM, 0);
    if(sock_desc == -1)
        printf("Error in socket creation\n");

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(3004);

    k = bind(sock_desc, (struct sockaddr*)&server, sizeof(server));
    if(k == -1)
        printf("Error in binding\n");
    else 
        printf("Bind successfully...\n");

    while(1) 
    {
        len = sizeof(client);

        recvfrom(sock_desc, buf, 100, 0,
                 (struct sockaddr*)&client, &len);

        printf("Client: %s", buf);

        if(strncmp(buf, "time", 4) == 0) 
        {
            T = time(NULL);
            S = ctime(&T);

            sendto(sock_desc, S, strlen(S), 0,
                   (struct sockaddr*)&client , len);
        }
        else
        {
            printf("Server: ");
            fgets(buf, 100, stdin);

            sendto(sock_desc, buf, strlen(buf), 0,
                   (struct sockaddr*)&client , len);
        }
    }

    close(sock_desc);
    return 0;
}