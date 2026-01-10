#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <winsock2.h>
#include <Ws2tcpip.h>


#include "tcpserver.h"
#include<sstream>

#pragma comment(lib, "ws2_32.lib")

namespace  http {
	void TcpServer::log(const std::string& message) {
		std::cout << message << std::endl;
	}

	void TcpServer::exitWithError(const std::string &errorMsg) {
		std::cout << WSAGetLastError() << std::endl;
		log("ERROR :" + errorMsg);
		exit(1);
	}


TcpServer::TcpServer(std::string ip , int port)
	: m_ip_address(ip) , m_port(port) , 
	m_socketAddress{} , m_socketAddress_len(sizeof(m_socketAddress)),
	m_client_socket(INVALID_SOCKET) , m_listen_socket(INVALID_SOCKET)
{
	startServer();
	createSocket();
	bindSocket();
	listenSocket();

	log("Server ready on " + ip + ":" + std::to_string(port));
	
}

TcpServer::~TcpServer()
{
	closeServer();
}

int TcpServer::startServer()
{
	if (WSAStartup(MAKEWORD(2, 0), &m_wsaData) != 0) {
		exitWithError("WSAStartup failed");
	}
	return 0;
}



int TcpServer::createSocket() {
	m_listen_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (m_listen_socket == INVALID_SOCKET) {
		exitWithError("Cannot Create Socket");
		return 0;
	}
}


int TcpServer::bindSocket()
{
	m_socketAddress.sin_family = AF_INET;
	m_socketAddress.sin_port = htons(m_port);

	// Convert IP string -> binary
	if (inet_pton(AF_INET, m_ip_address.c_str(), &m_socketAddress.sin_addr) <= 0) {
		exitWithError("Invalid IP Address");
	}

	if (bind(m_listen_socket, (sockaddr*)&m_socketAddress, m_socketAddress_len) == SOCKET_ERROR) {
		exitWithError("bind Failed");
	}

	return 0;
}




int TcpServer::listenSocket()
{
	if (listen(m_listen_socket, SOMAXCONN) == SOCKET_ERROR) {
		exitWithError("listen Failed");
	}
	log("Listening......");

	return 0;
}



void TcpServer::handleClients()
{
	while (true) {
		log("Waiting for a new conenction");

		m_client_socket = accept(m_listen_socket, nullptr, nullptr);
		if (m_client_socket == INVALID_SOCKET) {
			std::cerr << "accpet failed : " << WSAGetLastError() << "\n";
			continue;
		}

		log("Client Connected");


		// Simple handline , TODO(Later): read HTTP reqs
		std::string response = buildResponse();
		send(m_client_socket, response.c_str(), (int)response.size(), 0);

		closesocket(m_client_socket);
		m_client_socket = INVALID_SOCKET;


		log("Connection closed");
	}


}

std::string TcpServer::buildResponse()
{

	std::string body =
		"<!DOCTYPE html>\n"
		"<html><head><title>Hello!</title></head>\n"
		"<body><h1>Hello from my  C++ HTTP server!</h1></body></html>";

	std::ostringstream oss;
	oss << "HTTP/1.1 200 OK\r\n"
		<< "Content-Type: text/html\r\n"
		<< "Content-Length: " << body.size() << "\r\n"
		<< "Connection: close\r\n"
		<< "\r\n"
		<< body;

	return oss.str();


	return oss.str();
}



void TcpServer::closeServer()
{
	if (m_client_socket != INVALID_SOCKET) closesocket(m_client_socket);
	if (m_listen_socket != INVALID_SOCKET) closesocket(m_listen_socket);
	WSACleanup();





}

} // namespace