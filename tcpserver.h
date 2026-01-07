#pragma once
#ifndef TCPSERVER_H
#define TCPSERVER_H

#include<winsock.h>
#include<websocket.h>
#include<stdlib.h>
#include<string>
#include<iostream>

namespace http {
	class TcpServer {
	public:
		TcpServer(std::string ip_address , int port);
		~TcpServer();

		

	private:
		std::string m_ip_address;
		int m_port;
		int m_socketAddress_len;
		long m_incomingMessage;
		struct sockaddr_in m_socketAddress;
		std::string m_serverMessage;

		SOCKET m_socket;
		SOCKET m_new_socket;
		WSADATA m_wsaData;



		int startServer();
		void closeServer();
	};
} // namespace end http


#endif  