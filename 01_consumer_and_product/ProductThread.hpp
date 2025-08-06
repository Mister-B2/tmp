/* pro aim: */
#ifndef _PRODUCTTHREAD_HPP
#define _PRODUCTTHREAD_HPP

//重载不会
//
#include "Mythread.hpp"
#include "SharedQueue.hpp"
#include <iostream>

using namespace std;

class SharedQueue;

class ProductThread
:public Mythread
{
public:
    ProductThread(SharedQueue & tmp)
        :sq(tmp)
    {}
    void run() override;
private:
    SharedQueue & sq;
};

void ProductThread::run(){
    //运行
    for (int i = 0; i < 10; i ++){
        sq.Push(i);
        cout << "PUSH" << i << endl;
    //cout <<sq.Is_full() <<endl;
    //cout <<sq.Is_empty() <<endl;
    
    }
}
#endif
