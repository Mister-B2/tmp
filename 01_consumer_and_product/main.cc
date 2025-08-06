/* pro aim: */
//不知道unique_ptr的头文件
//
//两个头文件都包含一个 另一个头文件，导致的重定义
//
//

#include "Mythread.hpp"
#include "ConsumerThread.hpp"
#include "ProductThread.hpp"
#include "SharedQueue.hpp"
#include <memory>

using std::unique_ptr;

int main()
{
    SharedQueue tq(10);
    
    unique_ptr<Mythread> pdc_thread(new ProductThread(tq));
    pdc_thread->My_pthread_create();
    
    unique_ptr<Mythread> csm_thread(new ConsumerThread(tq));
    csm_thread->My_pthread_create();
    
    pdc_thread->My_pthread_join();
    csm_thread->My_pthread_join();
    return 0;
}


