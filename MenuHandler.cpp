#include "MenuHandler.h"
#include <iostream>
#include <sstream>

void MenuHandler::showTitle() {
    std::cout << "----FLAMINGO CLIENT----\n";
    std::cout << "Status : " << (api.isConnected() ? "Connected" : "Disconnected") << "\n";
    std::cout << "Total Products | Server: " << api.getServerIP() << ":" << api.getServerPort() << "\n";
    std::cout << "----------------------\n";
}

void MenuHandler::showMenu() {
    std::cout << "1) Connect\n";
    std::cout << "2) Disconnect\n";
    std::cout << "3) Add Product\n";
    std::cout << "4) Remove Product\n";
    std::cout << "5) Get Product List\n";
    std::cout << "6) Quit\n";
}

void MenuHandler::run() {
    int choice = 0;
    std::string input;
    while(choice != 6) {
        showTitle();
        showMenu();
        std::cout << "Choice [1-6]: ";
        std::getline(std::cin, input);

        std::stringstream ss(input);
        if(!(ss >> choice) || choice < 1 || choice > 6) {
            std::cout << "Invalid choice! Enter a number between 1 and 6.\n\n";
            continue;
        }

        switch(choice) {
            case 1:
                api.connect("127.0.0.1", 65438);
                break;
            case 2:
                api.disconnect();
                break;
            case 3:
                api.addProduct();
                break;
            case 4:
                api.removeProduct();
                break;
            case 5:
                api.getList();
                break;
            case 6:
                std::cout << "Quitting...\n";
                break;
        }
        std::cout << "\n";
    }
}
