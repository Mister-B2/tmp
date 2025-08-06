#ifndef __InetAddress_H__
#define __InetAddress_H__

#include "Noncopyable.hpp"
#include <stdio.h>                                                                        
#include <string.h>
#include <cstdlib>
#include <sys/socket.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <sys/epoll.h>
#include <string>

#include <string>
using std::string;

namespace wd
{

class InetAddress
{
public:
    InetAddress(unsigned short port, const string & ip = "0.0.0.0");
    InetAddress(const struct sockaddr_in &);

    string ip() const;
    unsigned short port() const;

    struct sockaddr_in * getInetAddressPtr() {  return &_addr;}

private:
    struct sockaddr_in _addr;
};

}//end of namespace wd


#endif

