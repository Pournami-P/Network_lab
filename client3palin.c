#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<netinet/in.h>
#include<string.h>

int main(){

    int client_fd;

    struct sockaddr_in serv_addr;

    char buffer[1024];
    char message[100];

    client_fd = socket(AF_INET,SOCK_STREAM,0);

    if(client_fd < 0){
        perror("Socket Error");
        return 1;
    }

    memset(&serv_addr,0,sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);

    inet_pton(AF_INET,"127.0.0.1",&serv_addr.sin_addr);

    connect(client_fd,(struct sockaddr*)&serv_addr,sizeof(serv_addr));

    while(1){

        printf("Enter string: ");
        fgets(message,sizeof(message),stdin);
        message[strcspn(message,"\n")] = 0;

        send(client_fd,message,strlen(message),0);

        if(strcmp(message,"exit")==0)
            break;

        int valread = recv(client_fd,buffer,sizeof(buffer)-1,0);
        buffer[valread] = '\0';
        printf("Server Response: %s\n",buffer);
    }

    close(client_fd);

    return 0;
}