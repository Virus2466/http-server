#include <iostream>
#include "tcpserver.h"
#include<algorithm>

int main()
{
	try{

		using namespace http;

		TcpServer server = TcpServer("127.0.0.1", 8080);
		std::cout << "Server Started! visit http://127.0.0.1:8080 in browser\n";
		std::cout << "(Press CTRL+C to stop\n\n";
	

		server.handleClients();
	}
	catch (...) {
		std::cerr << "Server Crashed!\n";
		return 1;
	}

	

	


	return 0;
}


