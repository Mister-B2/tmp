#ifndef __Task_H__
#define __Task_H__


// namespace wd
// {

class Task
{
public:
    //一旦某个类定义了纯虚函数，都应该将其
    //析构函数设置为虚函数
    virtual ~Task() {}

    virtual void process() =0;
};

//}//end of namespace wd



#endif

