#ifndef ACCEPT_HPP
#define ACCEPT_HPP
//accept实现 监听和 阻塞
//需要ip端口和绑定，内含sockaddr_in对象
#include"Sockaddr_In.hpp"

#include <string.h>
#include <stdio.h>                                                                        
#include <string.h>
#include <cstdlib>
#include <sys/socket.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <sys/epoll.h>

//class sockaddr_in;

class Accept{
public:
    Accept(const char* port, const char* ip);
    //给数据成员初始化，成员函数是对数据成员进行操作的
    
    int Ready();
private:
    Sockaddr_In _addr;//包含了两个重要的 数据成员
};

Accept::Accept(const char* port, const char* ip)
:_addr(port, ip)
{}

int Accept::Ready(){
    //创建一个监听的对象
    //这些具体的语句我作为上层我不想看见，
    //他是对象的数据成员 的 IP和 端口的 事情 让他自己完成
    _addr.bind();
    _addr.listen();

    struct sockaddr_in client_addr;
    socklen_t len = sizeof(client_addr);
    

    //即使是对象，也不能在外面调用自己的private,要特地搞个get函数
    int net_fd = ::accept(_addr.get_listenfd(),(struct sockaddr *)&client_addr, &len);
    return net_fd;
    // printf("accept\n");
    // //验证代码    
    // char buf[100] = {0};
    // recv(net_fd, buf,sizeof(buf),0);
    // printf("buf = %s\n", buf);
}
#endif


