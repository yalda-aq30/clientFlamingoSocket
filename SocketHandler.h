#pragma once
#include <string>
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")

class SocketHandler {
private:
    SOCKET s;
    std::string serverIP;
    int serverPort;
    bool connected;

public:
    SocketHandler();
    ~SocketHandler();

    bool connect(const std::string& ip, int port);
    void disconnect();
    bool isConnected() const { return connected; }

    void send(const std::string& data);
    std::string receive();

    std::string getIP() const { return serverIP; }
    int getPort() const { return serverPort; }
};

