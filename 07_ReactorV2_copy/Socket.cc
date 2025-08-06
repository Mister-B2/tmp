#include "Socket.hpp"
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

namespace wd
{

Socket::Socket()
{
    _fd = socket(AF_INET, SOCK_STREAM, 0);
    if(_fd < 0) {
        perror("socket");
    }
}

Socket::Socket(int fd)
: _fd(fd)
{}

Socket::~Socket()
{
    close(_fd);
}

void Socket::shutdownWrite()
{
    //主动断开连接时调用，只关闭写端
    shutdown(_fd, SHUT_WR);
}

}//end of namespace wd
