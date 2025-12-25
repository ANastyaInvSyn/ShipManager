#include "Ship.h"
#include <iostream>
#include <sstream>

Ship::Ship() : projectNumber(0), name(""), displacement(0.0) {}

Ship::Ship(int projNum, const std::string& shipName, double disp) 
    : projectNumber(projNum), name(shipName), displacement(disp) {}

int Ship::getProjectNumber() const {
    return projectNumber;
}

std::string Ship::getName() const {
    return name;
}

double Ship::getDisplacement() const {
    return displacement;
}

void Ship::setProjectNumber(int projNum) {
    projectNumber = projNum;
}

void Ship::setName(const std::string& shipName) {
    name = shipName;
}

void Ship::setDisplacement(double disp) {
    displacement = disp;
}

void Ship::print() const {
    std::cout << "Project: " << projectNumber 
              << ", Name: " << name 
              << ", Displacement: " << displacement << " tons" 
              << std::endl;
}

std::string Ship::toXML() const {
    std::stringstream xml;
    xml << "  <ship>\n";
    xml << "    <project>" << projectNumber << "</project>\n";
    xml << "    <name>" << name << "</name>\n";
    xml << "    <displacement>" << displacement << "</displacement>\n";
    xml << "  </ship>\n";
    return xml.str();
}

void Ship::fromXML(const std::string& xml) {
    std::stringstream ss(xml);
    std::string line;
    
    while (std::getline(ss, line)) {
        if (line.find("<project>") != std::string::npos) {
            size_t start = line.find(">") + 1;
            size_t end = line.find("<", start);
            projectNumber = std::stoi(line.substr(start, end - start));
        }
        else if (line.find("<name>") != std::string::npos) {
            size_t start = line.find(">") + 1;
            size_t end = line.find("<", start);
            name = line.substr(start, end - start);
        }
        else if (line.find("<displacement>") != std::string::npos) {
            size_t start = line.find(">") + 1;
            size_t end = line.find("<", start);
            displacement = std::stod(line.substr(start, end - start));
        }
    }
}