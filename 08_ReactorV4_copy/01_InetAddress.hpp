#ifndef __01_InetAddress_H__
#define __01_InetAddress_H__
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

using namespace std;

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
InetAddress::InetAddress(unsigned short port, const string& ip)
{
    memset(&_addr, 0, sizeof(_addr));
    _addr.sin_family = AF_INET;
    _addr.sin_port = htons(port);
    _addr.sin_addr.s_addr = inet_addr(ip.c_str());
}


InetAddress::InetAddress(const struct sockaddr_in& addr)
    : _addr(addr)
{
}

string InetAddress::ip() const
{
    return inet_ntoa(_addr.sin_addr);
}

unsigned short InetAddress::port() const
{
    return ntohs(_addr.sin_port);
}


#endif

