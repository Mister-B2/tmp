#ifndef SOCKETIO_HPP
#define SOCKETIO_HPP
#include <string.h>
#include <stdio.h>                                                                        
#include <string.h>
#include <cstdlib>
#include <sys/socket.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <sys/epoll.h>

class SocketIO{
public:
    SocketIO();
    void change(int fd);
    int readn(char *buff, int len);
    int sendn(char* buff, int len);

private:
    int _fd;
};

void SocketIO::change(int fd){
    _fd = fd;
}

int SocketIO::readn(char *buff, int len){
    //读取n个
    int sum = len;
    while (sum > 0){
        int ret = read(_fd,buff, sizeof(buf),0);

    }

}

#endif