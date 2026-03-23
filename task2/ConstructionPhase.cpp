#include "ConstructionPhase.h"

using namespace std;

ConstructionPhase::ConstructionPhase(string name, double labor)
    : name(name), laborPerM2(labor) {
}

void ConstructionPhase::addMaterial(string material, int amount) {
    requiredMaterials[material] = amount;
}

const map<string, int>& ConstructionPhase::getMaterials() const {
    return requiredMaterials;
}