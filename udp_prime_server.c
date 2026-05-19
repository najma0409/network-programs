#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int isPrime(int n) {
    if(n < 2)
        return 0;

    for(int i = 2; i <= n/2; i++) {
        if(n % i == 0)
            return 0;
    }

    return 1;
}

int main() {

    int sockfd, num;
    struct sockaddr_in server, client;
    char buffer[1024];
    socklen_t len = sizeof(client);
    int bytes;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&server, sizeof(server));

    printf("UDP SERVER WAITING...\n");

    while(1) {

        recvfrom(sockfd, &num, sizeof(num), 0,
                        (struct sockaddr*)&client, &len);

        printf("Number received from client: %d\n", num);

        if(isPrime(num)) {

            sprintf(buffer, "%d is a PRIME number", num);

        } else {

            char temp[100];
            sprintf(buffer, "Factors of %d: ", num);

            for(int i=1;i<=num;i++) {
                if(num % i == 0) {
                    sprintf(temp, "%d ", i);
                    strcat(buffer, temp);
                }
            }
        }

        sendto(sockfd, buffer, strlen(buffer), 0,
               (struct sockaddr*)&client, len);
    }

    close(sockfd);
}
