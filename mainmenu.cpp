#include "mainmenu.h"
#include <iostream>

MainMenu::MainMenu()
{
    storage_.addShip({11540, "Anton Admiralov", 1993, 3590});
    storage_.addShip({956, "Peter The Great", 1993, 6600});
    storage_.addShip({20380, "Arctic", 2007, 1800});
}

void MainMenu::printMenu() const
{
    std::cout << "===== SHIPS MENU =====\n"
              << "1. Show all ships\n"
              << "2. Add ship from keyboard\n"
              << "3. Save to TXT file\n"
              << "4. Load from TXT file\n"
              << "5. Save to XML file\n"
              << "6. Load from XML file\n"
              << "7. Save to JSON file\n"
              << "8. Load from JSON file\n"
              << "0. Exit\n"
              << "Your choice: ";
}

void MainMenu::run()
{
    while (true) {
        printMenu();

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Input error, try again.\n\n";
            continue;
        }

        std::cout << "\n";

        if (choice == 0) {
            break;
        }

        switch (choice) {
        case 1:
            storage_.printAll();
            break;

        case 2:
            storage_.addShipFromKeyboard();
            break;

        case 3: {
            std::string filename;
            std::cout << "Enter filename: ";
            std::cin >> filename;
            storage_.saveToTxt(filename);
            break;
        }

        case 4: {
            std::string filename;
            std::cout << "Enter filename: ";
            std::cin >> filename;
            storage_.loadFromTxt(filename);
            break;
        }

        case 5: {
            std::string filename;
            std::cout << "Enter filename: ";
            std::cin >> filename;
            storage_.saveToXml(filename);
            break;
        }

        case 6: {
            std::string filename;
            std::cout << "Enter filename: ";
            std::cin >> filename;
            storage_.loadFromXml(filename);
            break;
        }

        case 7: {
            std::string filename;
            std::cout << "Enter filename: ";
            std::cin >> filename;
            storage_.saveToJson(filename);
            break;
        }

        case 8: {
            std::string filename;
            std::cout << "Enter filename: ";
            std::cin >> filename;
            storage_.loadFromJson(filename);
            break;
        }

        default:
            std::cout << "Unknown option, try again.\n";
            break;
        }

        std::cout << "\n";
    }
}

