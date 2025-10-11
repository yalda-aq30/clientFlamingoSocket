#include "FlamingoApi.h"
#include <iostream>
#include <cctype>
#include <sstream>

std::string FlamingoApi::getValidString(const std::string& prompt) {
    std::string input;
    while(true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        if(input.empty()) {
            std::cout << "Input cannot be empty!\n";
            continue;
        }
        bool valid = true;
        for(char c : input) if(!isalpha(c) && c != ' ') { valid = false; break; }
        if(valid) break;
        std::cout << "Input can only contain letters and spaces!\n";
    }
    return input;
}

void FlamingoApi::connect(const std::string& ip, int port) {
    if(socket.connect(ip, port))
        std::cout << "Connected to server!\n";
    else
        std::cout << "Failed to connect.\n";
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

    Product product;
    std::cin.ignore();

    product.name = getValidString("Enter product name: ");
    product.description = getValidString("Enter product description: ");
    product.category = getValidString("Enter product category: ");

    // Price validation
    while(true) {
        std::cout << "Enter product price: ";
        std::string priceInput;
        std::getline(std::cin, priceInput);
        try {
            product.price = std::stod(priceInput);
            if(product.price <= 0) std::cout << "Price must be positive!\n";
            else if(product.price > 99999) std::cout << "Price cannot exceed 99999!\n";
            else break;
        } catch(...) {
            std::cout << "Invalid price! Enter a number.\n";
        }
    }

    std::string msg = "ADD_PRODUCT|" + product.name + "|" + product.description + "|" +
                      product.category + "|" + std::to_string(product.price);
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

    if(name.empty()) {
        std::cout << "Name cannot be empty!\n";
        return;
    }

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
