#include <stdio.h>                                                                        
#include <string.h>
#include <cstdlib>
#include <sys/socket.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <sys/epoll.h>
#include <ctime>
#include <map>
#define MAX_EVENT_SIZE 100
#define EPOLL_TIMEOUT 5000
using std::time_t;
using std::map;

//聊天室：特点：多个人连接，当一个人超过20s没发送数据就删除
//在epoll里面创建事件，要是该事件事件长了，就删掉
//轮询遍历：关键即使没有响应的事件也要被访问
//记录时间，一定要搞个结构体
//结构体一个fd编号一个时间
//所有的都要存一份，方便到时候遍历
struct StructInfo{
    int sockfd;
    time_t times;
};
//因为考虑到后面的删除会有删除 的操作 所以不用基于struct的数组，改用map

map<int,int> mp;

//功能一：多个 客户端 和 一个服务器 聊天，先不管超时
//功能二：超时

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

    struct epoll_event ev;
    ev.data.fd = listenfd;
    //ev.data.ptr = &StructInfo;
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
                int fd = evtArr[i].data.fd;
                if(fd == listenfd) {
                    struct sockaddr_in clientaddr;
                    socklen_t len = sizeof(clientaddr);
                    int netfd = accept(listenfd, (struct sockaddr*)&clientaddr, &len);

                    printf("Connect Sucess\n");

                    ev.data.fd = netfd;
                    
                    ev.events = EPOLLIN;//采用边缘触发
                    epoll_ctl(epfd, EPOLL_CTL_ADD, netfd, &ev);
                    //管道
                    mp[netfd] = time(nullptr);
                } 
				else {

                    //需要完成接收和转发的两个事情
                    //肯定是先接收，再根据需要转发

                    char buff[128] = {0};
                    ret = recv(fd, buff, sizeof(buff), 0);
                    printf("%s\n",buff);        
                    mp[fd] = time(nullptr);

                    if(0 == ret) {
                        ev.data.fd = fd;
                        epoll_ctl(epfd, EPOLL_CTL_DEL, fd, &ev);
                        
                        int ret = mp.erase(fd);

                        close(fd);
                        continue;
                    }
                    for (auto &pair: mp){
                        if (pair.first == fd){continue;}
                        printf("110 cur=%d send=%d send=%s\n",fd,pair.first,buff);
                        send(pair.first,buff,strlen(buff),0);
                    }
                }
            }
        }
        for(auto &pair: mp){
            if (time(nullptr) - pair.second >= 10){
                int ret = mp.erase(pair.first);
                ev.data.fd = pair.first;
                epoll_ctl(epfd,EPOLL_CTL_DEL, pair.first, &ev);
                close(pair.first);
            }
        }
    }

    close(epfd);
    close(listenfd);
    return 0;
}


