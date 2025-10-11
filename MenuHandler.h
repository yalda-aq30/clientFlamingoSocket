#pragma once
#include "FlamingoApi.h"

class MenuHandler {
private:
    FlamingoApi api;

public:
    void showTitle();
    void showMenu();
    void run();
};
