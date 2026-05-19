#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s <port>\n", argv[0]);
        return 1;
    }

    int sock_fd, bytes;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);
    char buffer[1024];
    char time_buffer[1024];

    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(atoi(argv[1]));   // Port from command line
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sock_fd, (struct sockaddr*)&server, sizeof(server));

    printf("UDP Time Server running on port %s...\n", argv[1]);

    while (1) {

        bytes = recvfrom(sock_fd, buffer, sizeof(buffer)-1, 0,
                         (struct sockaddr*)&client, &len);

        buffer[bytes] = '\0';
        printf("Request from client: %s\n", buffer);

        // Get system time
        time_t current_time;
        time(&current_time);
        strcpy(time_buffer, ctime(&current_time));

        // Send time back to client
        sendto(sock_fd, time_buffer, strlen(time_buffer), 0,
               (struct sockaddr*)&client, len);
    }

    close(sock_fd);
    return 0;
}
