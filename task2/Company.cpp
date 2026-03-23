#include "Company.h"
#include <iostream>

using namespace std;

Company::Company(ProcurementStrategy* strategy)
    : strategy(strategy), totalCost(0), currentWeek(0) {
}

Company::~Company() {
    for (auto b : buildings) delete b;
    for (auto& m : materials) delete m.second;
}

void Company::addBuilding(Building* b) {
    buildings.push_back(b);
}

void Company::addMaterial(Material* m) {
    materials[m->getName()] = m;
}

void Company::simulateWeek() {
    currentWeek++;

    for (size_t i = 0; i < buildings.size(); i++) {
        Building* b = buildings[i];

        if (b->isFinished()) {
            continue;
        }

        const auto& phase = b->getCurrentPhase();
        bool materialsAvailable = true;

        for (auto& pair : phase.getMaterials()) {
            string name = pair.first;
            int required = pair.second;

            Material* mat = materials[name];
            int target = strategy->calculateAmount(required);

            if (mat->getQuantity() < target) {
                int buy = target - mat->getQuantity();
                double price = mat->getPrice(currentWeek);
                totalCost += buy * price;
                mat->add(buy);
            }
        }

        for (auto& pair : phase.getMaterials()) {
            string name = pair.first;
            int required = pair.second;

            if (materials[name]->getQuantity() < required) {
                materialsAvailable = false;
                break;
            }
        }

        if (materialsAvailable) {
            for (auto& pair : phase.getMaterials()) {
                string name = pair.first;
                int required = pair.second;
                materials[name]->use(required);
            }
            b->nextPhase();
        }
    }
}

vector<Building*>& Company::getBuildings() {
    return buildings;
}

Material* Company::getMaterial(const string& name) {
    return materials[name];
}

double Company::getTotalCost() const {
    return totalCost;
}