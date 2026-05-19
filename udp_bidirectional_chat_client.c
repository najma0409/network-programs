#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {

    int sockfd;
    struct sockaddr_in server;
    char buffer[1024];
    socklen_t len = sizeof(server);
    int bytes;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("UDP CLIENT STARTED...\n");

    while (1) {

        printf("CLIENT: ");
        fgets(buffer, sizeof(buffer), stdin);

        sendto(sockfd, buffer, strlen(buffer), 0,(struct sockaddr*)&server, len);

        bytes = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,NULL, NULL);

        buffer[bytes] = '\0';
        printf("SERVER: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}
