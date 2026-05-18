#include <stdio.h> 
#include <string.h> 
#include <unistd.h> 
#include <arpa/inet.h> 
 
int main() { 
 
    int client_fd; 
    struct sockaddr_in server; 
    char filename[1024], buffer[1024]; 
    int bytes; 
 
    client_fd = socket(AF_INET, SOCK_STREAM, 0); 
 
    server.sin_family = AF_INET; 
    server.sin_port = htons(8080); 
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); 
 
    connect(client_fd, (struct sockaddr*)&server, sizeof(server)); 
 
    printf("Enter file name: "); 
    fgets(filename, sizeof(filename), stdin); 
//    filename[strcspn(filename,"\n")] = 0; 
 
    send(client_fd, filename, strlen(filename), 0); 
 
    printf("\nSERVER RESPONSE:\n"); 
 
    while((bytes = recv(client_fd, buffer, sizeof(buffer)-1, 0))>0) 
    { 
        buffer[bytes]='\0'; 
        printf("%s", buffer); 
    } 
 
    close(client_fd); 
}