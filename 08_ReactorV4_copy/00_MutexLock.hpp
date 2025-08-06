#ifndef __00_MutexLock_H__
#define __00_MutexLock_H__

#include "00_Noncopyable.hpp"
#include <pthread.h>
#include <pthread.h>



class MutexLock : Noncopyable
{
public:
    MutexLock();
    ~MutexLock();

    void lock();
    void unlock();
    pthread_mutex_t* getMutexLockPtr()
    {
        return &_mutex;
    }

    //protected:

    //私有的数据成员要放在类的最下面
private:
    pthread_mutex_t _mutex;
};


class MutexLockGuard
{
public:
    MutexLockGuard(MutexLock& m)
        : _mutex(m)
    {
        _mutex.lock();
    }

    ~MutexLockGuard()
    {
        _mutex.unlock();
    }
private:
    MutexLock& _mutex;

};


MutexLock::MutexLock()
{
    pthread_mutex_init(&_mutex, NULL);
}

MutexLock::~MutexLock()
{
    pthread_mutex_destroy(&_mutex);
}

void MutexLock::lock()
{
    pthread_mutex_lock(&_mutex);
}

void MutexLock::unlock()
{
    pthread_mutex_unlock(&_mutex);
}



#endif

