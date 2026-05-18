#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
int main() {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    char buffer[1024];
    socklen_t len = sizeof(client);
    int bytes;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server, sizeof(server));
    listen(server_fd, 1);
    printf("SERVER WAITING FOR CONNECTION !!!!\n");
    client_fd = accept(server_fd, (struct sockaddr*)&client, &len);
    printf("CLIENT CONNECTED\n");

    while (1) {
        bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        buffer[bytes] = '\0';
        printf("CLIENT: %s\n", buffer);
        printf("SERVER: ");
        fgets(buffer, sizeof(buffer), stdin);
        send(client_fd, buffer, strlen(buffer), 0);
    }

    close(client_fd);
    close(server_fd);
        return 0;
}