#ifndef TCPCONNECTION_HPP
#define TCPCONNECTION_HPP
#include "Socket.hpp"
#include "SocketIO.hpp"
#include "InetAddress.hpp"


//TcpConnection怎么还会包含InetAddress getLocalAddress()；getPeerAddress();奇怪的函数
//这两个函数可以通过 通道号 可以得到发送端的 sockaddrIO绑定了IO和端口信息
//                             还有接收端  sockaddrIO（绑定了IO和端口信息）
class TcpConnection{
public:
    //SocketIO需要fd
    TcpConnection(int fd);
    string receive();
    void send(const string& buf);
    void shutdown();
    bool isClose();
    string toString(); //为了放入ip端口->ip端口

private:
    InetAddress getLocalAddress();
    InetAddress getPeerAddress();

private:
    Socket _sock;
    SocketIO _socketIO;


    InetAddress _localAddr;//要ip和端口号,InetAddress怎么初始化
    InetAddress _peerAddr;

};


TcpConnection::TcpConnection(int fd)
:_sock(fd)
,_socketIO(fd)
,_localAddr(getLocalAddress())
,_peerAddr(getPeerAddress())
{}

//有专门的函数 获取其本地端的 IP 地址和端口号。（只需要给通道号
InetAddress TcpConnection::getLocalAddress(){
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);
    int ret = getsockname(_sock.fd(),(struct sockaddr*)&addr, &len);
    if (ret <0){
        perror("getsockname");
    }
    return InetAddress(addr);//为此还特地写一个构造函数
}
//有专门的函数 获取通信对方的 IP 地址和端口号。
InetAddress TcpConnection::getPeerAddress(){
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);

    int ret = getpeername(_sock.fd(),(struct sockaddr*)&addr,&len);
    if (ret < 0){
        perror("getpeername");
    }
    return InetAddress(addr);
}



string TcpConnection::receive(){
    char buff[100];
    int ret = _socketIO.readline(buff,100);
    //return buff;
    return string(buff, ret);
    //利用字符数组 buff 和长度 ret 构造一个临时的 std::string 对象
}
void TcpConnection::send(const string& buf){
    int len = _socketIO.sendn(buf.c_str(),buf.length());
    //怎么一下string，一下char*啊
}

//关闭是关哪个啊？？
//把_sock关了
void TcpConnection::shutdown(){
    _sock.shutdownWrite();
}

//isclose是判断谁的，为什么要判断
//判断Tcp连接是否存在，通过让_fd接收数据 间接 判断服务器和客户端 是不是连接
bool TcpConnection::isClose(){
    //任意搞一个buf，看能不能接收
    char buff[20] ={0};
    return recv(_sock.fd(),buff, sizeof(buff),MSG_PEEK) == 0;
}
#endif