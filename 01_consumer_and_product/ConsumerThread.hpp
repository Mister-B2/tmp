/* pro aim: */
#ifndef _CONSUMERTHREAD_HPP
#define _CONSUMERTHREAD_HPP

//重载不会
//
#include "Mythread.hpp"
#include "SharedQueue.hpp"
#include <iostream>
using namespace std;

class SharedQueue;

class ConsumerThread
:public Mythread
{
public:
    ConsumerThread(SharedQueue &tmp)
        :sq(tmp)
    {}
    void run() override;
private:
    SharedQueue & sq;
};

void ConsumerThread::run(){
    for (int i= 0; i < 10; i++){
        int num = sq.Pop();
        cout << "POP" << num <<  endl;
    }
}
#endif
