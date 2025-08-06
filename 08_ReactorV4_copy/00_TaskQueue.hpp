#ifndef __00_TaskQueue_H__
#define __00_TaskQueue_H__

#include "00_Task.hpp"
#include "00_MutexLock.hpp"
#include "00_Condition.hpp"
#include "00_TaskQueue.hpp"
#include "00_MutexLock.hpp"
#include <queue>

using namespace std;


using ElemType = Task;

class TaskQueue
{
public:
    TaskQueue(int);
    bool empty() const;
    bool full() const;
    void push(ElemType);
    ElemType pop();

    void wakeup();

private:
    queue<ElemType>  _que;
    int         _queSize;
    MutexLock   _mutex;
    Condition   _notFull;
    Condition   _notEmpty;
    bool        _flag;
};

TaskQueue::TaskQueue(int queSize)
    : _que()
    , _queSize(queSize)
    , _mutex()
    , _notFull(_mutex)
    , _notEmpty(_mutex)
    , _flag(true)
{
}

bool TaskQueue::empty() const
{
    return _que.size() == 0;
}

bool TaskQueue::full() const
{
    return _que.size() == _queSize;
}

void TaskQueue::push(ElemType e)
{
    MutexLockGuard autolock(_mutex);
    //当队列已满时，需要等待
    while (full()) {
        _notFull.wait();
    }

    _que.push(e);

    //通知消费者线程取数据
    _notEmpty.notifyOne();
}

//pop是运行在消费者线程
ElemType TaskQueue::pop()
{
    ElemType tmp;
    MutexLockGuard autolock(_mutex);
    while (_flag && empty()) {
        _notEmpty.wait();
    }

    if (_flag) {
        tmp = _que.front();
        _que.pop();
        //通知生产者线程放数据
        _notFull.notifyOne();
    }
    else {
        tmp = nullptr;
    }

    return tmp;
}

void TaskQueue::wakeup()
{
    _flag = false;
    _notEmpty.notifyAll();
}



#endif

