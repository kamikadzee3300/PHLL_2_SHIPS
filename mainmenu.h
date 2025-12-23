#ifndef MAINMENU_H
#define MAINMENU_H

#include "shipstorage.h"

class MainMenu
{
public:
    MainMenu();
    void run();

private:
    void printMenu() const;

    ShipStorage storage_;
};

#endif // MAINMENU_H
