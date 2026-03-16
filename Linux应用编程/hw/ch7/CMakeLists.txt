cmake_minimum_required(VERSION 3.0)  # 指定CMake的最低版本要求
project(TCPCommunication)            # 项目名称

# 指定C标准
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED True)

# 编译TCP客户端
add_executable(tcp_client_mt tcp_client_mt.c)

# 编译TCP服务器
add_executable(tcp_server_mt tcp_server_mt.c)

