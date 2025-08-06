
//定义一个抽象Task，以便多个生成不同的task

//一共四个核心部件组成ThreadPool
//任务部件，共享一起操作的队列
//线程部件，由线程组成的线程组
//从队列取出的任务交给 线程组来处理

//线程组怎么处理任务队列里的任务
//任务队列特点：当有取东西时会阻塞：
//
//线程池，初始化，初始自己的容量大小
//  让线程运行起来，线程通过start运行，调用入口函数和运行函数（run里的doTask）
//  运行函数才是真正的执行
//  运行函数内部，会一直while循环
//  线程先取出任务，然后执行任务 (没任务时线程会阻塞，可以通过主线程进行退出)
//  执行MyTask中的process
//  
//  线程工作和doTask还有MyTask中的process(任务进行)的区别与先后
//  很好笑 你在线程的run里面执行doTask ，run里面就一条语句
//
//
//

#ifndef __Threadpool_H__
#define __Threadpool_H__

#include "Task.hpp"
#include "TaskQueue.hpp"
#include "Thread.hpp"

#include <vector>
#include <memory>

using std::vector;
using std::unique_ptr;

// namespace wd
// {


//class Thread;//unique_ptr要求必须要知道其类型的大小,不能使用类的前向声明
//class WorkerThread;

class Threadpool
{
    friend class WorkerThread;//不需要加载WorkerThread的头文件
public:
    Threadpool(int,int);

    void start();//开启线程池的运行
    void stop();//停止线程池的运行
    void addTask(Task *);
    
private:
    //不是接口，放在了私有的区域
    void doTask();//每一个子线程都要做的事儿

private:
    vector<unique_ptr<Thread>>  _threads;
    int                         _threadNum;
    int                         _queSize;
    TaskQueue                   _taskque;
    bool                        _isExit;
};

//}//end of namespace wd

#endif

