#ifndef EVENTLOOP_HPP
#define EVENTLOOP_HPP

#include "Acceptor.hpp"
#include "TcpConnection.hpp"
#include <vector>
#include <map>
#include <memory>
#include <functional> 
#include <utility>
using namespace std;

//EventLoop:实现epoll的创建，将所有epoll的执行操作，放入该类中，
//          特点：会保存？？？
//为什么要设置对应的TcpConnetion优点是什么
//其实就是问超级具体的执行过程

class TcpConnection;
using TcpConnectionPtr = shared_ptr<TcpConnection>;
using TcpConnecitonCallback = function<void(TcpConnectionPtr)>;

class EventLoop{
public:
    EventLoop(Acceptor& acpt);
    ~EventLoop();
    void loop();
    void unloop();

    int createEpollFd();
    void setAllCallbacks(TcpConnecitonCallback cb1,TcpConnecitonCallback cb2,TcpConnecitonCallback cb3){
        //用move减少拷贝
        //因为Loop需要 这三个函数， 但只有Loop一个需要？？
        //所以只要保证一个有所有权就行？？
        _onConnection = move(cb1);
        _onMessage = move(cb2);
        _onClose = move(cb3);
    }

    void waitEpollFd();
    void handleNewConnection();
    void handleMessage(int);

    void addEpollReadEvent(int);
    void delEpollReadEvent(int);
private:
    int _epfd;
    Acceptor &_acceptor;//需要用到accept得到的fd吧
    bool _isLooping;
    vector<struct epoll_event> _evtArr;
    map<int,TcpConnectionPtr> _conns;//TcpConnetionPtr还是没弄懂
    TcpConnecitonCallback _onConnection;            //再梳理一下
    TcpConnecitonCallback _onMessage;
    TcpConnecitonCallback _onClose;
};


//直接懵逼，初始化的变量多，多到混乱
//vector 和 map 对应的函数怎么初始化？
EventLoop::EventLoop(Acceptor &acpt)
:_epfd()
,_acceptor(acpt)
,_isLooping(false)
,_evtArr(100)
{
    //acpt初始化就意味着bind和listen完成，就已经在监听了
    //要将acpt对应的fd放入事件中
    //accept表示可以提取三次连接客户端了 所以accept最后承担了监听的功能
    addEpollReadEvent(acpt.accept());
}

int EventLoop::createEpollFd(){
    int epfd = epoll_create1(0);
    if (epfd < 0){
        perror("createEpoll");
    }
    return epfd;
}

void EventLoop::addEpollReadEvent(int fd){
    struct epoll_event ev;
    ev.data.fd = fd;
    ev.events = EPOLLIN;

    int ret = epoll_ctl(_epfd,EPOLL_CTL_ADD,fd,&ev);
    if (ret < 0){
        perror("addEpollReadEvent");
    }
}

void EventLoop::loop(){
    while (_isLooping){
        //loop函数 内部包含wait函数 及 监测  还有 对wait得到nready的进行处理
        //tnnd还要自己写epoll_wait，妈的自己写的epoll_wait把所有功能全包括了
        waitEpollFd();
    }
}


void EventLoop::waitEpollFd(){
    //变量vector而传入好像是int[],用.data来解决,还用了.size来表示大小
    int nready = epoll_wait(_epfd,_evtArr.data(),_evtArr.size(),0);
    if(nready == -1 && errno == EINTR) {
        return;
    } else if(nready == -1) {
        perror("epoll_wait");
        exit(EXIT_FAILURE);
    } else if(nready == 0) {
        printf("epoll timeout\n");
    } else {
        //nready > 0
        for(int i = 0; i < nready; ++i) {
            int fd = _evtArr[i].data.fd;
            if(fd == _acceptor.fd()) {
                handleNewConnection();
            } else {
                handleMessage(fd);
            }
        }
    }
}

void EventLoop::handleNewConnection(){
    //因为是新连接，所以要通过accept得到对应的管道
    int netfd = _acceptor.accept();
    
    addEpollReadEvent(netfd);

    //**** 此时为什么要设置 Tcp中的那三个函数啊
    //为什么要加map存储  一个新连接对应 一次Tcp的三个函数 而且用了 值语义
}
#endif