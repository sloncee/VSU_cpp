#pragma once
#include <vector>
#include <map>
#include "Building.h"
#include "Material.h"
#include "ProcurementStrategy.h"

using namespace std;

class Company {
private:
    vector<Building*> buildings;
    map<string, Material*> materials;
    ProcurementStrategy* strategy;

    double totalCost;
    int currentWeek;

public:
    Company(ProcurementStrategy* strategy);
    ~Company();

    void addBuilding(Building* b);
    void addMaterial(Material* m);

    void simulateWeek();

    vector<Building*>& getBuildings();
    Material* getMaterial(const string& name);

    double getTotalCost() const;
};