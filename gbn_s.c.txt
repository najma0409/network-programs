#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<time.h>

#define PORT 8080

int main()
{
    int ssock, csock;
    struct sockaddr_in server, client;
    socklen_t len;
    int frame, ack, expected = 0;

    ssock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    bind(ssock, (struct sockaddr*)&server, sizeof(server));

    listen(ssock, 5);

    printf("Server Waiting...\n");

    len = sizeof(client);

    csock = accept(ssock, (struct sockaddr*)&client, &len);

    srand(time(0));

    while(1)
    {
        recv(csock, &frame, sizeof(frame), 0);

        if(frame == -1)
            break;

        printf("Received Frame %d\n", frame);

        if(frame == expected)
        {
            int loss = rand() % 3;

            if(loss == 0)
            {
                printf("ACK Lost for Frame %d\n", frame);
            }
            else
            {
                ack = frame;
                printf("Sending ACK %d\n", ack);
                send(csock, &ack, sizeof(ack), 0);
                expected++;
            }
        }
        else
        {
            ack = expected - 1;
            printf("Out of Order Frame. Sending ACK %d\n", ack);
            send(csock, &ack, sizeof(ack), 0);
        }

        sleep(1);
    }

    close(csock);
    close(ssock);

    return 0;
}