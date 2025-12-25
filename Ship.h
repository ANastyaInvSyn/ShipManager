#ifndef SHIP_H
#define SHIP_H

#include <string>

class Ship {
private:
    int projectNumber;
    std::string name;
    double displacement; // in tons
    
public:
    Ship();
    Ship(int projNum, const std::string& shipName, double disp);
    
    int getProjectNumber() const;
    std::string getName() const;
    double getDisplacement() const;
    
    void setProjectNumber(int projNum);
    void setName(const std::string& shipName);
    void setDisplacement(double disp);
    
    void print() const;
    std::string toXML() const;
    void fromXML(const std::string& xml);
};

#endif