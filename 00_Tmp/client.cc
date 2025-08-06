#include <stdio.h>                                                                        
#include <string.h>
#include <cstdlib>
#include <sys/socket.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <sys/epoll.h>
int main()
{
    int clientfd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8000);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");//代表本机地址

    int ret = connect(clientfd, (const struct sockaddr*)&serveraddr, sizeof(serveraddr));

    //通过select监听clientfd和标准输入
    fd_set readset;
    FD_ZERO(&readset);
    char buff[1024] = {0};

    while(1) {
        FD_ZERO(&readset);
        FD_SET(clientfd, &readset);
        FD_SET(STDIN_FILENO, &readset);

        int nready = select(clientfd + 1, &readset, NULL, NULL, NULL);

        if(FD_ISSET(STDIN_FILENO, &readset)) {
			
            memset(buff, 0, sizeof(buff));
			//注意: 要经常做,防止有一些脏数据影响结果

            ret = read(STDIN_FILENO, buff, sizeof(buff));
            //注意：使用read接收数据时，会包含'\n'
			
            //长度减1之后，不会发送'\n'
            ret = send(clientfd, buff, strlen(buff) - 1, 0);
        } 

        if(FD_ISSET(clientfd, &readset)) {
            //服务器给客户端发数据了
            memset(buff, 0, sizeof(buff));
            ret = recv(clientfd, buff, sizeof(buff), 0);
            printf("%s\n",buff);
        }
    }
    //断开连接
    close(clientfd);
    return 0;
}


