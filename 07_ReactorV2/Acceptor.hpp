#ifndef ACCEPTOR_HPP
#define ACCEPTOR_HPP
#include "InetAddress.hpp"
#include "Socket.hpp"

//Acceptor: 实现连绑定和监听，并在需要时 接收 完成三次握手的管道

class Acceptor{
public:
    Acceptor(unsigned int port, const char*ip);
    void ready();
    int accept();
private:
    void setReuseAddr(bool jud = true);
    void bind();
    void listen();

    void setReusePort(bool jud);
private:
    InetAddress _addr;
    Socket _sock;
};

Acceptor::Acceptor(unsigned int port, const char*ip)
:_addr(port,ip)
,_sock()//构造函数 有对应函数
{}

int Acceptor::accept(){
    int netfd = ::accept(_sock.fd(), nullptr, nullptr);
    if (netfd<0){
        perror("accept");
    }
    return netfd;
}

//将bind和listen实现了
void Acceptor::ready(){
    bind();
    listen();
}
//ret的判断，返回值 怎么知道 什么值代表什么意思
void Acceptor::bind(){
    int ret = ::bind(_sock.fd(),(const struct sockaddr*)&_addr,sizeof(_addr));
    if (ret < 0){
        perror("bind");
    }
}

void Acceptor::listen(){
    int ret = ::listen(_sock.fd(),10);
    if (ret < 0){
        perror("listen");
    }
}

//设置网络地址可以重用
void Acceptor::setReuseAddr(bool jud)
{
    int value = jud;
    int ret = setsockopt(_sock.fd(),
                         SOL_SOCKET,
                         SO_REUSEADDR,
                         &value,
                         sizeof(value));
    if(ret < 0) {
        perror("setsockopt");
    }
}

//设置端口可以重用
void Acceptor::setReusePort(bool jud)
{
    int value = jud;
    int ret = setsockopt(_sock.fd(),
                         SOL_SOCKET,
                         SO_REUSEPORT,
                         &value,
                         sizeof(value));
    if(ret < 0) {
        perror("setsockopt");
    }
}

#endif