#include "Building.h"

Building::Building(int floors, double area)
    : floors(floors), area(area), currentPhase(0), paused(false) {
}

void Building::addPhase(const ConstructionPhase& phase) {
    phases.push_back(phase);
}

void Building::pause() { paused = true; }
void Building::resume() { paused = false; }

bool Building::isFinished() const {
    return currentPhase >= phases.size();
}

void Building::nextPhase() {
    if (!paused && !isFinished()) {
        currentPhase++;
    }
}

const ConstructionPhase& Building::getCurrentPhase() const {
    return phases[currentPhase];
}