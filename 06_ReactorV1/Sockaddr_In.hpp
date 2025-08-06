#ifndef SOCKADDR_IN_HPP
#define SOCKADDR_IN_HPP
#include <stdio.h>                                                                        
#include <string.h>
#include <cstdlib>
#include <sys/socket.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <sys/epoll.h>

class Sockaddr_In{
public:
    Sockaddr_In(const char* port,const char *ip);
    void bind();
    void listen();
    int get_listenfd();
private:
    int listen_fd;
    struct sockaddr_in serve_addr;
};

Sockaddr_In::Sockaddr_In(const char* port, const char *ip)
{
    listen_fd = socket(AF_INET,SOCK_STREAM, 0);

    serve_addr.sin_family = AF_INET;
    serve_addr.sin_port =  htons(atoi(port));
    serve_addr.sin_addr.s_addr = inet_addr(ip);
}
void  Sockaddr_In::bind(){
    int ret = ::bind(listen_fd,(struct sockaddr*)&serve_addr,sizeof(serve_addr));
    if (ret == 1){
        printf("OKK\n");
    }
	//对ret进行判断
    //return ret;
}

void Sockaddr_In::listen(){
    ::listen(listen_fd,10);
}

int Sockaddr_In::get_listenfd(){
    return listen_fd;
}
#endif


