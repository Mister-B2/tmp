#include "Acceptor.hpp"
#include "TcpConnection.hpp"
#include "EventLoop.hpp"
#include <iostream>

using std::cout;
using std::endl;

//TcpConnectionPtr      是一个指向TcpConnection的指针
//TcpConnecitonCallback 是参数TcpConnection的指针的函数返回
void onConnection(wd::TcpConnectionPtr conn)
{
    cout << conn->toString() << " has connected successfully.\n";
}
void onMessage(wd::TcpConnectionPtr conn)
{
    //read
    string msg = conn->receive();
    cout << "recv: " << msg << endl;

    //decode
    //compute
    //encode
    //假设执行的回显服务
    string response = msg;
    //send
    conn->send(response);
}
void onClose(wd::TcpConnectionPtr conn)
{
    cout << conn->toString() << " has closed." << endl;
}
int main()
{
    wd::Acceptor acceptor(8000);
    acceptor.ready();

    wd::EventLoop loop(acceptor);

    //onConnetion 表示这个函数的函数名，
    //实际上就是指向该函数入口地址的函数指针常量
    //function是一个函数对象类型，可以用于存储函数
    loop.setAllCallbacks(onConnection, 
                         onMessage,
                         onClose);
    
    loop.loop();

    return 0;
}

