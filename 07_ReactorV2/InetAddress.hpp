#ifndef INET_ADDRESS_H
#define INET_ADDRESS_H 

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
#include <string>

using namespace std;

//InetAddress对第一个通道进行信息绑定
class InetAddress{
public:
    InetAddress(unsigned int port,const char *ip);
    InetAddress(const struct sockaddr_in &addr);
    string ip();
    unsigned short port();

private:
    struct  sockaddr_in _addr;
    
};

InetAddress::InetAddress(unsigned int port, const char *ip)
{
    _addr.sin_addr.s_addr = inet_addr(ip);
    _addr.sin_family = AF_INET;
    _addr.sin_port = htons(port);
}

InetAddress::InetAddress(const struct sockaddr_in & addr)
: _addr(addr)
{}

//怎么从绑定好信息的 sockaddr_in 得到里面的ip和port
string InetAddress::ip(){
     return inet_ntoa(_addr.sin_addr);
}

    
unsigned short InetAddress::port(){
    return ntohs(_addr.sin_port);
}

#endif

