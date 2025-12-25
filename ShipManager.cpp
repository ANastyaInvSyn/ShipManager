#include "ShipManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>

ShipManager::ShipManager() : capacity(5), count(0) {
    ships = new Ship[capacity];
    loadFromXMLFile("ships.xml");
    
    if (count == 0) {
        addShip(Ship(1144, "Orlan", 25860));
        addShip(Ship(1164, "Atlant", 11280));
        addShip(Ship(1155, "Fregat", 7480));
    }
}

ShipManager::~ShipManager() {
    saveToXMLFile("ships.xml");
    delete[] ships;
}

void ShipManager::resize() {
    capacity *= 2;
    Ship* newShips = new Ship[capacity];
    
    for (int i = 0; i < count; i++) {
        newShips[i] = ships[i];
    }
    
    delete[] ships;
    ships = newShips;
}

void ShipManager::addShip(const Ship& ship) {
    if (count >= capacity) {
        resize();
    }
    ships[count++] = ship;
}

void ShipManager::addShipInteractive() {
    int projNum;
    std::string name;
    double disp;
    
    std::cout << "\n=== Add New Ship ===\n";
    std::cout << "Enter project number: ";
    std::cin >> projNum;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    std::cout << "Enter ship name: ";
    std::getline(std::cin, name);
    
    std::cout << "Enter displacement (tons): ";
    std::cin >> disp;
    
    addShip(Ship(projNum, name, disp));
    std::cout << "Ship added successfully!\n";
}

Ship* ShipManager::getShip(int index) const {
    if (index >= 0 && index < count) {
        return &ships[index];
    }
    return nullptr;
}

void ShipManager::printAllShips() const {
    std::cout << "\n=== All Ships (" << count << " total) ===\n";
    for (int i = 0; i < count; i++) {
        std::cout << i + 1 << ". ";
        ships[i].print();
    }
}

void ShipManager::printShipInfo(int index) const {
    if (index >= 1 && index <= count) {
        std::cout << "\n=== Ship Information ===\n";
        ships[index - 1].print();
    } else {
        std::cout << "Invalid ship number!\n";
    }
}

void ShipManager::editShip(int index) {
    if (index >= 1 && index <= count) {
        std::cout << "\n=== Edit Ship " << index << " ===\n";
        ships[index - 1].print();
        
        int choice;
        std::cout << "\nWhat do you want to edit?\n";
        std::cout << "1. Project number\n";
        std::cout << "2. Name\n";
        std::cout << "3. Displacement\n";
        std::cout << "4. Cancel\n";
        std::cout << "Choice: ";
        std::cin >> choice;
        
        switch (choice) {
            case 1: {
                int newProj;
                std::cout << "Enter new project number: ";
                std::cin >> newProj;
                ships[index - 1].setProjectNumber(newProj);
                break;
            }
            case 2: {
                std::string newName;
                std::cin.ignore();
                std::cout << "Enter new name: ";
                std::getline(std::cin, newName);
                ships[index - 1].setName(newName);
                break;
            }
            case 3: {
                double newDisp;
                std::cout << "Enter new displacement: ";
                std::cin >> newDisp;
                ships[index - 1].setDisplacement(newDisp);
                break;
            }
            case 4:
                std::cout << "Edit cancelled.\n";
                break;
            default:
                std::cout << "Invalid choice!\n";
        }
    } else {
        std::cout << "Invalid ship number!\n";
    }
}

void ShipManager::saveToXMLFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return;
    }
    
    file << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    file << "<ships>\n";
    
    for (int i = 0; i < count; i++) {
        file << ships[i].toXML();
    }
    
    file << "</ships>\n";
    file.close();
}

void ShipManager::loadFromXMLFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return;
    }
    
    std::string line;
    std::string shipXML;
    bool inShip = false;
    
    while (std::getline(file, line)) {
        if (line.find("<ship>") != std::string::npos) {
            shipXML = line + "\n";
            inShip = true;
        } else if (line.find("</ship>") != std::string::npos) {
            shipXML += line + "\n";
            Ship ship;
            ship.fromXML(shipXML);
            addShip(ship);
            inShip = false;
        } else if (inShip) {
            shipXML += line + "\n";
        }
    }
    
    file.close();
}

void ShipManager::menu() {
    int choice;
    
    do {
        std::cout << "\n Ship Management System \n";
        std::cout << "1. Display all ships\n";
        std::cout << "2. Get ship information\n";
        std::cout << "3. Add new ship\n";
        std::cout << "4. Edit ship\n";
        std::cout << "5. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                printAllShips();
                break;
            case 2: {
                int shipNum;
                printAllShips();
                std::cout << "\nEnter ship number to view: ";
                std::cin >> shipNum;
                printShipInfo(shipNum);
                break;
            }
            case 3:
                addShipInteractive();
                break;
            case 4: {
                int shipNum;
                printAllShips();
                std::cout << "\nEnter ship number to edit: ";
                std::cin >> shipNum;
                editShip(shipNum);
                break;
            }
            case 5:
                std::cout << "Saving to XML and exiting...\n";
                saveToXMLFile("ships.xml");
                break;
            default:
                std::cout << "Invalid choice!\n";
        }
    } while (choice != 5);
}