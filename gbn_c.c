#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<time.h>
#include<sys/select.h>

#define PORT 8080

int main()
{
    int csock;
    struct sockaddr_in server;
    int base = 0, next = 0, ack;
    int totalFrames, windowSize;

    printf("Enter total number of frames: ");
    scanf("%d", &totalFrames);

    printf("Enter window size: ");
    scanf("%d", &windowSize);

    csock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(csock, (struct sockaddr*)&server, sizeof(server));

    while(base < totalFrames)
    {
        while(next < base + windowSize && next < totalFrames)
        {
            printf("Sending Frame %d\n", next);
            send(csock, &next, sizeof(next), 0);
            next++;
        }

        fd_set readfds;
        struct timeval tv;

        FD_ZERO(&readfds);
        FD_SET(csock, &readfds);

        tv.tv_sec = 3;
        tv.tv_usec = 0;

        int activity = select(csock + 1, &readfds, NULL, NULL, &tv);

        if(activity > 0)
        {
            recv(csock, &ack, sizeof(ack), 0);
            printf("ACK received for Frame %d\n", ack);
            base = ack + 1;
        }
        else
        {
            printf("Timeout! Resending from Frame %d\n", base);
            next = base;
        }

        sleep(1);
    }

    int end = -1;
    send(csock, &end, sizeof(end), 0);

    close(csock);

    return 0;
}