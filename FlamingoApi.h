#pragma once
#include <string>
#include "SocketHandler.h"
#include "Product.h"

class FlamingoApi {
private:
    SocketHandler socket;
    std::string getValidString(const std::string& prompt);

public:
    void connect(const std::string& ip, int port);
    void disconnect();
    bool isConnected() const;

    void addProduct();       // internally uses Product struct for input
    void removeProduct();
    void getList();

    std::string getServerIP() const { return socket.getIP(); }
    int getServerPort() const { return socket.getPort(); }
};
