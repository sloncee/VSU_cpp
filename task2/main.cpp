#include <iostream>
#include <cassert>
#include "Company.h"
#include "Material.h"
#include "ProcurementStrategy.h"

using namespace std;



void runSimulation() {
    ProcurementStrategy* strategy = new ModerateStockStrategy();
    Company company(strategy);

    cout << "Стратегия: " << strategy->getName() << "\n";

    company.addMaterial(new Material("Бетон", 100, 0.02));
    company.addMaterial(new Material("Сталь", 200, 0.03));

    Building* b = new Building(5, 200);

    ConstructionPhase p1("Фундамент", 5);
    p1.addMaterial("Бетон", 100);

    ConstructionPhase p2("Каркас", 10);
    p2.addMaterial("Сталь", 50);

    b->addPhase(p1);
    b->addPhase(p2);

    company.addBuilding(b);

    for (int week = 1; week <= 5; week++) {
        cout << "\n=== Неделя " << week << " ===\n";

        for (size_t i = 0; i < company.getBuildings().size(); i++) {
            Building* building = company.getBuildings()[i];

            if (building->isFinished()) {
                cout << "Объект " << i << " завершён\n";
                continue;
            }

            const auto& phase = building->getCurrentPhase();

            cout << "Объект " << i << " — фаза " << phase.getName()
                << " (" << building->getCurrentPhaseIndex() + 1 << "/"
                << building->getPhasesCount() << ")\n";

            for (auto& pair : phase.getMaterials()) {
                string name = pair.first;
                int amount = pair.second;

                Material* mat = company.getMaterial(name);
                int need = strategy->calculateAmount(amount);

                cout << name << ": нужно " << amount
                    << ", на складе " << mat->getQuantity();

                if (mat->getQuantity() < need) {
                    int buy = need - mat->getQuantity();
                    double price = mat->getPrice(week);
                    cout << ", закупка " << buy << " по " << price;
                }
                cout << "\n";
            }
        }

        company.simulateWeek();
        cout << "Затраты: " << company.getTotalCost() << "\n";
    }

    cout << "\nИтоговые затраты: " << company.getTotalCost() << "\n";

    delete strategy;
}


static void testMaterial() {
    Material m("Бетон", 100, 0.1);

    m.add(50);
    assert(m.getQuantity() == 50 && "Тест материала не пройден");

    m.use(20);
    assert(m.getQuantity() == 30 && "Тест материала не пройден");
}

static void testStrategy() {
    ModerateStockStrategy s;

    assert(s.calculateAmount(100) == 120 && "Тест стратегии не пройден");
    assert(s.calculateAmount(50) == 60 && "Тест стратегии не пройден");
}

static void testCompanySimulation() {
    ProcurementStrategy* strategy = new JustInTimeStrategy();
    Company company(strategy);

    company.addMaterial(new Material("Бетон", 100, 0.0));

    Building* b = new Building(1, 100);

    ConstructionPhase p("Фундамент", 5);
    p.addMaterial("Бетон", 10);

    b->addPhase(p);
    company.addBuilding(b);

    company.simulateWeek();

    assert(company.getTotalCost() > 0 && "Тест симуляции компании не пройден");

    delete strategy;
}




int main() {
    setlocale(LC_ALL, "Russian");
    cout << "Управление строительными материалами на стройке\n\n\n";

    cout << "Запуск тестов...\n";
    testMaterial();
    testStrategy();
    testCompanySimulation();
    cout << "Все тесты пройдены успешно!\n\n";

    runSimulation();

    return 0;
}