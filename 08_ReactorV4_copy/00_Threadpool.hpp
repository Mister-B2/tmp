#ifndef __00_Threadpool_H__
#define __00_Threadpool_H__
#include "00_Task.hpp"
#include "00_TaskQueue.hpp"
#include "00_Thread.hpp"
#include "00_Threadpool.hpp"
#include <unistd.h>
#include <stdio.h>
#include <vector>
#include <memory>

using namespace std;


class Threadpool
{
public:
    Threadpool(int, int);

    void start();
    void stop();
    void addTask(Task&& cb);

private:
    //每一个子线程都要做的事儿
    void doTask();

private:
    vector<unique_ptr<Thread>>  _threads;
    int                         _threadNum;
    int                         _queSize;
    TaskQueue                   _taskque;
    bool                        _isExit;
};



Threadpool::Threadpool(int threadNum, int queSize)
    : _threads()            //vector的无参构造函数没有开辟空间
    , _threadNum(threadNum)
    , _queSize(queSize)

    //_taskque是一个共享的队列,是压入和弹出任务的队列
    , _taskque(_queSize)
    , _isExit(false)
{
    //提前准备好空间了, 但还没有元素,size（）为0
    _threads.reserve(_threadNum);
}

//线程池中的线程均初始化，运行
void Threadpool::start()
{
    //强调 初始化 自定义的线程
    for (int i = 0; i < _threadNum; ++i) {
        //用function结合bind 表示 要执行的函数(doTask
        //用智能指针(好处?
        unique_ptr<Thread> up(new Thread(bind(&doTask, this)));

        //unique_ptr不能有普通拷贝，只能移动语义
        _threads.push_back(move(up));
    }

    //强调 每个线程运行
    for (auto& pthread : _threads) {
        pthread->start();
    }
}

void Threadpool::addTask(Task&& task)
{
    if (task) {
        _taskque.push(std::move(task));
    }
}


void Threadpool::stop()
{
    //等待任务执行完毕
    while (!_taskque.empty()) {
        sleep(1);
    }
    _isExit = true;

    //通知所有的子线程，要从wait中醒来
    _taskque.wakeup();

    printf("\nthreadpool is starting join sub thread\n");

    for (auto& pthread : _threads) {
        pthread->join();
    }
}


//doTask不断从 任务队列中拿任务，拿到就执行
//没拿到就返回空，然后继续拿
void Threadpool::doTask()
{
    //当子线程退出while循环时，子线程就会结束运行
    while (!_isExit) {
        Task task = _taskque.pop();
        if (task) {
            task();
        }
    }
}



#endif

