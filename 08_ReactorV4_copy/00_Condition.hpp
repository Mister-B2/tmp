#ifndef __00_Condition_H__
#define __00_Condition_H__

#include "00_Noncopyable.hpp"
#include "00_Condition.hpp"
#include "00_MutexLock.hpp"
#include <pthread.h>
#include <pthread.h>


class MutexLock;

class Condition : Noncopyable
{
public:
    Condition(MutexLock&);
    ~Condition();

    void wait();
    void notifyOne();
    void notifyAll();

private:
    pthread_cond_t _cond;
    MutexLock& _mutex;
};


Condition::Condition(MutexLock& m)
    : _mutex(m)
{
    pthread_cond_init(&_cond, NULL);
}

Condition::~Condition()
{
    pthread_cond_destroy(&_cond);
}

void Condition::wait()
{
    pthread_cond_wait(&_cond, _mutex.getMutexLockPtr());
}

void Condition::notifyOne()
{
    pthread_cond_signal(&_cond);
}

void Condition::notifyAll()
{
    pthread_cond_broadcast(&_cond);
}


#endif

