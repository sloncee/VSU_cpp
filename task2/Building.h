#pragma once
#include <vector>
#include "ConstructionPhase.h"

using namespace std;

class Building {
private:
    int floors;
    double area;
    int currentPhase;
    bool paused;

   vector<ConstructionPhase> phases;

public:
    Building(int floors, double area);

    void addPhase(const ConstructionPhase& phase);
    void pause();
    void resume();

    bool isFinished() const;
    void nextPhase();

    const ConstructionPhase& getCurrentPhase() const;

    int getCurrentPhaseIndex() const { return static_cast<int>(currentPhase); }
    int getPhasesCount() const { return static_cast<int>(phases.size()); }
};