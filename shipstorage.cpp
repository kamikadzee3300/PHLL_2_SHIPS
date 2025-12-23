#include "shipstorage.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>

void ShipStorage::addShip(const Ship& ship)
{
    ships_.push_back(ship);
}

void ShipStorage::addShipFromKeyboard()
{
    Ship s;
    s.readFromKeyboard();
    ships_.push_back(s);
}

void ShipStorage::printAll() const
{
    if (ships_.empty())
    {
        std::cout << "No ships in database!" << std::endl;
        return;
    };

    for (size_t i=0; i < ships_.size();  ++i)
    {
        std::cout << "=== Ship " << i + 1 << " ===\n";
        ships_[i].printInfo();
        std::cout << "\n";
    };
}

void ShipStorage::saveToTxt(const std::string& filename) const
{
    std::ofstream out(filename);
    if (!out) {
        std::cout << "Cannot open file for writing: " << filename << "\n";
        return;
    }

    for (const auto& s : ships_) {
        out << s.getNumber() << ' '
            << s.getName()   << ' '
            << s.getYear()   << ' '
            << s.getVessel() << '\n';
    }

    std::cout << "Saved " << ships_.size() << " ships to " << filename << "\n";
}

void ShipStorage::loadFromTxt(const std::string& filename)
{
    std::ifstream in(filename);

    if (!in) {
        std::cout << "Cannot open file for reading: " << filename << "\n";
        return;
    }

    uint32_t number, year, vessel;
    std::string name;
    int count = 0;

    // Очищаем текущий список
    ships_.clear();

    while (in >> number >> name >> year >> vessel) {
        Ship s(number, name, year, vessel);
        ships_.push_back(s);
        count++;
    }

    std::cout << "Loaded " << count << " ships from " << filename << "\n";
}

void ShipStorage::saveToXml(const std::string& filename) const
{
    std::ofstream out(filename);
    if (!out) {
        std::cout << "Cannot open file for writing: " << filename << "\n";
        return;
    }

    out << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    out << "<fleet>\n";

    for (const auto& s : ships_) {
        out << "  <ship>\n";
        out << "    <project>" << s.getNumber() << "</project>\n";
        out << "    <name>" << s.getName() << "</name>\n";
        out << "    <year>" << s.getYear() << "</year>\n";
        out << "    <displacement>" << s.getVessel() << "</displacement>\n";
        out << "  </ship>\n";
    }

    out << "</fleet>\n";

    std::cout << "Saved " << ships_.size() << " ships to XML file: " << filename << "\n";
}

void ShipStorage::loadFromXml(const std::string& filename)
{
    std::ifstream in(filename);
    if (!in) {
        std::cout << "Cannot open file for reading: " << filename << "\n";
        return;
    }

    std::string line;
    std::string content;

    // Читаем весь файл
    while (std::getline(in, line)) {
        content += line + "\n";
    }

    // Очищаем текущий список
    ships_.clear();

    size_t pos = 0;
    int count = 0;

    // Ищем корабли в файле
    while ((pos = content.find("<ship>", pos)) != std::string::npos) {
        pos += 6; // Длина "<ship>"

        // Извлекаем данные
        uint32_t number = 0, year = 0, displacement = 0;
        std::string name;

        // Ищем project
        size_t projectStart = content.find("<project>", pos);
        size_t projectEnd = content.find("</project>", projectStart);
        if (projectStart != std::string::npos && projectEnd != std::string::npos) {
            projectStart += 9; // Длина "<project>"
            std::string numStr = content.substr(projectStart, projectEnd - projectStart);
            number = std::stoi(numStr);
        }

        // Ищем name
        size_t nameStart = content.find("<name>", pos);
        size_t nameEnd = content.find("</name>", nameStart);
        if (nameStart != std::string::npos && nameEnd != std::string::npos) {
            nameStart += 6; // Длина "<name>"
            name = content.substr(nameStart, nameEnd - nameStart);
        }

        // Ищем year
        size_t yearStart = content.find("<year>", pos);
        size_t yearEnd = content.find("</year>", yearStart);
        if (yearStart != std::string::npos && yearEnd != std::string::npos) {
            yearStart += 6; // Длина "<year>"
            std::string yearStr = content.substr(yearStart, yearEnd - yearStart);
            year = std::stoi(yearStr);
        }

        // Ищем displacement (или vessel)
        size_t dispStart = content.find("<displacement>", pos);
        if (dispStart == std::string::npos) {
            dispStart = content.find("<vessel>", pos);
            if (dispStart != std::string::npos) {
                dispStart += 8; // Длина "<vessel>"
                size_t dispEnd = content.find("</vessel>", dispStart);
                if (dispEnd != std::string::npos) {
                    std::string dispStr = content.substr(dispStart, dispEnd - dispStart);
                    displacement = std::stoi(dispStr);
                }
            }
        } else {
            dispStart += 14; // Длина "<displacement>"
            size_t dispEnd = content.find("</displacement>", dispStart);
            if (dispEnd != std::string::npos) {
                std::string dispStr = content.substr(dispStart, dispEnd - dispStart);
                displacement = std::stoi(dispStr);
            }
        }

        // Добавляем корабль
        if (number != 0 && !name.empty()) {
            Ship s(number, name, year, displacement);
            ships_.push_back(s);
            count++;
        }
    }

    std::cout << "Loaded " << count << " ships from XML file: " << filename << "\n";
}

