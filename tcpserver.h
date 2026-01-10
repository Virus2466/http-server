#pragma once
#ifndef TCPSERVER_H
#define TCPSERVER_H

#include<winsock2.h>
#include<WS2tcpip.h>

#include<Windows.h>


#include<stdlib.h>
#include<string>
#include<iostream>


#pragma comment(lib, "ws2_32.lib")



namespace http {
	class TcpServer {
	public:
		TcpServer(std::string ip = "127.0.0.1", int port = 8080);
		~TcpServer();

		void startListen();
		void handleClients();
		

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
		SOCKET m_listen_socket = INVALID_SOCKET;
		SOCKET m_client_socket = INVALID_SOCKET;

		std::string buildResponse();
		

		int startServer();
		void closeServer();
		int createSocket();
		int bindSocket();
		int listenSocket();


		static void log(const std::string& msg);
		static void exitWithError(const std::string& msg);
	};
} // namespace end http

#endif  