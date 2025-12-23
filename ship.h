#ifndef SHIP_H
#define SHIP_H

#include <string>
#include <cstdint>
#include <iostream>

class Ship {
public:
    Ship();
    Ship(uint32_t number,
         const std::string& name,
         uint32_t year,
         uint32_t vessel);

    void printInfo() const;

    uint32_t getNumber() const;
    const std::string& getName() const;
    uint32_t getYear() const;
    uint32_t getVessel() const;

    void setNumber(uint32_t number);
    void setName(const std::string& name);
    void setYear(uint32_t year);
    void setVessel(uint32_t vessel);

    void readFromKeyboard();

private:
    uint32_t    projectNumber;
    std::string projectName;
    uint32_t    projectYear;
    uint32_t    projectVessel;
};

#endif // SHIP_H
