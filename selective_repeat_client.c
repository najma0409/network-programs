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

    int totalFrames, windowSize;
    int base = 0, next = 0, ack;
    int sent[100] = {0};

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
            if(sent[next] == 0)
            {
                printf("Sending Frame %d\n", next);
                send(csock, &next, sizeof(next), 0);
                sent[next] = 1;
            }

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

            if(ack >= 0)
            {
                printf("ACK received for Frame %d\n", ack);

                sent[ack] = 0;

                while(sent[base] == 0 && base < next)
                {
                    base++;
                }
            }
            else
            {
                int lost = -ack;

                printf("NAK received for Frame %d\n", lost);

                printf("Resending Frame %d\n", lost);

                send(csock, &lost, sizeof(lost), 0);
            }
        }
        else
        {
            printf("Timeout! Resending pending frames\n");

            for(int i = base; i < next; i++)
            {
                if(sent[i] == 1)
                {
                    printf("Resending Frame %d\n", i);
                    send(csock, &i, sizeof(i), 0);
                }
            }
        }

        sleep(1);
    }

    int end = -1;
    send(csock, &end, sizeof(end), 0);

    close(csock);

    return 0;
}