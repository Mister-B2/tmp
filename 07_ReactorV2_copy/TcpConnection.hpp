#ifndef __TcpConnection_H__
#define __TcpConnection_H__
#include "Socket.hpp"
#include "SocketIO.hpp"
#include "InetAddress.hpp"

#include <memory>
#include <functional>
using std::shared_ptr;
using std::function;

namespace wd
{

class TcpConnection;
using TcpConnectionPtr=shared_ptr<TcpConnection>;
using TcpConnecitonCallback=function<void(TcpConnectionPtr)>;

class TcpConnection
//辅助类，为了在成员函数内部通过this直接获取本对象的智能指针shared_ptr
: public std::enable_shared_from_this<TcpConnection>
{
public:
    TcpConnection(int fd);
    ~TcpConnection();

/*
    //TcpConnection内部的setAllCallbacks函数不能采用移动语义
    //必须要表达值语义, 即不能把EventLoop对象的三个函数对象
    //直接转移到TcpConnection对象中, 因为TcpConenction对象不止一个
    void setAllCallbacks(const TcpConnecitonCallback & cb1, 
                         const TcpConnecitonCallback & cb2,
                         const TcpConnecitonCallback & cb3)
    {
        _onConnection = cb1;
        _onMessage = cb2;
        _onClose = cb3;
    }
*/
    void setAllCallbacks(TcpConnecitonCallback && cb1, 
                         TcpConnecitonCallback && cb2,
                         TcpConnecitonCallback && cb3)
    {
        //要表达完整的移动语义，就需要使用std::move,，移动语义什么意思
        //cb1是在栈中，内含指向function包装的函数对象
        //使用右值时，将cb1中的指针值给了_onConnection，cb1会由栈注销
        //每一次调用setAllCallbacks都会在 堆中 生成function函数对象
        //使用move可以减少深度拷贝，避免多余空间的浪费
        _onConnection = std::move(cb1);
        _onMessage = std::move(cb2);
        _onClose = std::move(cb3);
    }
    string receive();
    void send(const string & msg);

    bool isClosed() const;
    void shutdown();
    string toString() const;

    void handleNewConnectionCallback();
    void handleMessageCallback();
    void handleCloseCallback();
private:
    InetAddress getLocalAddress();
    InetAddress getPeerAddress();

private:
    Socket _sock;
    SocketIO _sockIO;
    InetAddress _localAddr;
    InetAddress _peerAddr;

    TcpConnecitonCallback _onConnection;
    TcpConnecitonCallback _onMessage;
    TcpConnecitonCallback _onClose;
};


}//end of namespace wd


#endif

