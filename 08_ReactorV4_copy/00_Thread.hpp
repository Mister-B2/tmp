#ifndef __00_Thread_H__
#define __00_Thread_H__

#include "00_Noncopyable.hpp"

#include "00_Thread.hpp"

#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <functional>


using ThreadCallback = std::function<void()>;


class Thread : Noncopyable
{
public:
    Thread(ThreadCallback&& cb);
    ~Thread() {}

    void start();
    void join();

private:

    static void* start_routine(void*);

private:
    pthread_t      _pthid;      //线程id
    bool           _isRunning;  //线程的状态是否在运行
    ThreadCallback _cb;
};


//传入右值，cb左值，为了减少拷贝，用移动语义
Thread::Thread(ThreadCallback&& cb)
    : _pthid(0)
    , _isRunning(false)
    , _cb(std::move(cb))
{
}

void Thread::start()
{
    if (!_isRunning) {
        int ret = pthread_create(&_pthid, nullptr, start_routine, this);
        if (ret != 0) {
            fprintf(stderr, "%s", strerror(ret));
            return;
        }
        _isRunning = true;
    }
}


//这是一个静态的成员函数，没有this指针，
// 无法直接获取到Thread的对象,
// 因此应该通过线程入口函数的参数来传递
void* Thread::start_routine(void* arg)
{
    Thread* pthread = static_cast<Thread*>(arg);
    if (pthread) {
        pthread->_cb();//基类指针调用纯虚函数
    }
    return nullptr;
}

void Thread::join()//等待一个子线程运行结束
{
    if (_isRunning) {
        pthread_join(_pthid, nullptr);

        _isRunning = false;//更改子线程的状态
    }
}



#endif

