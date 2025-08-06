#include "Acceptor.hpp"
#include <stdio.h>

//Socket：创建 第一个通道,得到fd（监听），【2.保存通道号，并需要时返回通道号】
//InetAddress对第一个通道进行信息绑定
//Acceptor: 实现连绑定和监听，并在需要时 接收 完成三次握手的管道
//TcpConnection:主要实现 接受一行数据，和发送数据，顺带了关闭等操作
//Acceptor和TcpConnection的关系：TcpConnection要用到Acceptor其中的一个函数，
//EventLoop:实现epoll的创建，将所有epoll的执行操作，放入该类中，
//          特点：会保存？？？
//备注：有个move的问题，普通对象的移动拷贝

//怎么调用啊
//创建Accept，传参时直接传入Accept生成的通道号
//（在Acceptor会生成监听通道号，传入的是监听到的和客户端相连的通道号）
//为什么要让TcpConnect与InetAddress产生联系？？
//因为：为了得到对应的端口ip信息
//为什么conn只传入了一个参数，却可以得到ip端口信息
//因为：收到的是fd对应了一个通道，可以通过特定的函数得到 端口两端 的信息

//本次目标： 1.写好一个TCP连接
//          2.写好接收和发送
//          3.写用epoll来管理（第一个通道listen，和后续所有的通道）

int main(){
    Acceptor acpt(8000,"127.0.0.1");

    acpt.ready();
}
