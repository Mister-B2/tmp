#ifndef NONCOPYABLE_HPP
#define NONCOPYABLE_HPP

class Noncopyable{
    //取消赋值操作
    public:
    //怎么写取消赋值 = delete
    Noncopyable() {}
    ~Noncopyable(){}
    Noncopyable(const Noncopyable&) = delete;
    Noncopyable & operator=(const Noncopyable&) = delete;
};

#endif