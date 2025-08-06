#include "01_TcpConnection.hpp"
#include "03_TcpServer.hpp"
#include "00_Threadpool.hpp"
#include <iostream>
#include <functional>
#include <stdio.h>                                                                        
#include <string.h>
#include <cstdlib>
#include <sys/socket.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <sys/epoll.h>

using namespace std;

Threadpool threadpool(4, 10);

class Mytask
{
public:
    Mytask(const string& msg, TcpConnectionPtr conn)
        : _msg(msg)
        , _conn(conn)
    {
    }

    void process()
    {
        cout << "Mytask::process is running" << endl;

        string response = _msg;
        //send, 发送消息的操作一定要基于一个Tcp
        //该操作不能在计算线程中完成，必须要通知
        //_conn->send(response);
        _conn->sendInLoop(response);
    }

private:
    string _msg;
    TcpConnectionPtr _conn;
};


void onConnection(TcpConnectionPtr conn)
{
    cout << conn->toString() << " has connected successfully.\n";
}

void onMessage(TcpConnectionPtr conn)
{
    string msg = conn->receive();//不能阻塞
    cout << "recv: " << msg << endl;
    
    //v4新增的
    Mytask task(msg, conn);
    threadpool.addTask(std::bind(&Mytask::process, task));


    string response = msg;
    conn->send(response);
}

void onClose(TcpConnectionPtr conn)
{
    cout << conn->toString() << " has closed." << endl;
}


int main()
{
    //所有线程均在运行
    threadpool.start();

    cout << "TcpServer Test" << endl;

    //对acceptor和loop的初始化
    //loop中多了_eventfd
    //初始化语句：int fd = eventfd(0, 0);
    TcpServer server(8000);

    server.setAllCallbacks(onConnection,onMessage,onClose);

    //acceptor完成了bind和listen，随时可提供accept
    //loop开始执行程序，主线程开始循环访问
    //loop中执行的waitEpollFd发生了变化
    //if (fd == _eventfd)handleReadEvent();doPendingFunctors();
    server.start();

    return 0;
}

