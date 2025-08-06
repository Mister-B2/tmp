#ifndef __EventLoop_H__
#define __EventLoop_H__

#include "TcpConnection.hpp"
#include <sys/epoll.h>

#include <vector>
#include <map>
#include <memory>
using std::vector;
using std::map;
using std::shared_ptr;


namespace wd
{

class TcpConnection;
using TcpConnectionPtr=shared_ptr<TcpConnection>;
using TcpConnecitonCallback=function<void(TcpConnectionPtr)>;

class Acceptor;//类的前向声明，不需要头文件

class EventLoop
{
public:
    EventLoop(Acceptor&);
    ~EventLoop();
    void loop();
    void unloop();//退出循环, 要与loop函数运行在不同的线程
    //所以此处的cb1，表示一整个函数(传入参数TcpConnection的指针的函数)
    //EventLoop不想包含整个Tcp，只想要TcpConnection中的三个函数
    //并在EventLoop类中包含 三个函数对象
    // 函数对象放在哪儿为什么不能move
    // 函数对象中普通函数放在代码段，函数名是一个函数入口的指针
    //          function包装的函数对象，内部通过堆管理，放在堆中
    //          lambda，放在栈上
    // cb1是左值，被function包装的函数对象（堆中
    // 
    // 为什么EventLoop中是移动语义，而TcpConnection是表达值语义
    // 怎么生成的？？？
    // 
    //所以定义了普通函数（只要传入TcpConnection对象就行，这对象哪来的？？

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
private:
    void waitEpollFd();
    void handleNewConnection();
    void handleMessage(int);

    int createEpollFd();
    void addEpollReadEvent(int);
    void delEpollReadEvent(int);
private:
    int                         _epfd;
    bool                        _isLooping;
    Acceptor &                  _acceptor;
    vector<struct epoll_event>  _evtArr;
    map<int, TcpConnectionPtr>  _conns;
    TcpConnecitonCallback       _onConnection;
    TcpConnecitonCallback       _onMessage;
    TcpConnecitonCallback       _onClose;
};


}//end of namespace wd


#endif

