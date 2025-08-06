//创建一个sockaddr_in存储 服务器的IP和端口，并进行绑定
//accept实现 监听和 阻塞
//recv_send实现发送和接收
//但把功能外包成一个个模块，

//我现在想：先实现连接操作，accept搞定

#include "Accept.hpp"

int main(){
    //这个端口定义没懂
    Accept acpt("9000","0.0.0.0");
    acpt.Ready();
printf("Exit\n");
}