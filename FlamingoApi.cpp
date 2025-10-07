#include "FlamingoApi.h"
#include <iostream>
#include <cctype>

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

    // Validate name
    while(true) {
        std::cout << "Enter product name: ";
        std::getline(std::cin, name);
        if(name.empty()) {
            std::cout << "Name cannot be empty!\n";
            continue;
        }
        bool valid = true;
        for(char c : name) {
            if(!isalpha(c) && c != ' ') { valid = false; break; }
        }
        if(!valid) {
            std::cout << "Name can only contain letters and spaces!\n";
        } else break;
    }

    // Validate description
    while(true) {
        std::cout << "Enter product description: ";
        std::getline(std::cin, description);
        if(description.empty()) {
            std::cout << "Description cannot be empty!\n";
            continue;
        }
        bool valid = true;
        for(char c : description) {
            if(!isalpha(c) && c != ' ') { valid = false; break; }
        }
        if(!valid) {
            std::cout << "Description can only contain letters and spaces!\n";
        } else break;
    }

    // Validate category
    while(true) {
        std::cout << "Enter product category: ";
        std::getline(std::cin, category);
        if(category.empty()) {
            std::cout << "Category cannot be empty!\n";
            continue;
        }
        bool valid = true;
        for(char c : category) {
            if(!isalpha(c) && c != ' ') { valid = false; break; }
        }
        if(!valid) {
            std::cout << "Category can only contain letters and spaces!\n";
        } else break;
    }

    // Validate price
    while(true) {
        std::cout << "Enter product price: ";
        std::string priceInput;
        std::getline(std::cin, priceInput);
        try {
            price = std::stod(priceInput);
            if(price <= 0) {
                std::cout << "Price must be positive!\n";
            } else if(price > 99999) {
                std::cout << "Price cannot exceed 99999!\n";
            } else break;
        } catch(...) {
            std::cout << "Invalid price! Enter a number.\n";
        }
    }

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
