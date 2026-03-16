#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define PORT 8080  // 定义服务端监听的端口号

// 声明一个处理连接的函数
void *connection_handler(void *);

int main() {
    int sockfd, newsockfd;  // 用于存储套接字的文件描述符
    struct sockaddr_in serv_addr, cli_addr;  // 服务端和客户端的地址信息
    socklen_t clilen;

    // 创建套接字
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // 初始化地址结构
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;  // 设置地址族为AF_INET (IPv4)
    serv_addr.sin_addr.s_addr = INADDR_ANY;  // 允许任何地址连接
    serv_addr.sin_port = htons(PORT);  // 设置端口号

    // 绑定套接字到地址
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // 开始监听
    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    printf("Server started, waiting for connections...\n");

    // 循环等待客户端连接
    while ((newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen))) {
        if (newsockfd < 0) {
            perror("ERROR on accept");
            continue;
        }

        printf("One client connected...\n"); // 当客户端连接成功时，输出提示

        // 创建一个新线程来处理连接
        pthread_t thread_id;
        int *new_sock = malloc(sizeof(int));
        *new_sock = newsockfd;
        if (pthread_create(&thread_id, NULL, connection_handler, (void*) new_sock) < 0) {
            perror("ERROR on thread creation");
            free(new_sock);
        }
    }

    // 关闭套接字
    close(sockfd);
    return 0;
}

// 处理连接的函数
void *connection_handler(void *socket_desc) {
    int sock = *(int*)socket_desc;  // 获取套接字文件描述符
    free(socket_desc);  // 释放传递进来的指针
    char buffer[256];  // 用于存储接收到的数据
    int read_size;

    // 循环读取客户端发送的数据
    while ((read_size = read(sock, buffer, 255)) > 0) {
        buffer[read_size] = '\0';  // 确保字符串结束
        printf("Message from [%ld]: %s", pthread_self(), buffer);  // 打印消息和线程ID
        bzero(buffer, 256);  // 清空缓冲区
    }

    // 检查连接状态
    if (read_size == 0) {
        puts("Client [%ld] disconnected", pthread_self());  // 客户端断开连接
    } else if (read_size == -1) {
        perror("recv failed");  // 接收数据失败
    }

    // 关闭连接
    close(sock);
    return 0;
}
