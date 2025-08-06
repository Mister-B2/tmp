#ifndef SOCKET_HPP
#define SOCKET_HPP
#include "Noncopyable.hpp"
#include <stdio.h>
#include <string.h>
#include <cstdlib>
#include <sys/socket.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <sys/epoll.h>

class Socket:public Noncopyable{
public:
    Socket();
    Socket(int fd);//为什么会有传int的
                //因为可能有赋值，将别的管道号交给了该sock
                //本次不管
    ~Socket();
    int fd();
    void shutdownWrite();
private:
    int _fd;
};

Socket::Socket()
:_fd(socket(AF_INET,SOCK_STREAM,0))
{
    if(_fd < 0){
        perror("socket");
    }
}
Socket::Socket(int fd)
:_fd(fd)
{}

//这咋关
//管道关的方法
Socket::~Socket(){
    close(_fd);
}

int Socket::fd(){
    return _fd;
}

//一个数字关啥啊，咋关
//这不是一个数字，这是一个 由数字控制的管道
void Socket::shutdownWrite(){
    //Socket类有成员函数shutdownWrite()，主动关闭写端
    shutdown(_fd, SHUT_WR);
}
#endif