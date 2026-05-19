#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

struct Frame {
    int seq;
    char data[100];
};

int main() {
    int sockfd;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    struct Frame frame;
    int ack;
    int expected = 0;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(1234);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&server, sizeof(server));

    printf("Receiver running on port 1234\n");

    while (1) {

        recvfrom(sockfd, &frame, sizeof(frame), 0,
                 (struct sockaddr*)&client, &len);

        printf("Received Frame %d | Data: %s\n",
               frame.seq, frame.data);

        // Simulate packet loss
        if (rand() % 4 == 0) {
            printf("[Packet Loss] ACK %d not sent\n", frame.seq);
            continue;
        }

        ack = frame.seq;

        printf("-> Sending ACK %d\n", ack);

        sendto(sockfd, &ack, sizeof(ack), 0,
               (struct sockaddr*)&client, len);
    }

    close(sockfd);

    return 0;
}