#include<stdio.h>
#include<unistd.h>
#include<arpa/inet.h>

void matrixMultiply(int r1,int c1,int r2,int c2,int a[10][10],int b[10][10],int result[10][10])
{
        for(int i=0; i<r1;i++)
        {
                for(int j=0;j<c2;j++)
                {
                        result[i][j]=0;
                        for(int k=0;k<c1;k++)
                        {
                                result[i][j]+=a[i][k]*b[k][j];
                        }
                }
        }
}

int main(){
        int r1,c1,r2,c2,a[10][10],b[10][10],result[10][10];
        int server_fd,client_fd;
        struct sockaddr_in server,client;
        socklen_t len=sizeof(client);


        server_fd=socket(AF_INET,SOCK_STREAM,0);
        server.sin_family=AF_INET;
        server.sin_port=htons(8091);
        server.sin_addr.s_addr=INADDR_ANY;




        bind(server_fd,(struct sockaddr*)&server,sizeof(server));
        listen(server_fd,1);
        printf("waiting for connection\n");
        client_fd=accept(server_fd,(struct sockaddr*)&client,&len);
        printf("connected\n");

        recv(client_fd,&r1,sizeof(r1),0);
        recv(client_fd,&c1,sizeof(c1),0);
        recv(client_fd,&r2,sizeof(r2),0);
        recv(client_fd,&c2,sizeof(c2),0);
        recv(client_fd,a,sizeof(a),0);
        recv(client_fd,b,sizeof(b),0);


        matrixMultiply(r1,c1,r2,c2,a,b,result);
        send(client_fd,result,sizeof(result),0);
        printf("product sent\n");


        close(server_fd);
        close(client_fd);
        return 0;
}
