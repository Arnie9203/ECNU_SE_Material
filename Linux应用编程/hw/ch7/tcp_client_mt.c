#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <pthread.h>
#include <arpa/inet.h>

#define PORT 8080        // 定义客户端连接的端口号
#define SERVER_IP "127.0.0.1"  // 定义服务器的IP地址

void *connection_handler(void *);  // 声明一个处理连接的函数

int main() {
    int sockfd;  // 存储套接字文件描述符
    struct sockaddr_in serv_addr;  // 服务器地址结构体
    pthread_t thread_id;  // 线程ID

    // 创建套接字
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // 初始化服务器地址结构体
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;  // 设置地址族
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);  // 设置服务器IP地址
    serv_addr.sin_port = htons(PORT);  // 设置端口号

    // 连接到服务器
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // 创建一个新线程来处理通信
    if (pthread_create(&thread_id, NULL, connection_handler, (void*) &sockfd) < 0) {
        perror("ERROR on thread creation");
        return 1;
    }

    // 等待线程结束
    pthread_join(thread_id, NULL);

    // 关闭套接字
    close(sockfd);
    return 0;
}

// 处理通信的函数
void *connection_handler(void *socket_desc) {
    int sock = *(int*)socket_desc;  // 获取套接字描述符
    char buffer[256];  // 消息缓冲区

    while (1) {
        printf("Please enter the message: ");  // 提示输入消息
        bzero(buffer, 256);  // 清空缓冲区
        fgets(buffer, 255, stdin);  // 读取输入

        if (strcmp(buffer, "exit\n") == 0) {
            break;  // 检测到“exit”命令，退出循环
        }

        // 发送消息到服务器
        write(sock, buffer, strlen(buffer));
    }

    return 0;
}