void ShipStorage::saveToJson(const std::string& filename) const
{
    std::ofstream out(filename);
    if (!out) {
        std::cout << "Cannot open file for writing: " << filename << "\n";
        return;
    }

    out << "{\n";
    out << "  \"ships\": [\n";

    for (size_t i = 0; i < ships_.size(); ++i) {
        const auto& s = ships_[i];
        out << "    {\"project\": " << s.getNumber()
            << ", \"name\": \"" << s.getName() << "\""
            << ", \"year\": " << s.getYear()
            << ", \"displacement\": " << s.getVessel() << "}";

        if (i != ships_.size() - 1) {
            out << ",";
        }
        out << "\n";
    }

    out << "  ]\n";
    out << "}\n";

    std::cout << "Saved " << ships_.size() << " ships to JSON file: " << filename << "\n";
}

void ShipStorage::loadFromJson(const std::string& filename)
{
    std::ifstream in(filename);
    if (!in) {
        std::cout << "Cannot open file for reading: " << filename << "\n";
        return;
    }

    std::string line;
    std::string content;

    // Читаем весь файл
    while (std::getline(in, line)) {
        content += line + "\n";
    }

    // Очищаем текущий список
    ships_.clear();

    size_t pos = 0;
    int count = 0;

    // Ищем начало массива ships
    size_t shipsStart = content.find("\"ships\": [");
    if (shipsStart == std::string::npos) {
        std::cout << "Invalid JSON format: 'ships' array not found\n";
        return;
    }

    pos = shipsStart + 10; // Длина "\"ships\": ["

    // Парсим каждый корабль
    while ((pos = content.find("{", pos)) != std::string::npos) {
        size_t endPos = content.find("}", pos);
        if (endPos == std::string::npos) break;

        std::string shipStr = content.substr(pos, endPos - pos + 1);

        // Извлекаем данные
        uint32_t number = 0, year = 0, displacement = 0;
        std::string name;

        // Парсим project
        size_t projectPos = shipStr.find("\"project\":");
        if (projectPos != std::string::npos) {
            projectPos += 10; // Длина "\"project\":"
            size_t commaPos = shipStr.find(",", projectPos);
            if (commaPos == std::string::npos) commaPos = shipStr.find("}", projectPos);

            std::string numStr = shipStr.substr(projectPos, commaPos - projectPos);
            // Удаляем пробелы
            numStr.erase(0, numStr.find_first_not_of(" \t"));
            numStr.erase(numStr.find_last_not_of(" \t") + 1);
            number = std::stoi(numStr);
        }

        // Парсим name
        size_t namePos = shipStr.find("\"name\":");
        if (namePos != std::string::npos) {
            namePos += 7; // Длина "\"name\":"
            size_t quoteStart = shipStr.find("\"", namePos);
            if (quoteStart != std::string::npos) {
                size_t quoteEnd = shipStr.find("\"", quoteStart + 1);
                if (quoteEnd != std::string::npos) {
                    name = shipStr.substr(quoteStart + 1, quoteEnd - quoteStart - 1);
                }
            }
        }

        // Парсим year
        size_t yearPos = shipStr.find("\"year\":");
        if (yearPos != std::string::npos) {
            yearPos += 7; // Длина "\"year\":"
            size_t commaPos = shipStr.find(",", yearPos);
            if (commaPos == std::string::npos) commaPos = shipStr.find("}", yearPos);

            std::string yearStr = shipStr.substr(yearPos, commaPos - yearPos);
            yearStr.erase(0, yearStr.find_first_not_of(" \t"));
            yearStr.erase(yearStr.find_last_not_of(" \t") + 1);
            year = std::stoi(yearStr);
        }

        // Парсим displacement
        size_t dispPos = shipStr.find("\"displacement\":");
        if (dispPos == std::string::npos) {
            // Пробуем vessel как альтернативу
            dispPos = shipStr.find("\"vessel\":");
        }

        if (dispPos != std::string::npos) {
            // Находим конец значения
            size_t colonPos = shipStr.find(":", dispPos);
            size_t commaPos = shipStr.find(",", colonPos);
            if (commaPos == std::string::npos) commaPos = shipStr.find("}", colonPos);

            std::string dispStr = shipStr.substr(colonPos + 1, commaPos - colonPos - 1);
            dispStr.erase(0, dispStr.find_first_not_of(" \t"));
            dispStr.erase(dispStr.find_last_not_of(" \t") + 1);
            displacement = std::stoi(dispStr);
        }

        // Добавляем корабль
        if (number != 0 && !name.empty()) {
            Ship s(number, name, year, displacement);
            ships_.push_back(s);
            count++;
        }

        pos = endPos + 1;
    }

    std::cout << "Loaded " << count << " ships from JSON file: " << filename << "\n";
}
