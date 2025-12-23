#include "ship.h"

Ship::Ship()
    : projectNumber(0),
    projectName(""),
    projectYear(0),
    projectVessel(0)
{
}

Ship::Ship(uint32_t number,
           const std::string& name,
           uint32_t year,
           uint32_t vessel)
    : projectNumber(number),
    projectName(name),
    projectYear(year),
    projectVessel(vessel)
{
}

void Ship::printInfo() const
{
    std::cout << "Project #: " << projectNumber << "\n"
              << "Name     : " << projectName   << "\n"
              << "Year     : " << projectYear   << "\n"
              << "Vessel   : " << projectVessel << "\n";
}

uint32_t Ship::getNumber() const { return projectNumber; }
const std::string& Ship::getName() const { return projectName; }
uint32_t Ship::getYear() const { return projectYear; }
uint32_t Ship::getVessel() const { return projectVessel; }

void Ship::setNumber(uint32_t number) { projectNumber = number; }
void Ship::setName(const std::string& name) { projectName = name; }
void Ship::setYear(uint32_t year) { projectYear = year; }
void Ship::setVessel(uint32_t vessel) { projectVessel = vessel; }

void Ship::readFromKeyboard()
{
    uint32_t number, year, vessel;
    std::string name;

    std::cout << "Enter project number: ";
    std::cin >> number;

    std::cout << "Enter name: ";
    std::cin >> name;

    std::cout << "Enter year: ";
    std::cin >> year;

    std::cout << "Enter vessel: ";
    std::cin >> vessel;

    projectNumber = number;
    projectName   = name;
    projectYear   = year;
    projectVessel = vessel;
}
