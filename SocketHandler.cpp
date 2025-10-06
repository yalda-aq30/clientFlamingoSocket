#include "SocketHandler.h"
#include <iostream>

SocketHandler::SocketHandler() : s(INVALID_SOCKET), connected(false), serverPort(0) {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        std::cerr << "WSAStartup failed\n";
    }
}

SocketHandler::~SocketHandler() {
    disconnect();
    WSACleanup();
}

bool SocketHandler::connect(const std::string& ip, int port) {
    if(connected) return true;

    s = socket(AF_INET, SOCK_STREAM, 0);
    if(s == INVALID_SOCKET) {
        std::cerr << "Socket creation failed\n";
        return false;
    }

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(ip.c_str());
    server.sin_port = htons(port);

    if(::connect(s, (struct sockaddr*)&server, sizeof(server)) != 0) {
        closesocket(s);
        return false;
    }

    connected = true;
    serverIP = ip;
    serverPort = port;
    return true;
}

void SocketHandler::disconnect() {
    if(connected) {
        closesocket(s);
        connected = false;
    }
}

void SocketHandler::send(const std::string& data) {
    if(connected) {
        ::send(s, data.c_str(), data.size(), 0);
    }
}

std::string SocketHandler::receive() {
    char buffer[1024];
    std::string result;
    int bytes;

    if(connected) {
        do {
            bytes = ::recv(s, buffer, sizeof(buffer), 0);
            if(bytes > 0) {
                result.append(buffer, bytes);
            }
        } while(bytes == sizeof(buffer));
    }
    return result;
}
