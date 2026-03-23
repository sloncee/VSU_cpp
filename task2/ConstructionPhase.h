#pragma once
#include <map>
#include <string>

using namespace std;

class ConstructionPhase {
private:
    string name;
    double laborPerM2;
    map<string, int> requiredMaterials;

public:
    ConstructionPhase(string name, double labor);

    void addMaterial(string material, int amount);
    const map<string, int>& getMaterials() const;

    std::string getName() const { return name; }
};