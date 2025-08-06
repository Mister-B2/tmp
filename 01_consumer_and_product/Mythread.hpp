#ifndef _MYTHREAD_H
#define _MYTHREAD_H

//注意：没加running为什么有问题
//
//线程的具体操作，创建，直至停止，退出 对应的语句及参数不知道
//补充：线程的创建需要，线程，NULL，入口函数，传参
//
//虚函数也不会
//
//pthread_create 说要静态？注意！
//
//问题：为什么不直接用run当做入口函数，要增加一个媒介
//
//
//增加isrunning 变量
#include <pthread.h>
//#include <pthread.h>
#include <stdio.h>

class Mythread{
public:
    void My_pthread_create();
    void My_pthread_join();
    void My_pthread_exit();
    virtual void run() = 0;
    
    static void* func_routine(void *arg);
private:
    pthread_t thread = 0;
    bool isrunning = false;
};

void Mythread::My_pthread_create(){
    pthread_create(&thread,NULL, &Mythread::func_routine,this);
    isrunning = true;
}


void* Mythread::func_routine(void *arg){
    //注意：静态
    Mythread * pthread = static_cast<Mythread*>(arg);
    if (pthread){
        pthread->run();
    }
    return nullptr;
}

void Mythread::My_pthread_join(){
    if (isrunning)
    {

    pthread_join(thread,NULL);
    isrunning = false;
    }
}

void Mythread::My_pthread_exit(){
    pthread_exit(NULL);
}

#endif

