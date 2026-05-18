#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
int main() {

    int client_fd;
    struct sockaddr_in server;
    char buffer[1024];
    int bytes;

    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(client_fd, (struct sockaddr*)&server, sizeof(server));
    printf("CONNECTED TO SERVER\n");

    while (1) {
        printf("CLIENT: ");
        fgets(buffer, sizeof(buffer), stdin);
        send(client_fd, buffer, strlen(buffer), 0);

        bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        buffer[bytes] = '\0';
        printf("SERVER: %s\n", buffer);
    }
    close(client_fd);
    return 0;
}
