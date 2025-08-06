//#ifndef _SHAREQUEUE_H
//#define _SHAREQUEUE_H 
//#include <stdio.h>
//#include <pthread.h>
//#include <stdbool.h>
//#include <queue>
//#include <unistd.h>
//
//using std::queue;
////互斥 和 条件变量的定义和初始化 不会
////
////一个离谱的事儿，直接在SharedQueue内初始化会报错
////
//class SharedQueue{
//public:
//    SharedQueue(int _cap);
//
//    bool Is_full();
//    bool Is_empty();
//    int Pop();
//    void Push(int num);
//    
//    queue<int> q;
//    int cap;
//    int sz = 0;
//    pthread_mutex_t mutex;
//    pthread_cond_t emptycond;
//    pthread_cond_t fullcond;
//};
//
//SharedQueue::SharedQueue(int _cap)
//    :cap(_cap)
//{
//    pthread_mutex_init(&mutex,NULL);
//    pthread_cond_init(&emptycond,NULL);
//    pthread_cond_init(&fullcond,NULL);
//
//}
//bool SharedQueue::Is_full(){
//    return sz == cap;
//}
//
//bool SharedQueue::Is_empty(){
//    return sz == 0;
//}
//
//int SharedQueue::Pop(){
//    //弹出的条件：消费者消费了一个
//    //当队列为空，用空信号阻塞，直到 生产者 唤醒空信号
//
//    while(Is_empty()){
//            pthread_mutex_lock(&mutex);
//        pthread_cond_wait(&emptycond, &mutex);
//            pthread_mutex_unlock(&mutex);
//    }
//
//    int num = q.front();
//    q.pop();
//    sz--;
//
//        pthread_mutex_lock(&mutex);
//    pthread_cond_signal(&fullcond);
//    pthread_mutex_unlock(&mutex);
//    return num;
//}
//
//void SharedQueue::Push(int num){
//    //add的条件：productor product了一个
//    //当队列为full，用full信号 man，直到 consumer 唤醒full信号
//                        
//    while(Is_full()){
//            pthread_mutex_lock(&mutex);
//        pthread_cond_wait(&fullcond, &mutex);
//            pthread_mutex_unlock(&mutex);
//    }                   
//                        
//    q.push(num);            
//    sz++;               
//    sleep(1);
//
//        pthread_mutex_lock(&mutex);
//    pthread_cond_signal(&emptycond);
//        pthread_mutex_unlock(&mutex);
//}
//
//#endif
//
//
//

#ifndef _SHAREDQUEUE_H
#define _SHAREDQUEUE_H  // 修正宏定义名称，与#ifndef保持一致

#include <queue>       // C++标准库队列
#include <pthread.h>   // POSIX线程库
#include <unistd.h>
class SharedQueue {
public:
    SharedQueue(int _cap);
    ~SharedQueue();  // 添加析构函数释放资源

    bool Is_full();
    bool Is_empty();
    int Pop();
    void Push(int num);

    std::queue<int> q;  // 使用std::queue明确指定命名空间
    int cap;
    int sz = 0;
    pthread_mutex_t mutex;
    pthread_cond_t emptycond;
    pthread_cond_t fullcond;
};

// 构造函数实现
SharedQueue::SharedQueue(int _cap) : cap(_cap) {
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&emptycond, NULL);
    pthread_cond_init(&fullcond, NULL);
}

// 析构函数实现
SharedQueue::~SharedQueue() {
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&emptycond);
    pthread_cond_destroy(&fullcond);
}

bool SharedQueue::Is_full() {
    return sz == cap;
}

bool SharedQueue::Is_empty() {
    return sz == 0;
}

int SharedQueue::Pop() {
    pthread_mutex_lock(&mutex);

    // 使用while循环防止虚假唤醒
    while (Is_empty()) {
        pthread_cond_wait(&emptycond, &mutex);
    }

    int num = q.front();
    q.pop();
    sz--;

    // 通知可能等待的生产者（队列不满了）
    pthread_cond_signal(&fullcond);

    pthread_mutex_unlock(&mutex);
    return num;
}

void SharedQueue::Push(int num) {
    pthread_mutex_lock(&mutex);

    // 使用while循环防止虚假唤醒
    while (Is_full()) {
        pthread_cond_wait(&fullcond, &mutex);
    }

    q.push(num);
    sz++;
    
    sleep(1);
    // 通知可能等待的消费者（队列非空了）
    pthread_cond_signal(&emptycond);

    pthread_mutex_unlock(&mutex);
}

#endif
