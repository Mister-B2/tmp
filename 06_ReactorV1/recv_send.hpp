#ifndef RECV_SEND_HPP
#define RECV_SEND_HPP
#include "Accept.hpp"
#include "SocketIO.hpp"
#include <string>
using namespace std;

class recv_send{
    //需要用到Accept返回的 管道号
    //只需要给Accept传值就行，这是顺着来的结构
public:
    recv_send(const char* port, const char* ip);
    string receive();
    private:
    Accept _acpt;
    SocketIO _sockio;
};

recv_send::recv_send(const char* port, const char* ip)
:_acpt(port,ip)
{
    int net_fd = _acpt.Ready();
    _sockio(net_fd);
}



#endif