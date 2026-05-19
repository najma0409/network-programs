#include<stdio.h>
#include<unistd.h>
#include<arpa/inet.h>


int main(){
        int r1,c1,r2,c2,a[10][10],b[10][10],result[10][10];
        int client_fd;
        struct sockaddr_in server;

        client_fd=socket(AF_INET,SOCK_STREAM,0);
        server.sin_family=AF_INET;
        server.sin_port=htons(8091);
        server.sin_addr.s_addr=inet_addr("127.0.0.1");

        connect(client_fd,(struct sockaddr*)&server,sizeof(server));

        printf("enter row and column of matrix1\n");
        scanf("%d%d",&r1,&c1);
        printf("enter row and column of matrix2\n");
        scanf("%d%d",&r2,&c2);
        printf("enter matrix1\n");
        for(int i=0;i<r1;i++)
        {
                for(int j=0;j<c1;j++)
                {
                        scanf("%d",&a[i][j]);
                }
        }
        printf("enter matrix2\n");
        for(int i=0;i<r2;i++)
        {
                for(int j=0;j<c2;j++)
                {
                        scanf("%d",&b[i][j]);
                }
        }


        send(client_fd,&r1,sizeof(r1),0);
        send(client_fd,&c1,sizeof(c1),0);
        send(client_fd,&r2,sizeof(r2),0);
        send(client_fd,&c2,sizeof(c2),0);
        send(client_fd,a,sizeof(a),0);
        send(client_fd,b,sizeof(b),0);


        recv(client_fd,result,sizeof(result),0);
        printf("result : \n");

        for(int i=0;i<r1;i++)
        {
                for(int j=0;j<c2;j++)
                {
                        printf("%d  ",result[i][j]);
                }
                printf("\n");
        }

        close(client_fd);
        return 0;
}
