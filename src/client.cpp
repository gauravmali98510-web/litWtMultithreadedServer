#include <iostream>
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <arpa/inet.h>
#include <unistd.h>
#endif
#include <thread>
#include <vector>

int runThreadCreate(int clientno)
{
#ifdef _WIN32
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
	//socket
	int clientSocket = socket(AF_INET,
		SOCK_STREAM,
		IPPROTO_TCP);

	//connect
	sockaddr_in serverAddress;
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(8080);
	inet_pton(AF_INET,
		"127.0.0.1",
		&serverAddress.sin_addr);
	connect(clientSocket,
		(sockaddr*)&serverAddress,
		sizeof(serverAddress));

	//send
	std::string message = "Hello Server" + clientno;
	send(clientSocket,
		message.c_str(),
		message.size(),
		0);
	std::cout << "Message sent" << std::endl;


	char buffer[1024] = { 0 };
	int bytesReceived = recv(clientSocket,
		buffer,
		sizeof(buffer),
		0);
	if (bytesReceived > 0)
	{
		std::cout << "got the buff: "
			<< buffer
			<< std::endl;
	}

	return 0;
}

int main() {
	std::vector<std::thread> clientthread;

	for (int i = 0;i < 10;i++) {
		clientthread.emplace_back(runThreadCreate, i + 1);
	}
	for (auto &t : clientthread) {
		t.join();
	}
	std::cout << "All clients completed"
		<< std::endl;

	return 0;
}
