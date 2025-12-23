#ifndef SHIPSTORAGE_H
#define SHIPSTORAGE_H

#include <vector>
#include <string>
#include "ship.h"

class ShipStorage
{
public:
    void addShip(const Ship& ship);
    void addShipFromKeyboard();
    void printAll() const;

    void saveToTxt(const std::string& filename) const;
    void loadFromTxt(const std::string& filename);

    void saveToXml(const std::string& filename) const;
    void loadFromXml(const std::string& filename);

    void saveToJson(const std::string& filename) const;
    void loadFromJson(const std::string& filename);

private:
    std::vector<Ship> ships_;
};

#endif // SHIPSTORAGE_H
