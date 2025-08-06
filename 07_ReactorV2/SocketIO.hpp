#ifndef SOCKETIO_HPP
#define SOCKETIO_HPP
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

class SocketIO{
public:
    SocketIO(int fd);
    int readline(char *buff,int max);
    int readn(char* buff, int len);
    int sendn(const char *buff, int len);


    //暂时不知道写的原因
    //专门写了一个recv的MSG_PEEK类型，离谱！
    //方便将 实现函数+判断条件一起写到自定义函数中

    int recvPeek(char *buff, int max);//先跳
private:
    int _fd;
};
SocketIO::SocketIO(int fd)
:_fd(fd)
{}

//当TcpConnetion时接收，就是接收直到\n
//也就是说Tcp 在调用receive时用readline接收
//那你的buf和max谁传的？上一层传的
// * 接收时要注意，确保长数据可以一个不漏的接收 *
//待改
int SocketIO::readline(char *buff,int max){
    //读取一行要注意，直到检测到\n，主要是应对文件
    //假设共输出两次，第一次无\n， 第二次中间有\n
    
    //读取数据但不提取，
    //增加一个备用的
    char tbuf[max] = {0};

    int true_max = max - 1;
    recv(_fd,tbuf,true_max,MSG_PEEK);

    for (int i = 0; i < true_max; i++){
        //如果监测到\n则可以，提取对应长度的数据，放入buff中
        //如果一直没有检测到，就可以全部放入buf中
        if(tbuf[i]  == '\n'){
            //这里的读取其实就是接收
            readn(buff,i + 1);//共接收0~i的值，收入了\n
            return i + 1;
        }
    }

    //超过了buf能接收的最大长度，那就直接全部接收呗
    //问题：有字符串\0的问题
    //一开始就让字符串最多可接受max-1; //未写
    
    int ret = recv(_fd,buff,true_max,0);

    if (ret < 0){
        perror("ret");
    }

    buff[true_max] = '\0';
    
    return true_max;
}

int SocketIO::readn(char* buff, int len){
    int ret = recv(_fd,buff,len,0);
    if (ret < 0){
        perror("recv");
    }
    return len;
}

int SocketIO::sendn(const char *buff, int len){
    int ret = send(_fd,buff,strlen(buff),0);
    return ret;
}
#endif