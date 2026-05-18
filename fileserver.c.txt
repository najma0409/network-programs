#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <unistd.h> 
#include <arpa/inet.h> 
 
int main() { 
 
    int server_fd, client_fd; 
    struct sockaddr_in server, client; 
    socklen_t len = sizeof(client); 
    char filename[1024], buffer[1024]; 
    FILE *fp; 
 
    server_fd = socket(AF_INET, SOCK_STREAM, 0); 
 
    server.sin_family = AF_INET; 
    server.sin_port = htons(8080); 
    server.sin_addr.s_addr = INADDR_ANY; 
 
    bind(server_fd, (struct sockaddr*)&server, sizeof(server)); 
 
    listen(server_fd, 5); 
 
    printf("SERVER WAITING FOR CLIENTS...\n"); 
 
    while(1) 
    { 
        client_fd = accept(server_fd, (struct sockaddr*)&client, &len); 
 
        if(fork()==0)   // child process handles client 
        { 
            recv(client_fd, filename, sizeof(filename), 0); 
 
            printf("Client requested file: %s\n", filename); 
 
            fp = fopen(filename, "r"); 
 
            if(fp == NULL) 
            { 
                sprintf(buffer,"Process ID %d: File not found", getpid()); 
                send(client_fd, buffer, strlen(buffer),0); 
            } 
            else 
            { 
                sprintf(buffer,"Process ID %d: File found\n", getpid()); 
                send(client_fd, buffer, strlen(buffer),0); 
 
                while(fgets(buffer,sizeof(buffer),fp)!=NULL) 
                { 
                    send(client_fd, buffer, strlen(buffer),0); 
                } 
 
                fclose(fp); 
            } 
 
            close(client_fd); 
            exit(0); 
        } 
    } 
 
    close(server_fd); 
}