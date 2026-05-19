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
    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    struct Frame frame;

    int ack;
    int i;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(1234);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Sender started...\n\n");

    for (i = 0; i < 5; i++) {

        frame.seq = i;

        sprintf(frame.data, "Packet %d", i);

    resend:

        printf("Sending Frame %d : %s\n",
               frame.seq, frame.data);

        sendto(sockfd, &frame, sizeof(frame), 0,
               (struct sockaddr*)&server, len);

        fd_set set;
        struct timeval timeout;

        FD_ZERO(&set);
        FD_SET(sockfd, &set);

        timeout.tv_sec = 2;
        timeout.tv_usec = 0;

        int rv = select(sockfd + 1, &set, NULL, NULL, &timeout);

        if (rv == 0) {
            printf("!! TIMEOUT !! Retransmitting...\n\n");
            goto resend;
        }

        recvfrom(sockfd, &ack, sizeof(ack), 0, NULL, NULL);

        printf("ACK %d received\n\n", ack);
    }

    close(sockfd);

    return 0;
}
