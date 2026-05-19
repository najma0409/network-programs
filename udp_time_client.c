#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Usage: %s <server_ip> <port>\n", argv[0]);
        return 1;
    }

    int sock_fd, bytes;
    struct sockaddr_in server;
    socklen_t len = sizeof(server);
    char buffer[1024];

    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(atoi(argv[2]));
    server.sin_addr.s_addr = inet_addr(argv[1]);

    // Send request to server
    strcpy(buffer, "Current time");
    sendto(sock_fd, buffer, strlen(buffer), 0,
           (struct sockaddr*)&server, len);

    // Receive time from server
    bytes = recvfrom(sock_fd, buffer, sizeof(buffer)-1, 0, NULL, NULL);
    buffer[bytes] = '\0';

    printf("Server Time: %s\n", buffer);

    close(sock_fd);
    return 0;
}
