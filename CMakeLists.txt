cmake_minimum_required(VERSION 3.10)
project(DatabaseServer)
set(CMAKE_CXX_STANDARD 17)
add_executable(server
src/main.cpp
src/Server.cpp
 "include/Server.h"  "include/SocketPlatform.h" "include/ClientHandler.h" "src/ClientHandler.cpp")

 target_include_directories(server PRIVATE include)

 add_executable( client
  "src/client.cpp" )