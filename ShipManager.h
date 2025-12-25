#ifndef SHIPMANAGER_H
#define SHIPMANAGER_H

#include "Ship.h"

class ShipManager {
private:
    Ship* ships;
    int capacity;
    int count;
    
    void resize();
    void saveToXMLFile(const std::string& filename) const;
    void loadFromXMLFile(const std::string& filename);
    
public:
    ShipManager();
    ~ShipManager();
    
    void addShip(const Ship& ship);
    void addShipInteractive();
    Ship* getShip(int index) const;
    void printAllShips() const;
    void printShipInfo(int index) const;
    void editShip(int index);
    
    void menu();
};

#endif