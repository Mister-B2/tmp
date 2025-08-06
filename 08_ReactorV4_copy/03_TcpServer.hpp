#ifndef __03_TcpServer_H__
#define __03_TcpServer_H__
#include "01_Acceptor.hpp"
#include "02_EventLoop.hpp"
#include "01_TcpConnection.hpp"

using namespace std;

class TcpServer
{
public:
    TcpServer(unsigned short port, const string& ip = "0.0.0.0")
        : _acceptor(port, ip)
        , _loop(_acceptor)
    {
    }

    void setAllCallbacks(TcpConnecitonCallback&& cb1,
        TcpConnecitonCallback&& cb2,
        TcpConnecitonCallback&& cb3)
    {
        _loop.setAllCallbacks(move(cb1),move(cb2),move(cb3));
    }


    void start()
    {
        _acceptor.ready();
        _loop.loop();
    }

    //stop函数要与start函数运行在不同的线程
    void stop()
    {
        _loop.unloop();
    }

private:
    Acceptor    _acceptor;
    EventLoop   _loop;
};


#endif

