#include "tcpserver.h"
#include<sstream>


namespace {
	void log(const std::string& message) {
		std::cout << message << std::endl;
	}

	void exitWithError(const std::string &errorMsg) {
		std::cout << WSAGetLastError() << std::endl;
		log("ERROR :" + errorMsg);
		exit(1);
	}
}


http::TcpServer::TcpServer(std::string ip_address , int port)
	: m_ip_address(ip_address) , m_port(port) , m_socket(),
	m_new_socket() , m_incomingMessage() , m_socketAddress(),
	m_socketAddress_len(sizeof(m_socketAddress)),
	m_serverMessage(buildResponse())
{
	startServer();
	
}

http::TcpServer::~TcpServer()
{
	closeServer();
}

int http::TcpServer::startServer()
{
	if (WSAStartup(MAKEWORD(2, 0), &m_wsaData) != 0) {
		exitWithError("WSAStartup failed");
	}
	m_socket = socket(AF_INET, SOCK_STREAM, 0);
	if (m_socket < 0) {
		exitWithError("Cannot Create Socket");
		return 1;
	}
	return 0;
}

void http::TcpServer::closeServer()
{
	closesocket(m_socket);
	closesocket(m_new_socket);
	WSACleanup();
	exit(0);

}
