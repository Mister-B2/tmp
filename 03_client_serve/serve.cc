/* pro aim: */

#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdlib>
#include <arpa/inet.h>
using namespace std;


int main()
{
    int listen_fd = socket(AF_INET,SOCK_STREAM, 0);

    const char *port = "9000";
    const char *ip = "0.0.0.0";
    struct sockaddr_in serve_addr;
    serve_addr.sin_family = AF_INET;
    serve_addr.sin_port = htons(atoi(port));
    serve_addr.sin_addr.s_addr = inet_addr(ip);

    int ret = bind(listen_fd,(struct sockaddr*)&serve_addr,sizeof(serve_addr));

    listen(listen_fd,10);

    struct sockaddr_in client_addr;
    socklen_t len = sizeof(client_addr);

    int net_fd = accept(listen_fd,(struct sockaddr *)&client_addr, &len);

    char buf[100] = {0};
    recv(net_fd, buf,sizeof(buf),0);

    printf("buf = %s\n", buf);


    return 0;
}


