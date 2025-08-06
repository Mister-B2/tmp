#include <stdio.h>                                                                        
#include <string.h>
#include <cstdlib>
#include <sys/socket.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <sys/epoll.h>
#define MAX_EVENT_SIZE 100
#define EPOLL_TIMEOUT 5000

struct UserInfo
{
    int sockfd;
    char name[20];
};


int main()
{
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);

    int on = 1;
    setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));

    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8000);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");//代表本机地址

    int ret = bind(listenfd, (const struct sockaddr*)&serveraddr, sizeof(serveraddr));

    ret = listen(listenfd, 12800);

    int epfd = epoll_create1(0);

    /* struct UserInfo userInfo; */
    /* userInfo.sockfd = listenfd; */
    /* strcpy(userInfo.name, "wangdao"); */

    struct epoll_event ev;
    ev.data.fd = listenfd;
    //ev.data.ptr = &userInfo;
    ev.events = EPOLLIN;
    ret = epoll_ctl(epfd, EPOLL_CTL_ADD, listenfd, &ev);

    struct epoll_event evtArr[MAX_EVENT_SIZE] = {0};
    while(1) {
        int nready = epoll_wait(epfd, evtArr, MAX_EVENT_SIZE, -1);
        if(nready == -1 && errno == EINTR) {
            continue;//被信号影响
        } 
		else if(nready == -1) {
            perror("epoll_wait");
        } 
		else if(0 == nready) {
            printf("epoll timeout.\n");
        } 
		else {
            for(int i = 0; i < nready; ++i) {
                int fd = evtArr[i].data.fd;//遍历数组获取就绪的文件描述符
                /* struct UserInfo * pret = (struct UserInfo*)evtArr[i].data.ptr; */
                /* int fd = pret->sockfd; */
                
                if(fd == listenfd) {
                    struct sockaddr_in clientaddr;
                    socklen_t len = sizeof(clientaddr);
                    int netfd = accept(listenfd, (struct sockaddr*)&clientaddr, &len);

                    printf("Connect Sucess\n");

                    ev.data.fd = netfd;
                    ev.events = EPOLLIN | EPOLLET;//采用边缘触发
                    //ev.events = EPOLLIN;
                    epoll_ctl(epfd, EPOLL_CTL_ADD, netfd, &ev);
                } else {
                    char buff[128] = {0};
                    ret = recv(fd, buff, sizeof(buff), MSG_PEEK);
                    if(0 == ret) {
                        ev.data.fd = fd;
                        epoll_ctl(epfd, EPOLL_CTL_DEL, fd, &ev);
                        close(fd);
                        continue;
                    }
                    //当内核接收缓冲区数据超过20个字节时才进行处理
                    printf("contents %d bytes.\n", ret);
                    if(ret >= 20) {
                        //从内核接收缓冲区中移走数据
                        ret = recv(fd, buff, sizeof(buff), 0);
                        printf("%s\n",buff);
                        ret = send(fd, buff, strlen(buff), 0);
                    }
                    
                }
            }
        }
    }

    close(epfd);
    close(listenfd);
    return 0;
}


