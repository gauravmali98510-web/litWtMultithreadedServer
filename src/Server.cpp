#include "Server.h"
#include <iostream>
#include "SocketPlatform.h"
#include "ClientHandler.h"
#include <thread>

Server::Server() 
{
#ifdef _WIN32
	WSADATA wsaData;
	int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (result != 0)
	{
		std::cout << "WSAStartup failed" << std::endl;
	}
#endif

}

void Server::start() {
	//create socket
	SocketType serverSocket = socket(AF_INET,
		SOCK_STREAM,
		IPPROTO_TCP);
	if (serverSocket < 0)
	{
		std::cout << "Socket creation failed" << std::endl;
		return;
	}

	//bind socket
	sockaddr_in serverAddress;
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_addr.s_addr = INADDR_ANY;
	serverAddress.sin_port = htons(8080);
	
		int bindResult = bind(serverSocket,
			(sockaddr*)&serverAddress,
			sizeof(serverAddress));
	if (bindResult < 0)
	{
		std::cout << "Bind failed" << std::endl;
		return;
	}
	std::cout << "Bind successful" << std::endl;

	//listen
	listen(serverSocket, 5);
	std::cout << "Listening on port 8080" << std::endl;

	//accept
	while (true)
	{
		sockaddr_in clientAddress;
#ifdef _WIN32
		int clientLength = sizeof(clientAddress);
#else
		socklen_t clientLength = sizeof(clientAddress);
#endif
		SocketType clientSocket = accept(serverSocket,
			(sockaddr*)&clientAddress,
			&clientLength);
		if (clientSocket < 0)
		{
			std::cout << "Client connection failed" << std::endl;
			continue;
		}
		std::cout << "Client connected" << std::endl;
		std::thread clientThread(
			ClientHandler::HandleClient,
			clientSocket);
		clientThread.detach();

	}

}