#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {

    int sockfd;
    struct sockaddr_in server, client;
    char buffer[1024];
    socklen_t len = sizeof(client);
    int bytes;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&server, sizeof(server));

    printf("UDP SERVER WAITING FOR MESSAGES...\n");

    while (1) {


        bytes = recvfrom(sockfd, buffer, sizeof(buffer) - 1,0,(struct sockaddr*)&client, &len);

        buffer[bytes] = '\0';
        printf("CLIENT: %s\n", buffer);


        printf("SERVER: ");
        fgets(buffer, sizeof(buffer), stdin);

        sendto(sockfd, buffer, strlen(buffer), 0,(struct sockaddr*)&client,len);
    }

    close(sockfd);
    return 0;
}
