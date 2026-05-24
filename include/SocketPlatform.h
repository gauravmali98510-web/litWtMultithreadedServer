#pragma once

#ifdef _WIN32
#include <Winsock2.h>
#include <Ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

typedef SOCKET SocketType;

#else

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

typedef int SocketType;

#endif