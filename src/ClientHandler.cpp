#include "ClientHandler.h"
#include <iostream>
#include <thread>
#include <sstream>

void ClientHandler::HandleClient(SocketType clientSocket )
{
	char buffer[1024] = { 0 };
	int bytesReceived = recv(clientSocket,
		buffer,
		sizeof(buffer),
		0);
	if (bytesReceived > 0)
	{
		std::cout << "Thread received: "
			<< buffer
			<< std::endl;
	}
	std::thread::id current_id = std::this_thread::get_id();
	std::stringstream ss;
	ss << current_id;
	std::string threadid = ss.str();
	std::string message = "Hello client this msg from server thread id is " + threadid;
	send(clientSocket,
		message.c_str(),
		message.size(),
		0);
}
