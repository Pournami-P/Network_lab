#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<netinet/in.h>

int main(){

    int server_fd,new_socket,len,i,flag;
    struct sockaddr_in client,address;
    socklen_t addrlen = sizeof(client);

    char message[100];
    char buffer[1024];

    server_fd = socket(AF_INET,SOCK_STREAM,0);

    if(server_fd < 0){
        perror("Socket Error");
        exit(EXIT_FAILURE);
    }

    memset(&address,0,sizeof(address));

    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd,(struct sockaddr*)&address,sizeof(address));

    listen(server_fd,3);

    printf("Server Listening...\n");

    new_socket = accept(server_fd,(struct sockaddr*)&client,&addrlen);

    printf("Client connected\n");

    while(1){

        memset(buffer,0,sizeof(buffer));

        int valread = recv(new_socket,buffer,sizeof(buffer)-1,0);

        if(valread <= 0){
            printf("Client disconnected\n");
            break;
        }

        buffer[valread] = '\0';

        printf("Message from client: %s\n",buffer);

        if(strcmp(buffer,"exit")==0){
            printf("Client terminated\n");
            break;
        }

        len = strlen(buffer);
        flag = 0;

        for(i=0;i<len/2;i++){
            if(buffer[i] != buffer[len-i-1]){
                flag = 1;
                break;
            }
        }

        if(flag == 0)
            strcpy(message,"Palindrome");
        else
            strcpy(message,"Not Palindrome");

        send(new_socket,message,strlen(message),0);
    }

    close(new_socket);
    close(server_fd);

    return 0;
}

