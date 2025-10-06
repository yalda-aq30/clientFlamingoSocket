#pragma once
#include <string>
#include "SocketHandler.h"

class FlamingoApi {
private:
    SocketHandler socket;
public:
    void connect(const std::string& ip, int port);
    void disconnect();
    bool isConnected() const;
    void addProduct();
    void removeProduct();
    void getList();
    std::string getServerIP() const { return socket.getIP(); }
    int getServerPort() const { return socket.getPort(); }
};
