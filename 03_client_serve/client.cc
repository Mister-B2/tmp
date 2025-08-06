/* 文件 数字_大写单词_
 * 函数 大写开头
 * 变量 小写单词_
 * */

#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdlib>
#include <arpa/inet.h>         
using namespace std;


int main()
{
    //创建套接字，并返回文件描述符下标
    int client_fd = socket(AF_INET,SOCK_STREAM,0);
    
    char * port = "9000";
    char *ip = "192.168.136.130";
    struct sockaddr_in serve_addr;
    serve_addr.sin_family = AF_INET;
    serve_addr.sin_port = htons(atoi(port));
    serve_addr.sin_addr.s_addr  = inet_addr(ip);

    connect(client_fd, (struct sockaddr *)&serve_addr, sizeof(serve_addr));
    
    send(client_fd,"hello",5, 0);
    return 0;
}


