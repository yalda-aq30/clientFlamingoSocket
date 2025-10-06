#include "FlamingoApi.h"
#include <iostream>

void FlamingoApi::connect(const std::string& ip, int port) {
    if(socket.connect(ip, port)) {
        std::cout << "Connected to server!\n";
    } else {
        std::cout << "Failed to connect.\n";
    }
}

void FlamingoApi::disconnect() {
    socket.disconnect();
    std::cout << "Disconnected.\n";
}

bool FlamingoApi::isConnected() const {
    return socket.isConnected();
}

void FlamingoApi::addProduct() {
    if(!socket.isConnected()) {
        std::cout << "Not connected to server!\n";
        return;
    }

    std::string name, description, category;
    double price;

    std::cin.ignore();
    std::cout << "Enter product name: ";
    std::getline(std::cin, name);

    std::cout << "Enter product description: ";
    std::getline(std::cin, description);

    std::cout << "Enter product category: ";
    std::getline(std::cin, category);

    std::cout << "Enter product price: ";
    std::cin >> price;

    std::string msg = "ADD_PRODUCT|" + name + "|" + description + "|" + category + "|" + std::to_string(price);
    socket.send(msg);

    std::string response = socket.receive();
    std::cout << "Server says: " << response << "\n";
}

void FlamingoApi::removeProduct() {
    if(!socket.isConnected()) {
        std::cout << "Not connected to server!\n";
        return;
    }

    std::string name;
    std::cin.ignore();
    std::cout << "Enter product name to remove: ";
    std::getline(std::cin, name);

    std::string msg = "REMOVE_PRODUCT|" + name;
    socket.send(msg);
    std::string response = socket.receive();
    std::cout << "Server says: " << response << "\n";
}

void FlamingoApi::getList() {
    if(!socket.isConnected()) {
        std::cout << "Not connected to server!\n";
        return;
    }

    socket.send("GET_LIST");
    std::string response = socket.receive();
    std::cout << "Products List:\n" << response << "\n";
}
